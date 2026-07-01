/*
 * ============================================================
 * Library.cpp  -  FILE CAI DAT (Implementation file)
 * ============================================================
 * Vai tro cua file nay:
 *   - Chua phan THAN HAM (cai dat chi tiet) cho tat ca cac phuong thuc
 *     da duoc KHAI BAO trong Library.h.
 *   - Cu phap "TenClass::tenHam(...) { ... }" dung de noi mot ham
 *     voi class ma no thuoc ve - day la cach C++ tach khai bao
 *     (trong .h) ra khoi cai dat (trong .cpp).
 *   - Loi ich cua viec tach file: khi sua logic ben trong mot ham,
 *     ta chi can bien dich lai Library.cpp, khong can bien dich lai
 *     toan bo cac file khac co include Library.h -> tiet kiem thoi
 *     gian bien dich cho du an lon; dong thoi giup nguoi doc code
 *     "nhin tong quan" nhanh qua file .h truoc khi di vao chi tiet.
 */

#include "Library.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std; // Dat o day (file .cpp) la an toan vi pham vi chi gioi han trong file nay

// ============================================================
// 1. BOOKBST - CAI DAT
// ============================================================

// Ham them de quy: tim vi tri dung theo quy tac BST (so sanh ISBN dang chuoi)
// Tra ve con tro toi node vua them, hoac nullptr neu ISBN da ton tai
BookNode* BookBST::insert(unique_ptr<BookNode>& node, const Book& b) {
    if (!node) { // Den duoc vi tri trong (la cay) -> tao node moi tai day
        node = make_unique<BookNode>(b);
        return node.get();
    }
    if (b.isbn < node->book.isbn) return insert(node->left, b);   // Di sang trai
    if (b.isbn > node->book.isbn) return insert(node->right, b);  // Di sang phai
    return nullptr; // ISBN trung -> khong cho them
}

// Tim kiem de quy theo ISBN, tan dung tinh chat sap xep cua BST
BookNode* BookBST::search(const unique_ptr<BookNode>& node, const string& isbn) const {
    if (!node) return nullptr;
    if (isbn == node->book.isbn) return node.get();
    return isbn < node->book.isbn ? search(node->left, isbn)
                                   : search(node->right, isbn);
}

// Duyet cay theo thu tu "In-order" (Trai -> Goc -> Phai) -> ket qua la
// danh sach sach DA DUOC SAP XEP tang dan theo ISBN
void BookBST::inorder(const unique_ptr<BookNode>& node, vector<Book>& out) const {
    if (!node) return;
    inorder(node->left, out);
    out.push_back(node->book);
    inorder(node->right, out);
}

// Tim node co ISBN nho nhat trong mot cay con -> dung khi xoa node co 2 con
BookNode* BookBST::findMin(const unique_ptr<BookNode>& node) const {
    BookNode* cur = node.get();
    while (cur->left) cur = cur->left.get();
    return cur;
}

// Xoa mot node theo ISBN - 3 truong hop kinh dien cua xoa trong BST
bool BookBST::remove(unique_ptr<BookNode>& node, const string& isbn) {
    if (!node) return false;
    if (isbn < node->book.isbn) return remove(node->left, isbn);
    if (isbn > node->book.isbn) return remove(node->right, isbn);

    if (!node->left && !node->right) {
        node.reset(); // Truong hop 1: la cay -> xoa thang
    } else if (!node->left) {
        node = move(node->right); // Truong hop 2: chi co con phai
    } else if (!node->right) {
        node = move(node->left);  // Truong hop 2: chi co con trai
    } else {
        // Truong hop 3: co ca 2 con -> tim successor (nho nhat ben phai)
        BookNode* successor = findMin(node->right);
        node->book = successor->book;
        remove(node->right, successor->book.isbn);
    }
    return true;
}

// ----- Cac ham public goi xuong ham de quy private -----
BookNode* BookBST::insert(const Book& b) { return insert(root, b); }
BookNode* BookBST::search(const string& isbn) const { return search(root, isbn); }
bool BookBST::remove(const string& isbn) { return remove(root, isbn); }

vector<Book> BookBST::getAllSorted() const {
    vector<Book> out;
    inorder(root, out);
    return out;
}

// Tim sach theo TEN: BST chi sap theo ISBN nen phai duyet TOAN BO cay (O(n))
vector<Book> BookBST::searchByTitle(const string& keyword) const {
    vector<Book> all = getAllSorted();
    vector<Book> result;
    for (auto& b : all) {
        if (b.title.find(keyword) != string::npos) result.push_back(b);
    }
    return result;
}

// ============================================================
// 2. READER - CAI DAT
// ============================================================

// Dem so sach DANG muon (chua tra) bang cach duyet qua history
int Reader::countActiveBorrows() const {
    int c = 0;
    for (auto& r : history) if (!r.returned) c++;
    return c;
}

// Doc gia con duoc muon them sach hay khong (chua vuot gioi han)
bool Reader::canBorrow() const { return countActiveBorrows() < maxBorrowLimit; }

// ============================================================
// 2.b READERLIST - CAI DAT
// ============================================================

