#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <ctime>

using namespace std;

// ─────────────────────────────────────────
//  Book Class
// ─────────────────────────────────────────
class Book {
private:
    int    bookId;
    string title;
    string author;
    string genre;
    int    totalCopies;
    int    availableCopies;

public:
    Book() : bookId(0), totalCopies(0), availableCopies(0) {}

    Book(int id, string t, string a, string g, int copies)
        : bookId(id), title(t), author(a), genre(g),
          totalCopies(copies), availableCopies(copies) {}

    int    getId()        const { return bookId; }
    string getTitle()     const { return title; }
    string getAuthor()    const { return author; }
    string getGenre()     const { return genre; }
    int    getTotal()     const { return totalCopies; }
    int    getAvailable() const { return availableCopies; }
    bool   isAvailable()  const { return availableCopies > 0; }

    bool issueBook() {
        if (availableCopies <= 0) return false;
        availableCopies--;
        return true;
    }

    bool returnBook() {
        if (availableCopies >= totalCopies) return false;
        availableCopies++;
        return true;
    }

    void display() const {
        cout << left
             << setw(6)  << bookId
             << setw(28) << title.substr(0, 27)
             << setw(20) << author.substr(0, 19)
             << setw(14) << genre.substr(0, 13)
             << setw(7)  << totalCopies
             << availableCopies << "\n";
    }

    void saveToFile(ofstream& fout) const {
        fout << bookId         << "\n"
             << title          << "\n"
             << author         << "\n"
             << genre          << "\n"
             << totalCopies    << "\n"
             << availableCopies << "\n";
    }

    void loadFromFile(ifstream& fin) {
        fin >> bookId >> ws;
        getline(fin, title);
        getline(fin, author);
        getline(fin, genre);
        fin >> totalCopies >> availableCopies;
        fin.ignore();
    }
};

// ─────────────────────────────────────────
//  Member Class
// ─────────────────────────────────────────
class Member {
private:
    int    memberId;
    string name;
    string phone;
    string email;
    int    booksIssued;   // current count
    static const int MAX_BOOKS = 3;

public:
    Member() : memberId(0), booksIssued(0) {}

    Member(int id, string n, string ph, string em)
        : memberId(id), name(n), phone(ph), email(em), booksIssued(0) {}

    int    getId()          const { return memberId; }
    string getName()        const { return name; }
    string getPhone()       const { return phone; }
    string getEmail()       const { return email; }
    int    getBooksIssued() const { return booksIssued; }
    bool   canBorrow()      const { return booksIssued < MAX_BOOKS; }

    void incrementIssued() { booksIssued++; }
    void decrementIssued() { if (booksIssued > 0) booksIssued--; }

    void display() const {
        cout << left
             << setw(7)  << memberId
             << setw(22) << name.substr(0, 21)
             << setw(14) << phone
             << setw(25) << email.substr(0, 24)
             << booksIssued << "/" << MAX_BOOKS << "\n";
    }

    void saveToFile(ofstream& fout) const {
        fout << memberId     << "\n"
             << name         << "\n"
             << phone        << "\n"
             << email        << "\n"
             << booksIssued  << "\n";
    }

    void loadFromFile(ifstream& fin) {
        fin >> memberId >> ws;
        getline(fin, name);
        getline(fin, phone);
        getline(fin, email);
        fin >> booksIssued;
        fin.ignore();
    }
};

// ─────────────────────────────────────────
//  BorrowRecord Structure
// ─────────────────────────────────────────
struct BorrowRecord {
    int    recordId;
    int    memberId;
    int    bookId;
    string memberName;
    string bookTitle;
    string issueDate;
    string returnDate;   // empty if not yet returned
    bool   returned;

    string currentDate() {
        time_t t = time(0);
        struct tm* now = localtime(&t);
        char buf[20];
        strftime(buf, sizeof(buf), "%d-%m-%Y", now);
        return string(buf);
    }

    void saveToFile(ofstream& fout) const {
        fout << recordId   << "\n"
             << memberId   << "\n"
             << bookId     << "\n"
             << memberName << "\n"
             << bookTitle  << "\n"
             << issueDate  << "\n"
             << returnDate << "\n"
             << returned   << "\n";
    }

