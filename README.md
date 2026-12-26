# 🎓 PBL2: Hệ Thống Quản Lý Trung Tâm Gia Sư (Tutor Center Management System)

> **Đồ án Cơ sở lập trình / Lập trình hướng đối tượng (OOP) & Cấu trúc dữ liệu và giải thuật (DSA)**  
> Khoa Công nghệ Thông tin – Trường Đại học Bách Khoa, Đại học Đà Nẵng (DUT).

---

## 📖 1. Giới Thiệu Đề Tài

Hệ thống Quản lý Trung tâm Gia sư là phần mềm hỗ trợ điều hành và kết nối giữa học viên, gia sư và ban quản trị trung tâm:

- **Học viên**: Tra cứu các ca học còn trống theo môn, xem hồ sơ gia sư, đăng ký học, theo dõi lớp học và hợp đồng cá nhân.
- **Gia sư**: Mở các khung giờ dạy linh hoạt, phê duyệt/từ chối học viên đăng ký, xem hồ sơ học viên, quản lý lớp dạy và hợp đồng.
- **Admin**: Quản lý hồ sơ, tài khoản, giám sát toàn bộ lớp học, hợp đồng và giải quyết khiếu nại/xung đột lịch học.

Dự án được xây dựng bằng **C++17** kết hợp giao diện đồ họa **Qt 6**, áp dụng mô hình phân lớp (**Layered Architecture**) và **tự xây dựng các cấu trúc dữ liệu cốt lõi** (`DoublyLinkedList`, `HashTable`) mà không phụ thuộc vào STL container (`std::list`, `std::map`).

---

## ✨ 2. Các Tính Năng Chính (Phân Quyền - RBAC)

| Vai trò                      | Quyền hạn & Chức năng nổi bật                                                                                                                                                                                                                                                                                                                |
| :--------------------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 🛡️ **Quản Trị Viên (Admin)** | • Quản lý toàn bộ danh sách Học viên, Gia sư, Tài khoản.<br/>• Cưỡng chế kết thúc hợp đồng khi có khiếu nại.<br/>• Xóa người dùng an toàn với cơ chế **xem trước tác động (Cascade Delete Impact)**.<br/>• Hỗ trợ đăng ký lớp hoặc mở ca hộ học viên/gia sư.                                                                                 |
| 👨‍🏫 **Gia Sư (Tutor)**        | • Mở ca dạy mới (tự động kiểm tra trùng giờ dạy của chính mình).<br/>• Xem danh sách học viên gửi yêu cầu đăng ký (`PENDING`).<br/>• **Phê duyệt** (tự động khởi tạo `Contract` mới) hoặc **Từ chối** ca học.<br/>• Xóa lớp trống chưa có học viên đăng ký.<br/>• Xem hồ sơ chi tiết của học viên từ bảng hợp đồng, quản lý hồ sơ cá nhân.<br/>• Gửi yêu cầu hoặc xác nhận kết thúc hợp đồng kèm lý do. |
| 👨‍🎓 **Học Viên (Student)**    | • Tìm kiếm ca học khả dụng (`AVAILABLE`) theo môn học và xem hồ sơ gia sư.<br/>• Đăng ký lớp (tự động kiểm tra trùng lịch học hiện tại).<br/>• Rút đăng ký lớp khi đang chờ duyệt (`PENDING`).<br/>• Theo dõi danh sách lớp học và hợp đồng cá nhân (click vào tên gia sư để xem hồ sơ chi tiết).<br/>• Quản lý hồ sơ cá nhân, yêu cầu hoặc đồng thuận kết thúc hợp đồng. |
| 👤 **Khách (Guest)**         | • Xem danh sách các lớp học đang mở để tham khảo thông tin.                                                                                                                                                                                                                                                                                  |

---

## 🏛️ 3. Kiến Trúc Hệ Thống & Điểm Nhấn Kỹ Thuật

