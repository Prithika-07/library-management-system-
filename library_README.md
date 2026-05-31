# Library Management System

A console-based **Library Management System** built in **C++** using **Object-Oriented Programming** and **File Handling** that efficiently manages books, members, and borrowing records.

---

## Features

- **Add & Delete Books** — Manage library book inventory with copy tracking
- **Search by Title or Author** — Case-insensitive keyword search
- **Register Members** — Add library members with contact details
- **Issue Book** — Issue books to members (max 3 books per member)
- **Return Book** — Process book returns with date tracking
- **Borrow Records** — Full history of all issue/return transactions
- **Persistent Storage** — All data saved across sessions using file handling

---

## How to Compile & Run

### Linux / macOS
```bash
g++ -o library_management library_management.cpp
./library_management
```

### Windows (MinGW / g++)
```bash
g++ -o library_management.exe library_management.cpp
library_management.exe
```

---

## Menu Options

| Option | Feature |
|--------|---------|
| 1  | Add Book |
| 2  | Display All Books |
| 3  | Search Book by Title |
| 4  | Search Book by Author |
| 5  | Delete Book |
| 6  | Register Member |
| 7  | Display All Members |
| 8  | Issue Book |
| 9  | Return Book |
| 10 | View All Borrow Records |
| 11 | Exit |

---

## OOP Concepts Used

| Concept | Where Used |
|---------|-----------|
| **Class** | `Book`, `Member`, `Library` |
| **Encapsulation** | Private members with public methods |
| **Constructor** | Object initialization for Book & Member |
| **Destructor** | Auto-save all data on program exit |
| **Struct** | `BorrowRecord` for transaction history |
| **Vector of Objects** | Stores all books, members, records |

---

## File Structure

```
library_management.cpp   → Main source code
books.dat                → Persistent book data
members.dat              → Persistent member data
records.dat              → Persistent borrow/return records
README.md                → Project documentation
```

---

## Technologies Used

- **Language:** C++
- **Concepts:** OOP (Classes, Encapsulation, Destructor), File I/O, Structs, Vectors, String Search

---

## Author

Your Name — [Your GitHub Profile](https://github.com/yourusername)