    void loadFromFile(ifstream& fin) {
        fin >> recordId >> memberId >> bookId;
        fin.ignore();
        getline(fin, memberName);
        getline(fin, bookTitle);
        getline(fin, issueDate);
        getline(fin, returnDate);
        fin >> returned;
        fin.ignore();
    }
};

// ─────────────────────────────────────────
//  Library Class
// ─────────────────────────────────────────
class Library {
private:
    vector<Book>         books;
    vector<Member>       members;
    vector<BorrowRecord> records;

    const string BOOKS_FILE   = "books.dat";
    const string MEMBERS_FILE = "members.dat";
    const string RECORDS_FILE = "records.dat";

    int nextBookId()   { int m=1000; for(auto& b:books)   if(b.getId()>m) m=b.getId(); return m+1; }
    int nextMemberId() { int m=2000; for(auto& m2:members) if(m2.getId()>m) m=m2.getId(); return m+1; }
    int nextRecordId() { int m=0;   for(auto& r:records)  if(r.recordId>m) m=r.recordId; return m+1; }

    Book*   findBook(int id)   { for(auto& b:books)   if(b.getId()==id)   return &b; return nullptr; }
    Member* findMember(int id) { for(auto& m:members) if(m.getId()==id)   return &m; return nullptr; }

    void saveBooks() {
        ofstream f(BOOKS_FILE, ios::trunc);
        f << books.size() << "\n";
        for(auto& b:books) b.saveToFile(f);
    }
    void saveMembers() {
        ofstream f(MEMBERS_FILE, ios::trunc);
        f << members.size() << "\n";
        for(auto& m:members) m.saveToFile(f);
    }
    void saveRecords() {
        ofstream f(RECORDS_FILE, ios::trunc);
        f << records.size() << "\n";
        for(auto& r:records) r.saveToFile(f);
    }

    void loadBooks() {
        ifstream f(BOOKS_FILE); if(!f.is_open()) return;
        int n; f>>n; f.ignore(); books.clear();
        for(int i=0;i<n;i++){ Book b; b.loadFromFile(f); books.push_back(b); }
    }
    void loadMembers() {
        ifstream f(MEMBERS_FILE); if(!f.is_open()) return;
        int n; f>>n; f.ignore(); members.clear();
        for(int i=0;i<n;i++){ Member m; m.loadFromFile(f); members.push_back(m); }
    }
    void loadRecords() {
        ifstream f(RECORDS_FILE); if(!f.is_open()) return;
        int n; f>>n; f.ignore(); records.clear();
        for(int i=0;i<n;i++){ BorrowRecord r; r.loadFromFile(f); records.push_back(r); }
    }

    void printBookHeader() {
        cout << "\n" << string(80, '-') << "\n";
        cout << left << setw(6)<<"ID" << setw(28)<<"Title" << setw(20)<<"Author"
             << setw(14)<<"Genre" << setw(7)<<"Total" << "Avail\n";
        cout << string(80, '-') << "\n";
    }
    void printMemberHeader() {
        cout << "\n" << string(80, '-') << "\n";
        cout << left << setw(7)<<"ID" << setw(22)<<"Name" << setw(14)<<"Phone"
             << setw(25)<<"Email" << "Books\n";
        cout << string(80, '-') << "\n";
    }

public:
    Library() { loadBooks(); loadMembers(); loadRecords(); }
    ~Library() { saveBooks(); saveMembers(); saveRecords(); }

    // ── 1. Add Book ──
    void addBook() {
        string title, author, genre; int copies;
        cin.ignore();
        cout << "\n--- Add New Book ---\n";
        cout << "Title   : "; getline(cin, title);
        cout << "Author  : "; getline(cin, author);
        cout << "Genre   : "; getline(cin, genre);
        cout << "Copies  : "; cin >> copies;
        int id = nextBookId();
        books.push_back(Book(id, title, author, genre, copies));
        saveBooks();
        cout << "[SUCCESS] Book added with ID: " << id << "\n";
    }