// Them doc gia moi vao DAU danh sach (O(1))
Reader* ReaderList::add(const Reader& r) {
    if (find(r.readerId)) return nullptr; // Kiem tra trung ID truoc khi them
    auto node = make_unique<ReaderNode>(r);
    node->next = move(head);
    head = move(node);
    return &head->data;
}

// Tim doc gia theo ID - duyet tuan tu (O(n))
Reader* ReaderList::find(const string& id) const {
    ReaderNode* cur = head.get();
    while (cur) {
        if (cur->data.readerId == id) return &cur->data;
        cur = cur->next.get();
    }
    return nullptr;
}

// Xoa doc gia theo ID
bool ReaderList::remove(const string& id) {
    ReaderNode* cur = head.get();
    ReaderNode* prev = nullptr;
    while (cur) {
        if (cur->data.readerId == id) {
            if (prev) prev->next = move(cur->next);
            else head = move(cur->next);
            return true;
        }
        prev = cur;
        cur = cur->next.get();
    }
    return false;
}

// Lay toan bo doc gia duoi dang vector con tro
vector<Reader*> ReaderList::getAll() const {
    vector<Reader*> out;
    ReaderNode* cur = head.get();
    while (cur) { out.push_back(&cur->data); cur = cur->next.get(); }
    return out;
}

// ============================================================
// 3. LIBRARYSYSTEM - CAI DAT
// ============================================================

// ---------- SACH ----------

void LibrarySystem::addBook(const string& isbn, const string& title, const string& author,
                             int year, int copies) {
    BookNode* node = books.insert(Book(isbn, title, author, year, copies));
    if (!node) { cout << "Loi: ISBN da ton tai!\n"; return; }
    cout << "Da them sach: " << title << "\n";

    // Dang ky hanh dong hoan tac: neu Undo thi xoa lai sach vua them
    history.push({"Them sach " + isbn, [this, isbn]() {
        books.remove(isbn);
        cout << "[Undo] Da go bo sach " << isbn << "\n";
    }});
}

void LibrarySystem::removeBook(const string& isbn) {
    BookNode* node = books.search(isbn);
    if (!node) { cout << "Khong tim thay sach!\n"; return; }
    if (node->book.availableCopies != node->book.totalCopies) {
        cout << "Khong the xoa: sach dang co nguoi muon!\n"; return;
    }
    books.remove(isbn);
    cout << "Da xoa sach " << isbn << "\n";
}

void LibrarySystem::searchByIsbn(const string& isbn) const {
    BookNode* node = books.search(isbn);
    if (!node) { cout << "Khong tim thay!\n"; return; }
    printBook(node->book);
}

void LibrarySystem::searchByTitle(const string& keyword) const {
    auto results = books.searchByTitle(keyword);
    if (results.empty()) { cout << "Khong tim thay sach nao!\n"; return; }
    for (auto& b : results) printBook(b);
}

void LibrarySystem::listAllBooks() const {
    for (auto& b : books.getAllSorted()) printBook(b);
}

// ---------- DOC GIA ----------

void LibrarySystem::addReader(const string& id, const string& name, const string& email) {
    if (!readers.add(Reader(id, name, email))) {
        cout << "Loi: ID doc gia da ton tai!\n"; return;
    }
    cout << "Da them doc gia: " << name << "\n";
}

// ---------- MUON / TRA ----------

void LibrarySystem::borrowBook(const string& readerId, const string& isbn) {
    Reader* reader = readers.find(readerId);
    BookNode* node = books.search(isbn);
    if (!reader) { cout << "Khong tim thay doc gia!\n"; return; }
    if (!node) { cout << "Khong tim thay sach!\n"; return; }
    if (!reader->canBorrow()) {
        cout << "Doc gia da dat gioi han muon sach!\n"; return;
    }

    if (node->book.availableCopies <= 0) {
        // Het sach -> dua doc gia vao hang doi (Queue, FIFO)
        waitQueue[isbn].push(readerId);
        cout << "Sach het, " << reader->name << " da vao hang cho.\n";
        return;
    }

    node->book.availableCopies--;
    node->book.timesBorrowed++;
    reader->totalBorrows++;
    BorrowRecord rec{isbn, time(nullptr), 0, false};
    reader->history.push_back(rec);

    cout << reader->name << " da muon sach \"" << node->book.title << "\"\n";

    history.push({"Muon sach " + isbn + " boi " + readerId,
        [this, readerId, isbn]() {
            Reader* r = readers.find(readerId);
            BookNode* n = books.search(isbn);
            if (r && n) {
                n->book.availableCopies++;
                n->book.timesBorrowed--;
                r->totalBorrows--;
                for (auto it = r->history.rbegin(); it != r->history.rend(); ++it) {
                    if (it->isbn == isbn && !it->returned) { r->history.erase((it + 1).base()); break; }
                }
                cout << "[Undo] Da hoan tac muon sach " << isbn << "\n";
            }
        }});
}

