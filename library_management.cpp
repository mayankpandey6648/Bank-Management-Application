/*
    Library Management System
    --------------------------
    A C++ console application that manages books, members, and borrowing
    records using Object-Oriented Programming and file handling for
    persistent storage.

*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <limits>
#include <string>
#include <algorithm>

using namespace std;

const string BOOKS_FILE = "books.txt";
const string MEMBERS_FILE = "members.txt";

// Utility: case-insensitive substring search

bool containsIgnoreCase(const string& text, const string& query) {
    string t = text, q = query;
    transform(t.begin(), t.end(), t.begin(), ::tolower);
    transform(q.begin(), q.end(), q.begin(), ::tolower);
    return t.find(q) != string::npos;
}

// Book class: represents a single book in the library

class Book {
private:
    int bookId;
    string title;
    string author;
    bool issued;
    int issuedToMemberId; // -1 if not issued

public:
    Book() : bookId(0), title(""), author(""), issued(false), issuedToMemberId(-1) {}

    Book(int id, const string& t, const string& a, bool iss, int memberId)
        : bookId(id), title(t), author(a), issued(iss), issuedToMemberId(memberId) {}

    // Getters
    int getId() const { return bookId; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool isIssued() const { return issued; }
    int getIssuedTo() const { return issuedToMemberId; }

    // Actions
    void issueTo(int memberId) {
        issued = true;
        issuedToMemberId = memberId;
    }

    void returnBook() {
        issued = false;
        issuedToMemberId = -1;
    }

    void display() const {
        cout << left << setw(6) << bookId
             << setw(25) << title
             << setw(20) << author
             << setw(10) << (issued ? "Issued" : "Available")
             << (issued ? to_string(issuedToMemberId) : "-") << "\n";
    }

    // Serialize: id|title|author|issued(0/1)|issuedToMemberId
    string toFileString() const {
        stringstream ss;
        ss << bookId << "|" << title << "|" << author << "|"
           << (issued ? 1 : 0) << "|" << issuedToMemberId;
        return ss.str();
    }

    static Book fromFileString(const string& line) {
        stringstream ss(line);
        string idStr, t, a, issStr, memStr;
        getline(ss, idStr, '|');
        getline(ss, t, '|');
        getline(ss, a, '|');
        getline(ss, issStr, '|');
        getline(ss, memStr, '|');
        return Book(stoi(idStr), t, a, issStr == "1", stoi(memStr));
    }
};

// Member class: represents a library member

class Member {
private:
    int memberId;
    string name;

public:
    Member() : memberId(0), name("") {}
    Member(int id, const string& n) : memberId(id), name(n) {}

    int getId() const { return memberId; }
    string getName() const { return name; }

    void display() const {
        cout << left << setw(10) << memberId << setw(25) << name << "\n";
    }

    // Serialize: id|name
    string toFileString() const {
        stringstream ss;
        ss << memberId << "|" << name;
        return ss.str();
    }

    static Member fromFileString(const string& line) {
        stringstream ss(line);
        string idStr, n;
        getline(ss, idStr, '|');
        getline(ss, n, '|');
        return Member(stoi(idStr), n);
    }
};

// Library class: manages books, members, and file I/O

class Library {
private:
    vector<Book> books;
    vector<Member> members;

    void loadBooks() {
        books.clear();
        ifstream inFile(BOOKS_FILE);
        if (!inFile.is_open()) return;
        string line;
        while (getline(inFile, line)) {
            if (!line.empty()) books.push_back(Book::fromFileString(line));
        }
        inFile.close();
    }

    void loadMembers() {
        members.clear();
        ifstream inFile(MEMBERS_FILE);
        if (!inFile.is_open()) return;
        string line;
        while (getline(inFile, line)) {
            if (!line.empty()) members.push_back(Member::fromFileString(line));
        }
        inFile.close();
    }

    void saveBooks() {
        ofstream outFile(BOOKS_FILE, ios::trunc);
        for (const auto& b : books) outFile << b.toFileString() << "\n";
        outFile.close();
    }

    void saveMembers() {
        ofstream outFile(MEMBERS_FILE, ios::trunc);
        for (const auto& m : members) outFile << m.toFileString() << "\n";
        outFile.close();
    }

    int generateBookId() {
        int maxId = 100;
        for (const auto& b : books) maxId = max(maxId, b.getId());
        return maxId + 1;
    }

    int generateMemberId() {
        int maxId = 0;
        for (const auto& m : members) maxId = max(maxId, m.getId());
        return maxId + 1;
    }

    int findBookIndex(int id) {
        for (size_t i = 0; i < books.size(); i++)
            if (books[i].getId() == id) return static_cast<int>(i);
        return -1;
    }

    int findMemberIndex(int id) {
        for (size_t i = 0; i < members.size(); i++)
            if (members[i].getId() == id) return static_cast<int>(i);
        return -1;
    }

    bool memberExists(int id) {
        return findMemberIndex(id) != -1;
    }

public:
    Library() {
        loadBooks();
        loadMembers();
    }

    // ---------------- Book management ----------------
    void addBook() {
        string title, author;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\n--- Add New Book ---\n";
        cout << "Enter book title: ";
        getline(cin, title);
        cout << "Enter author name: ";
        getline(cin, author);

        int newId = generateBookId();
        books.push_back(Book(newId, title, author, false, -1));
        saveBooks();

        cout << "Book added successfully! Book ID: " << newId << "\n";
    }

    void registerMember() {
        string name;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\n--- Register New Member ---\n";
        cout << "Enter member name: ";
        getline(cin, name);

        int newId = generateMemberId();
        members.push_back(Member(newId, name));
        saveMembers();

        cout << "Member registered successfully! Member ID: " << newId << "\n";
    }

    void issueBook() {
        int bookId, memberId;

        cout << "\n--- Issue Book ---\n";
        cout << "Enter book ID: ";
        cin >> bookId;

        int bIdx = findBookIndex(bookId);
        if (bIdx == -1) {
            cout << "Book not found.\n";
            return;
        }
        if (books[bIdx].isIssued()) {
            cout << "This book is already issued to member ID "
                 << books[bIdx].getIssuedTo() << ".\n";
            return;
        }

        cout << "Enter member ID: ";
        cin >> memberId;

        if (!memberExists(memberId)) {
            cout << "Member not found. Please register the member first.\n";
            return;
        }

        books[bIdx].issueTo(memberId);
        saveBooks();
        cout << "Book \"" << books[bIdx].getTitle() << "\" issued to member ID "
             << memberId << " successfully.\n";
    }

    void returnBook() {
        int bookId;

        cout << "\n--- Return Book ---\n";
        cout << "Enter book ID: ";
        cin >> bookId;

        int bIdx = findBookIndex(bookId);
        if (bIdx == -1) {
            cout << "Book not found.\n";
            return;
        }
        if (!books[bIdx].isIssued()) {
            cout << "This book is not currently issued.\n";
            return;
        }

        books[bIdx].returnBook();
        saveBooks();
        cout << "Book \"" << books[bIdx].getTitle() << "\" returned successfully.\n";
    }

    void searchBooks() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n--- Search Books ---\n";
        cout << "Search by (1) Title  (2) Author: ";
        int opt;
        cin >> opt;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter search text: ";
        string query;
        getline(cin, query);

        vector<Book> results;
        for (const auto& b : books) {
            if (opt == 1 && containsIgnoreCase(b.getTitle(), query)) {
                results.push_back(b);
            } else if (opt == 2 && containsIgnoreCase(b.getAuthor(), query)) {
                results.push_back(b);
            }
        }

        if (results.empty()) {
            cout << "No matching books found.\n";
            return;
        }

        cout << "\n" << left << setw(6) << "ID" << setw(25) << "Title"
             << setw(20) << "Author" << setw(10) << "Status" << "IssuedTo" << "\n";
        cout << string(70, '-') << "\n";
        for (const auto& b : results) b.display();
    }

    void displayAllBooks() {
        cout << "\n--- All Books ---\n";
        if (books.empty()) {
            cout << "No books in the library.\n";
            return;
        }
        cout << left << setw(6) << "ID" << setw(25) << "Title"
             << setw(20) << "Author" << setw(10) << "Status" << "IssuedTo" << "\n";
        cout << string(70, '-') << "\n";
        for (const auto& b : books) b.display();
    }

    void displayAllMembers() {
        cout << "\n--- All Members ---\n";
        if (members.empty()) {
            cout << "No members registered.\n";
            return;
        }
        cout << left << setw(10) << "ID" << setw(25) << "Name" << "\n";
        cout << string(35, '-') << "\n";
        for (const auto& m : members) m.display();
    }
};

// Menu-driven main function

void showMenu() {
    cout << "\n=====\n";
    cout << "      LIBRARY MANAGEMENT SYSTEM\n";
    cout << "=====\n";
    cout << "1. Add New Book\n";
    cout << "2. Register New Member\n";
    cout << "3. Issue Book\n";
    cout << "4. Return Book\n";
    cout << "5. Search Books (by Title/Author)\n";
    cout << "6. View All Books\n";
    cout << "7. View All Members\n";
    cout << "8. Exit\n";
    cout << "=====\n";
    cout << "Enter your choice: ";
}

int main() {
    Library library;
    int choice;

    cout << "Welcome to the Library Management System!\n";

    do {
        showMenu();
        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1: library.addBook(); break;
            case 2: library.registerMember(); break;
            case 3: library.issueBook(); break;
            case 4: library.returnBook(); break;
            case 5: library.searchBooks(); break;
            case 6: library.displayAllBooks(); break;
            case 7: library.displayAllMembers(); break;
            case 8:
                cout << "\nThank you for using the Library Management System. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select a valid option (1-8).\n";
        }

    } while (choice != 8);

    return 0;
}