    // ── 2. Display All Books ──
    void displayAllBooks() {
        if(books.empty()){ cout<<"\n[INFO] No books found.\n"; return; }
        printBookHeader();
        for(auto& b:books) b.display();
        cout << string(80,'-') << "\nTotal Books: " << books.size() << "\n";
    }

    // ── 3. Search by Title ──
    void searchByTitle() {
        string query; cin.ignore();
        cout << "\nEnter title to search: "; getline(cin, query);
        string q = query;
        transform(q.begin(), q.end(), q.begin(), ::tolower);
        bool found = false;
        printBookHeader();
        for(auto& b:books){
            string t = b.getTitle();
            transform(t.begin(), t.end(), t.begin(), ::tolower);
            if(t.find(q) != string::npos){ b.display(); found = true; }
        }
        if(!found) cout << "[NOT FOUND] No book matching \"" << query << "\".\n";
        else cout << string(80,'-') << "\n";
    }

    // ── 4. Search by Author ──
    void searchByAuthor() {
        string query; cin.ignore();
        cout << "\nEnter author to search: "; getline(cin, query);
        string q = query;
        transform(q.begin(), q.end(), q.begin(), ::tolower);
        bool found = false;
        printBookHeader();
        for(auto& b:books){
            string a = b.getAuthor();
            transform(a.begin(), a.end(), a.begin(), ::tolower);
            if(a.find(q) != string::npos){ b.display(); found = true; }
        }
        if(!found) cout << "[NOT FOUND] No book by author \"" << query << "\".\n";
        else cout << string(80,'-') << "\n";
    }

    // ── 5. Add Member ──
    void addMember() {
        string name, phone, email;
        cin.ignore();
        cout << "\n--- Register New Member ---\n";
        cout << "Name    : "; getline(cin, name);
        cout << "Phone   : "; getline(cin, phone);
        cout << "Email   : "; getline(cin, email);
        int id = nextMemberId();
        members.push_back(Member(id, name, phone, email));
        saveMembers();
        cout << "[SUCCESS] Member registered with ID: " << id << "\n";
    }

    // ── 6. Display All Members ──
    void displayAllMembers() {
        if(members.empty()){ cout<<"\n[INFO] No members found.\n"; return; }
        printMemberHeader();
        for(auto& m:members) m.display();
        cout << string(80,'-') << "\nTotal Members: " << members.size() << "\n";
    }

    // ── 7. Issue Book ──
    void issueBook() {
        int mid, bid;
        cout << "\nMember ID : "; cin >> mid;
        Member* mem = findMember(mid);
        if(!mem){ cout<<"[ERROR] Member not found.\n"; return; }
        if(!mem->canBorrow()){ cout<<"[ERROR] Member has reached max borrow limit (3).\n"; return; }

        cout << "Book ID   : "; cin >> bid;
        Book* book = findBook(bid);
        if(!book){ cout<<"[ERROR] Book not found.\n"; return; }
        if(!book->isAvailable()){ cout<<"[ERROR] No copies available right now.\n"; return; }

        book->issueBook();
        mem->incrementIssued();

        BorrowRecord r;
        r.recordId  = nextRecordId();
        r.memberId  = mid;
        r.bookId    = bid;
        r.memberName= mem->getName();
        r.bookTitle = book->getTitle();
        r.issueDate = r.currentDate();
        r.returnDate= "";
        r.returned  = false;
        records.push_back(r);

        saveBooks(); saveMembers(); saveRecords();
        cout << "[SUCCESS] \"" << book->getTitle() << "\" issued to " << mem->getName() << ".\n";
        cout << "Issue Date : " << r.issueDate << " | Record ID: " << r.recordId << "\n";
    }

    // ── 8. Return Book ──
    void returnBook() {
        int recId;
        cout << "\nEnter Record ID to return: "; cin >> recId;
        for(auto& r : records){
            if(r.recordId == recId && !r.returned){
                r.returned   = true;
                r.returnDate = r.currentDate();

                Book*   book = findBook(r.bookId);
                Member* mem  = findMember(r.memberId);
                if(book) book->returnBook();
                if(mem)  mem->decrementIssued();

                saveBooks(); saveMembers(); saveRecords();
                cout << "[SUCCESS] \"" << r.bookTitle << "\" returned by "
                     << r.memberName << " on " << r.returnDate << ".\n";
                return;
            }
        }
        cout << "[ERROR] Record not found or already returned.\n";
    }

