#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <cstdio>
#include <iomanip>
#include <random>
#include <chrono>
#include <algorithm>

using namespace std;

// ==========================================
// PHẦN 1: CẤU HÌNH HỆ THỐNG (CONFIG)
// ==========================================
namespace Config {
    // Kích thước mỗi chunk đưa lên RAM: 10MB
    const size_t CHUNK_SIZE_BYTES = 10 * 1024 * 1024;
    const size_t DOUBLES_PER_CHUNK = CHUNK_SIZE_BYTES / sizeof(double);
}

// ==========================================
// PHẦN 2: BACKEND - QUẢN LÝ FILE
// ==========================================
namespace FileManager {
    int createDummyFile(const string& filename, int count) {
        ofstream outFile(filename, ios::binary);
        if (!outFile) {
            cerr << "[-] Loi: Khong the tao file " << filename << "\n";
            return 0;
        }

        // Tối ưu thuật toán random của C++11
        mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
        uniform_real_distribution<double> dist(-10000.0, 10000.0);

        for (int i = 0; i < count; ++i) {
            double val = dist(rng);
            outFile.write(reinterpret_cast<const char*>(&val), sizeof(double));
        }
        outFile.close();
        return count;
    }

    size_t getFileSize(const string& filename) {
        ifstream inFile(filename, ios::binary | ios::ate);
        if (!inFile) return 0;
        return inFile.tellg();
    }
}

// ==========================================
// PHẦN 3: BACKEND - LÕI THUẬT TOÁN (SORTING ENGINE)
// ==========================================
namespace SortingEngine {

    // Nút dùng cho cấu trúc Min-Heap trong Phase 2
    struct HeapNode {
        double value;
        int fileIndex;
        // Quá tải toán tử để tạo Min-Heap (phần tử nhỏ nhất nổi lên trên)
        bool operator>(const HeapNode& other) const {
            return value > other.value;
        }
    };

    // Minh họa Insertion Sort cho file <= 20 phần tử
    bool runSmallFileVisualization(const string& filepath, size_t total_doubles) {
        ifstream inFile(filepath, ios::binary);
        vector<double> arr(total_doubles);
        inFile.read(reinterpret_cast<char*>(arr.data()), total_doubles * sizeof(double));
        inFile.close();

        cout << "\n=== DU LIEU GOC ===\n";
        for (double x : arr) cout << fixed << setprecision(1) << x << " | ";
        cout << "\n\n=== MINH HOA SAP XEP (INSERTION SORT) ===\n";

        for (size_t i = 1; i < total_doubles; i++) {
            double key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j] > key) {
                arr[j + 1] = arr[j];
                j = j - 1;
            }
            arr[j + 1] = key;

            cout << "Buoc " << i << ": ";
            for (double x : arr) cout << fixed << setprecision(1) << x << " | ";
            cout << "\n";
        }

        // Ghi đè lại kết quả
        ofstream outFile(filepath, ios::binary);
        outFile.write(reinterpret_cast<const char*>(arr.data()), total_doubles * sizeof(double));
        return true;
    }

    // Thuật toán External Sort cho file khổng lồ
    bool runExternalSort(const string& filepath, size_t total_doubles) {
        cout << "\n[*] Kich hoat thuat toan EXTERNAL SORT (Chia de tri)...\n";

        // --- PHASE 1: CHIA CHUNK VÀ SẮP XẾP TRÊN RAM ---
        cout << "-> [Phase 1] Dang doc, sap xep tung phan va luu vao file tam...\n";
        ifstream inFile(filepath, ios::binary);
        vector<string> tempFiles;
        vector<double> buffer;
        int chunkIndex = 0;

        while (inFile) {
            buffer.resize(Config::DOUBLES_PER_CHUNK);
            inFile.read(reinterpret_cast<char*>(buffer.data()), Config::CHUNK_SIZE_BYTES);
            size_t bytesRead = inFile.gcount();
            size_t doublesRead = bytesRead / sizeof(double);

            if (doublesRead == 0) break;
            buffer.resize(doublesRead);

            // Sắp xếp chunk trên RAM (Sử dụng IntroSort nội tại của C++ với độ phức tạp O(N log N))
            sort(buffer.begin(), buffer.end());

            string tempName = "temp_chunk_" + to_string(chunkIndex++) + ".bin";
            ofstream tempFile(tempName, ios::binary);
            tempFile.write(reinterpret_cast<const char*>(buffer.data()), bytesRead);
            tempFile.close();
            tempFiles.push_back(tempName);
        }
        inFile.close();

        // --- PHASE 2: K-WAY MERGE (TRỘN NHIỀU ĐƯỜNG BẰNG MIN-HEAP) ---
        cout << "-> [Phase 2] Dang tron " << tempFiles.size() << " file tam bang Min-Heap...\n";

        // Sử dụng vector chứa đối tượng trực tiếp. C++ sẽ tự động đóng file khi vector này bị hủy.
        vector<ifstream> openFiles(tempFiles.size());
        priority_queue<HeapNode, vector<HeapNode>, greater<HeapNode>> minHeap;

        // Mở tất cả file tạm và đọc phần tử đầu tiên vào Heap
        for (size_t i = 0; i < tempFiles.size(); ++i) {
            openFiles[i].open(tempFiles[i], ios::binary);
            if (!openFiles[i]) {
                cerr << "[-] Khong the mo file tam: " << tempFiles[i] << "\n";
                continue;
            }

            double val;
            if (openFiles[i].read(reinterpret_cast<char*>(&val), sizeof(double))) {
                minHeap.push({val, (int)i});
            }
        }

        // Ghi file tạm đích
        string outTempPath = filepath + ".tmp";
        ofstream outFile(outTempPath, ios::binary);
        if (!outFile) return false;

        // TỐI ƯU: Thêm bộ đệm đầu ra (Buffer) để giảm số lần truy cập đĩa
        vector<double> outBuffer;
        const size_t BUFFER_LIMIT = 10000;
        outBuffer.reserve(BUFFER_LIMIT);

        size_t mergedCount = 0;
        int progressStep = max((size_t)1, total_doubles / 20);

        cout << "Tien trinh tron: [";
        while (!minHeap.empty()) {
            HeapNode current = minHeap.top();
            minHeap.pop();

            outBuffer.push_back(current.value);
            mergedCount++;

            // Khi buffer đầy, ghi một lần xuống đĩa
            if (outBuffer.size() >= BUFFER_LIMIT) {
                outFile.write(reinterpret_cast<const char*>(outBuffer.data()), outBuffer.size() * sizeof(double));
                outBuffer.clear();
            }

            // Cập nhật thanh tiến trình
            if (mergedCount % progressStep == 0) {
                cout << "=" << flush;
            }

            // Đọc số tiếp theo từ file tương ứng
            double nextVal;
            if (openFiles[current.fileIndex].read(reinterpret_cast<char*>(&nextVal), sizeof(double))) {
                minHeap.push({nextVal, current.fileIndex});
            }
        }

        // Ghi nốt phần dữ liệu còn lại trong buffer
        if (!outBuffer.empty()) {
            outFile.write(reinterpret_cast<const char*>(outBuffer.data()), outBuffer.size() * sizeof(double));
        }
        cout << "] 100%\n";

        outFile.close();

        // Dọn dẹp: Các ifstream trong openFiles sẽ tự động đóng khi hàm kết thúc (RAII)
        for (const string& tf : tempFiles) {
            remove(tf.c_str());
        }

        // Tráo file an toàn
        remove(filepath.c_str());
        rename(outTempPath.c_str(), filepath.c_str());

        return true;
    }
}

