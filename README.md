# 🚀 Binary Data Sorter Pro (C++ Edition)

![C++](https://img.shields.io/badge/C++-11%2F14%2F17-blue?style=for-the-badge&logo=c%2B%2B)
![Build](https://img.shields.io/badge/Build-GCC%20%2F%20Clang%20%2F%20MSVC-orange?style=for-the-badge)
![Algorithm](https://img.shields.io/badge/Algorithm-External%20Merge%20Sort-red?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Stable-success?style=for-the-badge)

Ứng dụng hiệu năng cao chuyên dụng để sắp xếp các tập tin nhị phân khổng lồ (Big Data) chứa dữ liệu số thực (Double - 8 bytes). Phát triển bằng ngôn ngữ C++ hiện đại, tối ưu hóa tối đa tốc độ đọc/ghi dữ liệu và quản lý tài nguyên hệ thống.

## 🌟 Tính năng nổi bật

* **Namespace-Based Architecture:** Tổ chức mã nguồn khoa học thông qua các Namespace (`FileManager`, `SortingEngine`, `Frontend`), giúp cô lập logic xử lý và dễ dàng bảo trì.
* **External Merge Sort Algorithm:** Giải quyết bài toán sắp xếp tập tin vượt quá dung lượng RAM bằng kỹ thuật chia để trị (Divide & Conquer) kết hợp với **Min-Heap (K-Way Merge)**. 
* **Tối ưu hóa I/O (Buffering):** Sử dụng cơ chế bộ đệm đầu ra (Output Buffer) để giảm thiểu số lần truy cập đĩa, tăng tốc độ ghi dữ liệu gấp nhiều lần so với phương pháp truyền thống.
* **Quản lý tài nguyên an toàn (RAII):** Tận dụng cơ chế Destructor của C++ để tự động đóng file và giải phóng bộ nhớ, ngăn ngừa triệt để lỗi rò rỉ tài nguyên (Memory/File Leak).
* **C++11 Modern Random:** Sử dụng bộ sinh số ngẫu nhiên `mt19937_64` (Mersenne Twister) kết hợp với `uniform_real_distribution` để tạo dữ liệu kiểm thử chất lượng cao.
* **Atomic Save:** Cơ chế tráo file thông qua tập tin tạm `.tmp` giúp đảm bảo tính toàn vẹn của dữ liệu gốc ngay cả khi gặp sự cố trong quá trình xử lý.

---

## 🏗 Cấu trúc Logic Hệ thống

Chương trình được thiết kế với sự phân tách rõ ràng giữa giao diện và lõi xử lý:

* **Config:** Quản lý các tham số hệ thống như kích thước Chunk (định mức 10MB RAM).
* **FileManager:** Chuyên trách các thao tác I/O cấp thấp và sinh dữ liệu Mock.
* **SortingEngine:** Trái tim của ứng dụng với thuật toán Insertion Sort (cho dữ liệu nhỏ) và External Merge Sort (cho dữ liệu lớn).
* **Frontend:** Giao diện dòng lệnh (CLI) tương tác, hỗ trợ đo lường thời gian thực thi chính xác đến mili giây bằng thư viện `chrono`.

---

## 🛠 Hướng dẫn Biên dịch & Chạy

Chương trình sử dụng các thư viện chuẩn của C++ (STL), có thể biên dịch trên mọi trình biên dịch hỗ trợ C++11 trở lên.

### Cách 1: Sử dụng Command Line (G++)
g++ -O3 main.cpp -o BinarySorter
./BinarySorter

### Cách 2: Sử dụng Code::Blocks / Visual Studio
1. Tạo một Project C++ mới.

2. Thêm file main.cpp vào project.

3. Nhấn Build and Run.

## 👨‍💻 Thông tin Tác giả
- Họ và tên: Bùi Cao Trí

- Mã số sinh viên: 24521824

- Môn học: CS523 - CTDL&GT Nâng Cao

- Repository: https://github.com/pho416/BinaryFile-Sorting