```mermaid
flowchart TD
    subgraph UI["1. Tầng Giao Diện (Presentation)"]
        MainWindow["MainWindow (Tabs theo Role, Dialogs)"]
        LoginWindow["LoginWindow (Đăng nhập / Đăng ký)"]
        SchedulePicker["SchedulePicker (Widget chọn lịch)"]
    end

    subgraph Service["2. Tầng Nghiệp Vụ (Business Logic)"]
        CenterService["CenterService (Trùng lịch, vòng đời lớp & hợp đồng)"]
        AuthService["AuthService (Xác thực, phân quyền, session)"]
        AdminService["AdminService (Xóa an toàn, kiểm tra ràng buộc)"]
        DongBoProfile["DongBoProfile (Đồng bộ tài khoản & hồ sơ)"]
    end

    subgraph Repo["3. Tầng Lưu Trữ (Data Access / Repository)"]
        Repository["Repository<T> (Template Base Class)"]
        DSA["Cấu Trúc Dữ Liệu Tự Viết:\n• DoublyLinkedList<T>\n• HashTable<K, V>"]
    end

    subgraph Data["4. Tầng Dữ Liệu Thực Thể & Tệp Tin"]
        Entities["Student, Tutor, Class, Contract, Account, Schedule"]
        Files["src/data/*.txt (accounts, center_classes...)"]
    end

    UI --> Service
    Service --> Repo
    Repo --> DSA
    Repo --> Entities
    Repo <--> Files
```

### 🎯 Điểm nhấn kỹ thuật & Thuật toán

1. **Cấu trúc dữ liệu tự cài đặt (DSA)**:
   - `DoublyLinkedList<T>`: Danh sách liên kết đôi hỗ trợ duyệt, chèn, xóa $O(1)$ ở đầu/cuối.
   - `HashTable<K, V>`: Bảng băm giải quyết va chạm bằng Separate Chaining (mỗi bucket là 1 danh sách liên kết), tra cứu theo khóa $O(1)$.
2. **Cơ chế lưu trữ kép (In-Memory Cache & File Sync)**:
   - Mỗi `Repository` kết hợp `DoublyLinkedList` (duyệt hiển thị) và `HashTable` (tìm theo ID $O(1)$).
   - Tự động nạp dữ liệu lúc khởi động và đồng bộ ngay xuống file văn bản phẳng (`.txt`) khi có thao tác thêm/sửa/xóa.
3. **Thuật toán kiểm tra trùng lịch học (Schedule Overlap)**:
   - Sử dụng **Bitmask** (`unsigned dayMask`) đại diện cho các thứ trong tuần (T2..CN).
   - Kiểm tra giao thoa thời gian (phút trong ngày): $\max(start_1, start_2) < \min(end_1, end_2)$ kết hợp phép `&` bitmask ngày.
4. **Phân tách tầng rõ ràng (Loose Coupling)**:
   - Giao diện Qt chỉ giao tiếp với tầng `Service` qua các phương thức công khai, không truy cập trực tiếp file `.txt` hay cấu trúc lưu trữ bên dưới.

---

## 📁 4. Cấu Trúc Thư Mục Dự Án

```text
PBL2/
├── assets/                          # Tài nguyên hình ảnh, logo, icon
├── plan/                            # Kế hoạch và tài liệu đề cương đồ án
├── src/
│   ├── code/                        # Mã nguồn thực thi (*.cpp)
│   │   ├── entities/                # Account, Class, Contract, Person, Schedule, Student, Tutor
│   │   ├── helper/                  # IdGenerator, PasswordHasher, RecordFile, StringUtils, UiHelper, Validator
│   │   ├── repositories/            # AccountRepository, ClassRepository, ContractRepository, StudentRepository, TutorRepository
│   │   ├── services/                # AdminService, AuthService, CenterService, DemoData, DongBoProfile
│   │   ├── ui/                      # LoginWindow, MainWindow, SchedulePicker
│   │   └── main_gui.cpp             # Điểm khởi chạy ứng dụng GUI Qt
│   ├── data/                        # Dữ liệu lưu trữ dạng text (*.txt)
│   │   ├── accounts.txt             # Danh sách tài khoản đăng nhập
│   │   ├── center_classes.txt       # Danh sách lớp học
│   │   ├── center_contracts.txt     # Danh sách hợp đồng gia sư
│   │   ├── center_students.txt      # Danh sách hồ sơ học viên
│   │   └── center_tutors.txt        # Danh sách hồ sơ gia sư
│   └── include/                     # File tiêu đề header (*.h)
│       ├── dsa/                     # DoublyLinkedList.h, HashTable.h
│       ├── entities/                # Class, Person, Student, Tutor, Contract, Account, Schedule
│       ├── helper/                  # Validator, IdGenerator, PasswordHasher, RecordFile, StringUtils, UiHelper
│       ├── repositories/            # Repository<T> và các Repo con
│       ├── services/                # CenterService, AuthService, AdminService, DemoData, DongBoProfile
│       └── ui/                      # MainWindow.h, LoginWindow.h, SchedulePicker.h
├── CMakeLists.txt                   # Kịch bản build CMake (Qt 6)
├── run_gui.bat                      # Script chạy nhanh ứng dụng GUI trên Windows
├── SCHEDULE_FLOW.md                 # Tài liệu chi tiết luồng xử lý lịch học
├── USER_WORKFLOW.md                 # Tài liệu luồng thao tác người dùng
└── README.md                        # Tài liệu hướng dẫn dự án
```