void LibrarySystem::returnBook(const string& readerId, const string& isbn) {
    Reader* reader = readers.find(readerId);
    BookNode* node = books.search(isbn);
    if (!reader || !node) { cout << "Khong tim thay doc gia hoac sach!\n"; return; }

    bool found = false;
    for (auto& r : reader->history) {
        if (r.isbn == isbn && !r.returned) {
            r.returned = true;
            r.returnDate = time(nullptr);
            found = true;
            break;
        }
    }
    if (!found) { cout << "Doc gia chua muon sach nay!\n"; return; }

    node->book.availableCopies++;
    cout << reader->name << " da tra sach \"" << node->book.title << "\"\n";

    // Kiem tra hang doi cho sach nay
    auto qit = waitQueue.find(isbn);
    if (qit != waitQueue.end() && !qit->second.empty()) {
        string nextReaderId = qit->second.front();
        qit->second.pop();
        Reader* nextReader = readers.find(nextReaderId);
        cout << "Thong bao: " << (nextReader ? nextReader->name : nextReaderId)
             << " dang xep hang, sach hien co the muon!\n";
    }

    history.push({"Tra sach " + isbn + " boi " + readerId,
        [this, readerId, isbn]() {
            Reader* r = readers.find(readerId);
            BookNode* n = books.search(isbn);
            if (r && n) {
                n->book.availableCopies--;
                for (auto it = r->history.rbegin(); it != r->history.rend(); ++it) {
                    if (it->isbn == isbn && it->returned) { it->returned = false; break; }
                }
                cout << "[Undo] Da hoan tac tra sach " << isbn << "\n";
            }
        }});
}

// ---------- UNDO ----------

void LibrarySystem::undo() {
    if (history.empty()) { cout << "Khong co thao tac nao de hoan tac!\n"; return; }
    UndoAction action = history.top(); // Lay thao tac tren cung (LIFO)
    history.pop();
    cout << "Dang hoan tac: " << action.description << "\n";
    action.undoFn();
}

// ---------- THONG KE ----------

void LibrarySystem::mostBorrowedBook() const {
    auto all = books.getAllSorted();
    if (all.empty()) { cout << "Chua co sach!\n"; return; }
    auto best = max_element(all.begin(), all.end(),
        [](const Book& a, const Book& b) { return a.timesBorrowed < b.timesBorrowed; });
    cout << "Sach duoc muon nhieu nhat: " << best->title
         << " (" << best->timesBorrowed << " lan)\n";
}

void LibrarySystem::mostActiveReader() const {
    auto all = readers.getAll();
    if (all.empty()) { cout << "Chua co doc gia!\n"; return; }
    auto best = max_element(all.begin(), all.end(),
        [](Reader* a, Reader* b) { return a->totalBorrows < b->totalBorrows; });
    cout << "Doc gia tich cuc nhat: " << (*best)->name
         << " (" << (*best)->totalBorrows << " lan muon)\n";
}

// ---------- FILE I/O ----------

void LibrarySystem::saveToFile(const string& path) const {
    ofstream out(path);
    for (auto& b : books.getAllSorted()) {
        out << "BOOK|" << b.isbn << "|" << b.title << "|" << b.author << "|"
            << b.publishYear << "|" << b.totalCopies << "|" << b.availableCopies
            << "|" << b.timesBorrowed << "\n";
    }
    for (auto* r : readers.getAll()) {
        out << "READER|" << r->readerId << "|" << r->name << "|" << r->email << "|"
            << r->maxBorrowLimit << "|" << r->totalBorrows << "\n";
    }
    cout << "Da luu du lieu vao " << path << "\n";
}

void LibrarySystem::loadFromFile(const string& path) {
    ifstream in(path);
    if (!in) { cout << "Khong mo duoc file!\n"; return; }
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string tag;
        getline(ss, tag, '|');
        if (tag == "BOOK") {
            string isbn, title, author, y, tc, ac, tb;
            getline(ss, isbn, '|'); getline(ss, title, '|'); getline(ss, author, '|');
            getline(ss, y, '|'); getline(ss, tc, '|'); getline(ss, ac, '|'); getline(ss, tb, '|');
            Book b(isbn, title, author, stoi(y), stoi(tc));
            b.availableCopies = stoi(ac);
            b.timesBorrowed = tb.empty() ? 0 : stoi(tb);
            books.insert(b);
        } else if (tag == "READER") {
            string id, name, email, limit, total;
            getline(ss, id, '|'); getline(ss, name, '|'); getline(ss, email, '|');
            getline(ss, limit, '|'); getline(ss, total, '|');
            Reader r(id, name, email, limit.empty() ? 5 : stoi(limit));
            r.totalBorrows = total.empty() ? 0 : stoi(total);
            readers.add(r);
        }
    }
    cout << "Da nap du lieu tu " << path << "\n";
}

// ---------- HAM PHU TRO NOI BO ----------

void LibrarySystem::printBook(const Book& b) {
    cout << "[" << b.isbn << "] " << b.title << " - " << b.author
         << " (" << b.publishYear << ") | Con lai: "
         << b.availableCopies << "/" << b.totalCopies
         << " | Da muon: " << b.timesBorrowed << " lan\n";
}