    // ── 9. View Borrow Records ──
    void viewRecords() {
        if(records.empty()){ cout<<"\n[INFO] No borrow records found.\n"; return; }
        cout << "\n" << string(85,'-') << "\n";
        cout << left << setw(7)<<"RecID" << setw(8)<<"MemID" << setw(7)<<"BkID"
             << setw(18)<<"Member" << setw(22)<<"Book"
             << setw(12)<<"Issued" << setw(12)<<"Returned" << "Status\n";
        cout << string(85,'-') << "\n";
        for(auto& r:records){
            cout << left << setw(7) << r.recordId
                 << setw(8) << r.memberId
                 << setw(7) << r.bookId
                 << setw(18) << r.memberName.substr(0,17)
                 << setw(22) << r.bookTitle.substr(0,21)
                 << setw(12) << r.issueDate
                 << setw(12) << (r.returnDate.empty() ? "-" : r.returnDate)
                 << (r.returned ? "Returned" : "Issued") << "\n";
        }
        cout << string(85,'-') << "\n";
    }

    // ── 10. Delete Book ──
    void deleteBook() {
        int id; cout << "\nEnter Book ID to delete: "; cin >> id;
        auto it = remove_if(books.begin(), books.end(),
                            [id](const Book& b){ return b.getId()==id; });
        if(it == books.end()){ cout<<"[ERROR] Book not found.\n"; return; }
        char c; cout << "Confirm delete? (y/n): "; cin >> c;
        if(tolower(c)!='y'){ cout<<"[CANCELLED]\n"; return; }
        books.erase(it, books.end());
        saveBooks();
        cout << "[SUCCESS] Book deleted.\n";
    }
};

// ─────────────────────────────────────────
//  Menu
// ─────────────────────────────────────────
void showMenu() {
    cout << "\n╔══════════════════════════════════════╗\n";
    cout <<   "║      LIBRARY MANAGEMENT SYSTEM       ║\n";
    cout <<   "╠══════════════════════════════════════╣\n";
    cout <<   "║  --- BOOK OPERATIONS ---             ║\n";
    cout <<   "║  1. Add Book                         ║\n";
    cout <<   "║  2. Display All Books                ║\n";
    cout <<   "║  3. Search Book by Title             ║\n";
    cout <<   "║  4. Search Book by Author            ║\n";
    cout <<   "║  5. Delete Book                      ║\n";
    cout <<   "║  --- MEMBER OPERATIONS ---           ║\n";
    cout <<   "║  6. Register Member                  ║\n";
    cout <<   "║  7. Display All Members              ║\n";
    cout <<   "║  --- BORROW OPERATIONS ---           ║\n";
    cout <<   "║  8. Issue Book                       ║\n";
    cout <<   "║  9. Return Book                      ║\n";
    cout <<   "║  10. View Borrow Records             ║\n";
    cout <<   "║  11. Exit                            ║\n";
    cout <<   "╚══════════════════════════════════════╝\n";
    cout <<   "Enter your choice: ";
}

int main() {
    Library lib;
    int choice;
    do {
        showMenu();
        cin >> choice;
        switch(choice) {
            case 1:  lib.addBook();          break;
            case 2:  lib.displayAllBooks();  break;
            case 3:  lib.searchByTitle();    break;
            case 4:  lib.searchByAuthor();   break;
            case 5:  lib.deleteBook();       break;
            case 6:  lib.addMember();        break;
            case 7:  lib.displayAllMembers();break;
            case 8:  lib.issueBook();        break;
            case 9:  lib.returnBook();       break;
            case 10: lib.viewRecords();      break;
            case 11: cout<<"\nGoodbye!\n";   break;
            default: cout<<"\n[ERROR] Invalid choice.\n";
        }
    } while(choice != 11);
    return 0;
}