---

## 🚀 5. Hướng Dẫn Cài Đặt & Chạy Ứng Dụng

### Yêu Cầu Môi Trường (Prerequisites)

- **Hệ điều hành**: Windows 10/11 (hoặc macOS / Linux)
- **Trình biên dịch**: GCC / Clang hỗ trợ **C++17** (Khuyên dùng MSYS2 UCRT64 trên Windows)
- **Công cụ build**: CMake (>= 3.16), Ninja hoặc Make
- **Thư viện đồ họa**: **Qt 6** (`Qt6::Core`, `Qt6::Gui`, `Qt6::Widgets`)

---

### Cách 1: Biên dịch và chạy trên Windows (PowerShell / Command Prompt)

1. **Thêm đường dẫn MSYS2 UCRT64 vào biến môi trường**:

   ```powershell
   $env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
   ```

2. **Cấu hình dự án bằng CMake**:

   ```bash
   cmake -S . -B build -G Ninja
   ```

3. **Biên dịch toàn bộ dự án**:

   ```bash
   cmake --build build
   ```

4. **Khởi chạy ứng dụng đồ họa**:

   ```powershell
   .\build\pbl2_gui.exe
   ```

---

### Cách 2: Chạy nhanh bằng file Batch (Windows)

Sau khi đã build xong, bạn chỉ cần nhấp đúp hoặc chạy:

```cmd
run_gui.bat
```

---

### Cách 3: Biên dịch và chạy trên macOS / Linux

```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/pbl2_gui
```

---

## 🔑 6. Tài Khoản Đăng Nhập Mặc Định

Hệ thống tự động khởi tạo tài khoản quản trị mặc định (`admin`) nếu chưa tồn tại, đồng thời đi kèm các tài khoản mẫu trong `src/data/accounts.txt`:

| Tài khoản       |  Mật khẩu  | Vai trò (Role) | Mô tả                                        |
| :-------------- | :--------: | :------------: | :------------------------------------------- |
| **`admin`**     | `admin123` |   **Admin**    | Quản trị viên, toàn quyền hệ thống           |
| **`student1`**  |  `123456`  |  **Student**   | Tài khoản học viên mẫu (`SV003` - Lê Bắc Kỳ) |
| **`DanhLe123`** |  `123456`  |   **Tutor**    | Tài khoản gia sư mẫu (`GS004` - Lê Minh Danh)|

> 💡 _Bạn cũng có thể bấm vào nút **"Đăng Ký"** ngay trên màn hình đăng nhập để tạo tài khoản Học viên hoặc Gia sư mới._

---

## 📚 7. Tài Liệu Bổ Trợ Trong Repo

- **[USER_WORKFLOW.md](USER_WORKFLOW.md)**: Mô tả chi tiết luồng sử dụng theo từng vai trò.
- **[SCHEDULE_FLOW.md](SCHEDULE_FLOW.md)**: Giải thích cấu trúc lịch học, định dạng chuỗi và thuật toán kiểm tra trùng lịch.

---

## 👥 8. Nhóm Tác Giả

- **Lê Minh Danh**
- **Phạm Hoàng Vũ**
- **Trường**: Đại học Bách Khoa – Đại học Đà Nẵng (DUT)
- **Học phần**: Đồ án Cơ sở lập trình / PBL2
