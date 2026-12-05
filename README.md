Run:
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
cmake -S . -B build -G Ninja
cmake --build build
.\build\pbl2_gui.exe

--MAC
cmake -S . -B build -G Ninja
cmake --build build
./build/pbl2_gui


Tai khoan mac dinh: admin / admin123


 REPO
Thực hiện các thao tác CRUD (Create, Read, Update, Delete) cơ bản lên Database.

Che giấu sự phức tạp của việc lưu trữ: Tầng Service chỉ cần gọi hàm userRepo.findById(1) mà không cần biết bên dưới đang dùng MySQL, MongoDB hay đọc từ file.

Tương ứng với mỗi class cần 2 chiều tương tác dữ liêu(lấy, đồng bộ) 
gơm lại tách biệt, 
Tách biệt giữa dữ liệu và các PT tương tác với dự liệu
Tách các repo con -> thay code chỉ thay repo của lớp tương ứng

SERVICE
-XỬ lý nghiệp vụ
-Điều phối dữ liệu
-Service là hàm, dịch vụ k phụ thuộc vào ngôn ngữ lập trình
-Hàm nghiệp vụ của hệ thống , kết nói giao diện và dữ liệu trong 

DI
Khơi tại đối tượng
-giải quyết sự tăng lên của các class
-Dùng chung 



