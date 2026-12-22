# BTL INF211 – Nhóm 01 – Chủ đề 11: Thời khóa biểu và lớp học phần

Chương trình console C++ quản lý phòng học, giảng viên, lớp học phần; xếp phòng và phát hiện trùng phòng, trùng giảng viên, vượt sức chứa.

Thành viên: Nguyễn Kim Nam (nhóm trưởng), Doãn Tiến Khoa.

## Biên dịch và chạy

    g++ -std=c++17 -I include src/*.cpp -o thoi_khoa_bieu
    ./thoi_khoa_bieu        (Windows: thoi_khoa_bieu.exe)

Chọn mục 10 để nạp dữ liệu mẫu (6 phòng, 14 giảng viên, 25 lớp), chọn 0 để thoát.

## Cấu trúc

- `include/`: các tệp tiêu đề (.h)
- `src/`: các tệp cài đặt (.cpp) và `main.cpp`
- `docs/`: tài liệu
