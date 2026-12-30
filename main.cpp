#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <vector>
#include <sstream>

using namespace std;

class Library {
private:
    int id = 0;
    string name;
    string author;
    string student;
    double price = 0.0;
    int pages = 0;

public:
    void setDetails(int bookId, const string& bookName, const string& bookAuthor,
                    const string& issuedTo, double bookPrice, int totalPages) {
        id = bookId;
        name = bookName;
        author = bookAuthor;
        student = issuedTo;
        price = bookPrice;
        pages = totalPages;
    }

    int getId() const { return id; }

    void display() const {
        cout << "\n----------------------------------\n";
        cout << "Book ID      : " << id << "\n";
        cout << "Book Name    : " << name << "\n";
        cout << "Author       : " << author << "\n";
        cout << "Issued To    : " << student << "\n";
        cout << "Price        : Rs. " << price << "\n";
        cout << "Pages        : " << pages << "\n";
    }

    string toLine() const {
        return to_string(id) + "|" + name + "|" + author + "|" +
               student + "|" + to_string(price) + "|" + to_string(pages);
    }

    static bool fromLine(const string& line, Library& book) {
        stringstream ss(line);
        string idStr, name, author, student, priceStr, pagesStr;

        if (!getline(ss, idStr, '|')) return false;
        if (!getline(ss, name, '|')) return false;
        if (!getline(ss, author, '|')) return false;
        if (!getline(ss, student, '|')) return false;
        if (!getline(ss, priceStr, '|')) return false;
        if (!getline(ss, pagesStr)) return false;

        try {
            int id = stoi(idStr);
            double price = stod(priceStr);
            int pages = stoi(pagesStr);
            if (id <= 0 || price < 0 || pages <= 0) return false;
            book.setDetails(id, name, author, student, price, pages);
            return true;
        } catch (...) {
            return false;
        }
    }
};

int readInt(const string& prompt, int minVal, int maxVal = numeric_limits<int>::max()) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input! Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readPrice(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0.0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid price! Enter 0 or a positive value.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLineNonEmpty(const string& prompt) {
    string text;
    while (true) {
        cout << prompt;
        getline(cin, text);
        if (!text.empty()) return text;
        cout << "Field cannot be empty. Try again.\n";
    }
}

void saveBooks(const string& filename, const vector<Library>& books) {
    ofstream out(filename);
    if (!out) {
        cout << "Warning: Could not save to " << filename << "\n";
        return;
    }
    for (const auto& b : books) {
        out << b.toLine() << "\n";
    }
}

vector<Library> loadBooks(const string& filename) {
    vector<Library> books;
    ifstream in(filename);
    if (!in) return books;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Library book;
        if (Library::fromLine(line, book)) {
            books.push_back(book);
        }
    }
    return books;
}

int main() {
    const string fileName = "library_records.txt";
    vector<Library> books = loadBooks(fileName);

    while (true) {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book (Task 1 - OOP)\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Save & Exit (Task 2 - File Handling)\n";

        int choice = readInt("Enter your choice (1-4): ", 1, 4);

        if (choice == 1) {
            int id = readInt("Enter Book ID: ", 1);
            bool duplicate = false;
            for (const auto& b : books) {
                if (b.getId() == id) {
                    duplicate = true;
                    break;
                }
            }
            if (duplicate) {
                cout << "Book ID already exists! Try another ID.\n";
                continue;
            }

            string name = readLineNonEmpty("Enter Book Name: ");
            string author = readLineNonEmpty("Enter Author Name: ");
            string student = readLineNonEmpty("Enter Student Name (issued to): ");
            double price = readPrice("Enter Price: ");
            int pages = readInt("Enter Total Pages: ", 1);

            Library book;
            book.setDetails(id, name, author, student, price, pages);
            books.push_back(book);
            saveBooks(fileName, books);
            cout << "Book added and saved to " << fileName << "!\n";
        } else if (choice == 2) {
            if (books.empty()) {
                cout << "\nNo books available.\n";
            } else {
                for (const auto& b : books) {
                    b.display();
                }
            }
        } else if (choice == 3) {
            if (books.empty()) {
                cout << "\nLibrary is empty.\n";
                continue;
            }
            int searchId = readInt("Enter Book ID to search: ", 1);
            bool found = false;
            for (const auto& b : books) {
                if (b.getId() == searchId) {
                    b.display();
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Book with ID " << searchId << " not found.\n";
            }
        } else if (choice == 4) {
            saveBooks(fileName, books);
            cout << "Records saved. Exiting...\n";
            break;
        }
    }

    return 0;
}