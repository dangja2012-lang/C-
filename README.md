# Quiz Trắc Nghiệm C++ (Console)

## 1. Giới thiệu chương trình
Đây là chương trình **Quiz trắc nghiệm** chạy trên màn hình console viết bằng ngôn ngữ C++. Chương trình đọc bộ câu hỏi từ file `cauhoi.txt`, cho phép người chơi trả lời, tự động chấm điểm thang 10, xếp loại học lực và lưu/xem bảng xếp hạng từ file `bangxephang.txt`.

Dự án được xây dựng không sử dụng `vector`, `map` hay `std::sort` của STL mà chỉ dùng mảng tĩnh, `struct`, chuỗi (`string`), hàm và thao tác đọc/ghi file cơ bản.

## 2. Các chức năng đã hoàn thành
- **Menu chính:** Hiển thị các lựa chọn (Chơi quiz, Xem bảng xếp hạng, Thêm câu hỏi, Thoát), lặp lại cho đến khi người dùng chọn `0` và tự động báo lỗi / yêu cầu nhập lại nếu nhập sai.
- **Đọc câu hỏi từ file (`cauhoi.txt`):** Tải toàn bộ câu hỏi vào bộ nhớ khi khởi chạy. Nếu không tìm thấy file, chương trình thông báo lỗi rõ ràng mà không bị treo hay thoát đột ngột.
- **Chơi quiz:** Nhập tên người chơi (có kiểm tra không để trống, không chứa dấu phẩy), hiển thị lần lượt câu hỏi và 4 đáp án A–D. Chấp nhận cả chữ hoa lẫn chữ thường; nếu nhập ngoài A/B/C/D sẽ yêu cầu nhập lại. Báo "Chính xác!" khi đúng và hiển thị đáp án đúng khi sai.
- **Chấm điểm và xếp loại:** Hiển thị số câu đúng, số câu sai, điểm trên thang 10 (kiểu `double`, làm tròn 1 chữ số thập phân) và xếp loại (Giỏi, Khá, Trung bình, Yếu).
- **Bảng xếp hạng (`bangxephang.txt`):** Tự động ghi nối tên và điểm sau mỗi lượt chơi. Khi xem bảng xếp hạng, chương trình đọc file và sắp xếp điểm giảm dần bằng thuật toán **Bubble Sort** tự viết.
- **Thêm câu hỏi mới:** Cho phép nhập nội dung câu hỏi, 4 đáp án và đáp án đúng, sau đó ghi nối vào cuối file `cauhoi.txt` và cập nhật ngay vào bộ nhớ hiện tại.

### Chức năng chưa làm được / Hạn chế
- Chưa có chức năng xóa hoặc sửa câu hỏi trực tiếp trong chương trình (hiện cần chỉnh sửa trực tiếp trong file `cauhoi.txt`).
- Số lượng câu hỏi tối đa hiện cố định theo mảng tĩnh (`MAX_CAU_HOI = 100`, `MAX_NGUOI_CHOI = 200`).

## 3. Cấu trúc repository
- `main.cpp` – Mã nguồn chính của chương trình.
- `cauhoi.txt` – Bộ 10 câu hỏi trắc nghiệm (6 dòng/câu).
- `bangxephang.txt` – Lưu lịch sử điểm người chơi theo định dạng `Ten,Diem`.
- `nhatky.txt` – Nhật ký lỗi gặp phải và cách khắc phục.
- `README.md` – Tài liệu giới thiệu và hướng dẫn sử dụng.

## 4. Cách biên dịch và chạy chương trình
Đảm bảo các file `main.cpp`, `cauhoi.txt` và `bangxephang.txt` nằm trong cùng một thư mục.

Mở terminal (trên Linux, macOS, GitHub Codespaces hoặc Windows đã cài `g++`/MinGW) tại thư mục dự án và chạy:

```bash
g++ -std=c++11 main.cpp -o quiz
./quiz