// ==========================================
// PHẦN 4: FRONTEND - GIAO DIỆN CONSOLE INTERACTIVE
// ==========================================
namespace Frontend {
    void showMenu() {
        cout << "\n=========================================\n";
        cout << "   PHAN MEM SAP XEP SO THUC NHI PHAN\n";
        cout << "=========================================\n";
        cout << "1. Tao file test NHO  (15 so - Co minh hoa)\n";
        cout << "2. Tao file test VUA  (100.000 so)\n";
        cout << "3. Tao file test LON  (5.000.000 so)\n";
        cout << "4. CHON FILE VA SAP XEP (External Sort)\n";
        cout << "5. Thoat chuong trinh\n";
        cout << "=========================================\n";
        cout << "Nhap lua chon cua ban (1-5): ";
    }

    void handleSortProcess() {
        string filepath;
        cout << "\nNhap ten hoac duong dan file nhi phan (.bin): ";
        cin >> filepath;

        size_t fileSize = FileManager::getFileSize(filepath);
        if (fileSize == 0) {
            cout << "[-] Loi: File khong ton tai hoac rong (0 byte)!\n";
            return;
        }
        if (fileSize % sizeof(double) != 0) {
            cout << "[-] Loi: Kich thuoc file khong hop le (Khong phai boi so cua 8 bytes)!\n";
            return;
        }

        size_t total_doubles = fileSize / sizeof(double);
        cout << "[+] Da tai file: " << filepath << " | Kich thuoc: " << fileSize / (1024.0 * 1024.0) << " MB (" << total_doubles << " so)\n";

        auto start_time = chrono::high_resolution_clock::now();

        bool success = false;
        if (total_doubles <= 20) {
            success = SortingEngine::runSmallFileVisualization(filepath, total_doubles);
        } else {
            success = SortingEngine::runExternalSort(filepath, total_doubles);
        }

        auto end_time = chrono::high_resolution_clock::now();
        chrono::duration<double> elapsed = end_time - start_time;

        if (success) {
            cout << "\n[V] HOAN THANH SAP XEP! Thoi gian chay: " << fixed << setprecision(3) << elapsed.count() << " giay.\n";
        }
    }

    void runCLI() {
        int choice;
        while (true) {
            showMenu();
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            switch (choice) {
                case 1:
                    FileManager::createDummyFile("data_nho.bin", 15);
                    cout << "[+] Da tao file 'data_nho.bin'!\n";
                    break;
                case 2:
                    FileManager::createDummyFile("data_vua.bin", 100000);
                    cout << "[+] Da tao file 'data_vua.bin'!\n";
                    break;
                case 3:
                    cout << "[*] Dang tao file khong lo, vui long doi...\n";
                    FileManager::createDummyFile("data_lon.bin", 5000000);
                    cout << "[+] Da tao file 'data_lon.bin'!\n";
                    break;
                case 4:
                    handleSortProcess();
                    break;
                case 5:
                    cout << "Tam biet!\n";
                    return;
                default:
                    cout << "[-] Lua chon khong hop le. Vui long thu lai.\n";
            }
        }
    }
}

// Hàm khởi chạy (Entry Point)
int main() {
    Frontend::runCLI();
    return 0;
}
