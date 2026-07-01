/*
 * ============================================================
 * Library.h  -  FILE KHAI BAO (Header / Declaration file)
 * ============================================================
 * Vai tro cua file nay:
 *   - Khai bao cau truc du lieu (struct) va lop (class) se duoc dung
 *     trong toan bo chuong trinh: Book, BST, Reader, LinkedList,
 *     UndoAction, LibrarySystem.
 *   - Voi cac ham/phuong thuc PHUC TAP (co nhieu dong logic), file nay
 *     CHI khai bao chu ky ham (prototype), phan cai dat that su nam
 *     o file Library.cpp.
 *   - Voi cac ham/constructor RAT DON GIAN (1-2 dong), van co the
 *     dinh nghia ngay tai day (inline) - day la thuc hanh pho bien
 *     trong C++ de trinh bien dich de toi uu hoa.
 *
 * #ifndef / #define / #endif  o duoi day goi la "include guard":
 *   neu file Library.h vo tinh duoc include nhieu lan (vi du do
 *   nhieu file .cpp khac nhau cung include no), no chi duoc dinh
 *   nghia MOT LAN DUY NHAT, tranh loi "redefinition".
 */

#ifndef LIBRARY_H
#define LIBRARY_H

#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <functional>
#include <ctime>
#include <memory>


// ============================================================
// 1. BOOK + BST
// ============================================================

// ----- Cau truc luu thong tin mot quyen sach -----
struct Book {
    std::string isbn;             // Ma ISBN - khoa duy nhat de phan biet sach
    std::string title;             // Ten sach
    std::string author;             // Tac gia
    int publishYear;                // Nam xuat ban
    int totalCopies;                // Tong so ban sach co trong thu vien
    int availableCopies;            // So ban hien con (chua co nguoi muon)
    int timesBorrowed = 0;          // Dem so lan sach nay duoc muon -> phuc vu thong ke

    Book() = default; // Constructor mac dinh - don gian nen de inline ngay tai day

    // Constructor co tham so - cung kha don gian, giu inline cho gon
    Book(std::string isbn_, std::string title_, std::string author_, int year, int copies)
        : isbn(std::move(isbn_)), title(std::move(title_)), author(std::move(author_)),
          publishYear(year), totalCopies(copies), availableCopies(copies) {}
};

// ----- Mot nut (node) trong cay BST, moi nut chua mot Book -----
struct BookNode {
    Book book;
    std::unique_ptr<BookNode> left;   // Con trai: sach co ISBN nho hon
    std::unique_ptr<BookNode> right;  // Con phai: sach co ISBN lon hon
    BookNode(const Book& b) : book(b) {}
};

// ----- Cay nhi phan tim kiem (BST) quan ly toan bo sach -----
// Cac ham de quy (insert/search/remove/inorder/findMin) la logic phuc tap,
// nen CHI khai bao prototype tai day, cai dat chi tiet o Library.cpp
class BookBST {
private:
    std::unique_ptr<BookNode> root;

    BookNode* insert(std::unique_ptr<BookNode>& node, const Book& b);
    BookNode* search(const std::unique_ptr<BookNode>& node, const std::string& isbn) const;
    void inorder(const std::unique_ptr<BookNode>& node, std::vector<Book>& out) const;
    BookNode* findMin(const std::unique_ptr<BookNode>& node) const;
    bool remove(std::unique_ptr<BookNode>& node, const std::string& isbn);

public:
    BookNode* insert(const Book& b);
    BookNode* search(const std::string& isbn) const;
    bool remove(const std::string& isbn);
    std::vector<Book> getAllSorted() const;
    std::vector<Book> searchByTitle(const std::string& keyword) const;
};

// ============================================================
// 2. READER + LINKED LIST (tu cai dat)
// ============================================================

// ----- Mot ban ghi muon/tra sach cua doc gia -----
struct BorrowRecord {
    std::string isbn;
    time_t borrowDate;
    time_t returnDate = 0;
    bool returned = false;
};

// ----- Thong tin mot doc gia -----
struct Reader {
    std::string readerId;
    std::string name;
    std::string email;
    int maxBorrowLimit;
    int totalBorrows = 0;
    std::vector<BorrowRecord> history;

    Reader(std::string id, std::string n, std::string e, int limit = 5)
        : readerId(std::move(id)), name(std::move(n)), email(std::move(e)), maxBorrowLimit(limit) {}

    // Hai ham nay co logic (vong lap) nen tach phan cai dat ra Library.cpp
    int countActiveBorrows() const;
    bool canBorrow() const;
};

// ----- Mot nut trong danh sach lien ket doc gia -----
struct ReaderNode {
    Reader data;
    std::unique_ptr<ReaderNode> next;
    ReaderNode(const Reader& r) : data(r) {}
};

// ----- Danh sach lien ket (linked list) quan ly tat ca doc gia -----
class ReaderList {
private:
    std::unique_ptr<ReaderNode> head;

public:
    Reader* add(const Reader& r);
    Reader* find(const std::string& id) const;
    bool remove(const std::string& id);
    std::vector<Reader*> getAll() const;
};

// ============================================================
// 3. UNDO ACTION (Stack)
// ============================================================
struct UndoAction {
    std::string description;
    std::function<void()> undoFn;
};

// ============================================================
// 4. LIBRARY SYSTEM - ket noi tat ca cau truc
// ============================================================
class LibrarySystem {
private:
    BookBST books;
    ReaderList readers;
    std::unordered_map<std::string, std::queue<std::string>> waitQueue;
    std::stack<UndoAction> history;

    // Ham phu tro noi bo, khong can goi tu ben ngoai class
    static void printBook(const Book& b);

public:
    // ---------- SACH ----------
    void addBook(const std::string& isbn, const std::string& title, const std::string& author,
                 int year, int copies);
    void removeBook(const std::string& isbn);
    void searchByIsbn(const std::string& isbn) const;
    void searchByTitle(const std::string& keyword) const;
    void listAllBooks() const;

    // ---------- DOC GIA ----------
    void addReader(const std::string& id, const std::string& name, const std::string& email);

    // ---------- MUON / TRA ----------
    void borrowBook(const std::string& readerId, const std::string& isbn);
    void returnBook(const std::string& readerId, const std::string& isbn);

    // ---------- UNDO ----------
    void undo();

    // ---------- THONG KE ----------
    void mostBorrowedBook() const;
    void mostActiveReader() const;

    // ---------- FILE I/O ----------
    void saveToFile(const std::string& path) const;
    void loadFromFile(const std::string& path);
};

#endif // LIBRARY_H
