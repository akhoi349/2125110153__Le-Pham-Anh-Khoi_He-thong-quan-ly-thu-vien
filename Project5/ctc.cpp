/*
 * ============================================================
 * main.cpp  -  FILE CHUONG TRINH CHINH (Main / Entry point)
 * ============================================================
 * Vai tro cua file nay:
 *   - Chi chua giao dien dong lenh (CLI): in menu, doc lua chon
 *     cua nguoi dung, va GOI cac ham nghiep vu da duoc dinh nghia
 *     trong LibrarySystem (khai bao o Library.h, cai dat o Library.cpp).
 *   - File main.cpp KHONG can biet ben trong LibrarySystem hoat dong
 *     the nao (BST, linked list, stack...) - no chi can include
 *     Library.h va goi cac ham public. Day chinh la loi ich cua
 *     viec TACH KHAI BAO / CAI DAT: phan giao dien va phan logic
 *     nghiep vu hoan toan doc lap voi nhau.
 *
 * Cach bien dich 3 file nay voi nhau (vi du dung g++):
 *     g++ -std=c++17 main.cpp Library.cpp -o quanlythuvien
 *   (Library.h khong can dua vao lenh bien dich, vi no duoc
 *    "include" truc tiep ben trong main.cpp va Library.cpp roi)
 */

#include "Library.h"
#include <iostream>

using namespace std;

// In menu chuc nang ra man hinh
void printMenu() {
    cout << "\n===== HE THONG QUAN LY THU VIEN =====\n"
         << "1. Them sach\n"
         << "2. Xoa sach\n"
         << "3. Tim sach theo ISBN\n"
         << "4. Tim sach theo ten\n"
         << "5. Liet ke tat ca sach\n"
         << "6. Them doc gia\n"
         << "7. Muon sach\n"
         << "8. Tra sach\n"
         << "9. Undo thao tac gan nhat\n"
         << "10. Thong ke sach duoc muon nhieu nhat\n"
         << "11. Thong ke doc gia tich cuc nhat\n"
         << "12. Luu du lieu ra file\n"
         << "13. Nap du lieu tu file\n"
         << "0. Thoat\n"
         << "Chon: ";
}

int main() {
    LibrarySystem lib; // Doi tuong trung tam, dieu phoi toan bo nghiep vu thu vien
    int choice;

    while (true) { // Vong lap chinh, chay den khi nguoi dung chon "0. Thoat"
        printMenu();
        cin >> choice;
        cin.ignore(); // Bo ky tu '\n' con sot lai trong buffer, tranh getline() bi loi

        if (choice == 0) break;

        string isbn, title, author, id, name, email, path;
        int year, copies;

        switch (choice) {
            case 1: // Them sach
                cout << "ISBN: "; getline(cin, isbn);
                cout << "Ten sach: "; getline(cin, title);
                cout << "Tac gia: "; getline(cin, author);
                cout << "Nam xuat ban: "; cin >> year;
                cout << "So luong: "; cin >> copies;
                lib.addBook(isbn, title, author, year, copies);
                break;
            case 2: // Xoa sach theo ISBN
                cout << "ISBN can xoa: "; getline(cin, isbn);
                lib.removeBook(isbn);
                break;
            case 3: // Tim sach theo ISBN (chinh xac)
                cout << "ISBN: "; getline(cin, isbn);
                lib.searchByIsbn(isbn);
                break;
            case 4: // Tim sach theo tu khoa trong ten
                cout << "Tu khoa ten sach: "; getline(cin, title);
                lib.searchByTitle(title);
                break;
            case 5: // Liet ke toan bo sach
                lib.listAllBooks();
                break;
            case 6: // Them doc gia moi
                cout << "ID doc gia: "; getline(cin, id);
                cout << "Ten: "; getline(cin, name);
                cout << "Email: "; getline(cin, email);
                lib.addReader(id, name, email);
                break;
            case 7: // Muon sach
                cout << "ID doc gia: "; getline(cin, id);
                cout << "ISBN sach: "; getline(cin, isbn);
                lib.borrowBook(id, isbn);
                break;
            case 8: // Tra sach
                cout << "ID doc gia: "; getline(cin, id);
                cout << "ISBN sach: "; getline(cin, isbn);
                lib.returnBook(id, isbn);
                break;
            case 9: // Hoan tac (Undo) thao tac gan nhat
                lib.undo();
                break;
            case 10: // Thong ke sach duoc muon nhieu nhat
                lib.mostBorrowedBook();
                break;
            case 11: // Thong ke doc gia tich cuc nhat
                lib.mostActiveReader();
                break;
            case 12: // Luu toan bo du lieu ra file
                cout << "Duong dan file: "; getline(cin, path);
                lib.saveToFile(path);
                break;
            case 13: // Nap du lieu tu file da luu truoc do
                cout << "Duong dan file: "; getline(cin, path);
                lib.loadFromFile(path);
                break;
            default: // Lua chon khong nam trong menu
                cout << "Lua chon khong hop le!\n";
        }
    }

    cout << "Tam biet!\n";
    return 0;
}
