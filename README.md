# Hệ Thống Quản Lý Thư Viện (Library Management System)

Chương trình quản lý thư viện viết bằng C++, cho phép quản lý sách, độc giả, mượn/trả sách, hoàn tác thao tác (undo), thống kê và lưu/nạp dữ liệu ra file.

## Cấu trúc dự án

| File | Vai trò |
|---|---|
| `khai_bao.h` | File khai báo (header) — định nghĩa các struct/class: `Book`, `BookBST`, `Reader`, `ReaderList`, `UndoAction`, `LibrarySystem`. |
| `cd.cpp` | File cài đặt (implementation) — chứa phần thân hàm chi tiết cho tất cả phương thức đã khai báo trong header. |
| `ctc.cpp` | File chương trình chính (main) — giao diện dòng lệnh (CLI), gọi các hàm nghiệp vụ của `LibrarySystem`. |

> **Lưu ý:** file header trong mã nguồn được `#include "Library.h"`, nhưng file thực tế tên là `khai_bao.h`. Khi biên dịch, cần đổi tên file thành `Library.h` (hoặc sửa lại dòng `#include` trong `cd.cpp` và `ctc.cpp` cho khớp tên file thực tế).

## Kiến trúc & Cấu trúc dữ liệu sử dụng

- **`BookBST`** — Cây nhị phân tìm kiếm (Binary Search Tree), tổ chức sách theo ISBN, hỗ trợ thêm/tìm/xóa với độ phức tạp trung bình O(log n), duyệt in-order để lấy danh sách đã sắp xếp.
- **`ReaderList`** — Danh sách liên kết đơn (linked list) tự cài đặt để quản lý độc giả.
- **`waitQueue`** — `unordered_map<string, queue<string>>`, mỗi ISBN có một hàng đợi (FIFO) độc giả chờ mượn khi sách hết.
- **`history`** — `stack<UndoAction>`, lưu lịch sử thao tác kèm hàm hoàn tác (`std::function`) để hỗ trợ Undo (LIFO).
- **`unique_ptr`** — Quản lý bộ nhớ tự động (RAII) cho các node của cây BST và danh sách liên kết, tránh rò rỉ bộ nhớ.

## Chức năng chính

1. Thêm sách
2. Xóa sách
3. Tìm sách theo ISBN
4. Tìm sách theo tên (từ khóa)
5. Liệt kê tất cả sách
6. Thêm độc giả
7. Mượn sách (tự động xếp hàng đợi nếu hết sách)
8. Trả sách (thông báo cho người xếp hàng kế tiếp)
9. Undo thao tác gần nhất
10. Thống kê sách được mượn nhiều nhất
11. Thống kê độc giả tích cực nhất
12. Lưu dữ liệu ra file
13. Nạp dữ liệu từ file

## Biên dịch & Chạy

```bash
# Đổi tên header cho khớp với #include trong mã nguồn
cp khai_bao.h Library.h

# Biên dịch
g++ -std=c++17 ctc.cpp cd.cpp -o quanlythuvien

# Chạy
./quanlythuvien
```

## Định dạng file dữ liệu (lưu/nạp)

Dữ liệu được lưu dưới dạng văn bản, mỗi dòng một bản ghi, các trường phân tách bằng `|`:

```
BOOK|<isbn>|<tên sách>|<tác giả>|<năm XB>|<tổng số bản>|<số bản còn>|<số lần đã mượn>
READER|<id>|<tên>|<email>|<giới hạn mượn>|<tổng số lần mượn>
```

## Giới hạn hiện tại

- Cây BST không tự cân bằng (không phải AVL/Red-Black), nên nếu ISBN được thêm vào theo thứ tự đã sắp xếp sẵn, cây có thể suy biến thành danh sách liên kết (độ phức tạp xấu nhất O(n)).
- Undo chỉ lưu trong bộ nhớ (stack), không được lưu lại khi tắt chương trình hoặc ghi ra file.
- Tìm sách theo tên phải duyệt toàn bộ cây (O(n)) vì BST chỉ sắp xếp theo ISBN.
