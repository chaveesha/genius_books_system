#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <limits> 
using namespace std;

// Structure to represent a Book with all relevant details
struct Book {
    string id;
    string title;
    string author;
    double price;
    int quantity;
};

// Structure to represent a Sale record
struct Sale {
    string bookID;
    int qtySold;
    double totalAmount;
};

// File names for storing books, sales, and history data
const string BOOK_FILE = "books.txt";
const string SALES_FILE = "sales.txt";
const string HISTORY_FILE = "book_history.txt";
// Credentials for login
const string USERNAME = "admin";
const string PASSWORD = "1234";
// Global variable to track login status
bool loggedIn = false;

// Function declarations
void login();
void mainMenu();
void bookMenu();
void viewBooks();
void addBook();
void updateBook();
void deleteBook();
void manageSales();
void viewSalesHistory();
void viewBookHistory();
void viewCompanyDetails();
void logoutOrExit();
void viewHistoryOrInfo();
bool bookExists(string id);
Book getBookByID(string id);
void saveBooksToFile(vector<Book> &books);
vector<Book> loadBooks();
void logBookHistory(const string& action, const Book& book);
void waitForEnter();

int main() {
    // Program runs indefinitely until user exits
    while (true) {
        login();       
        if (loggedIn) {
            mainMenu();     // Show main menu after successful login
        }
    }
    return 0;
}

// Handles user login with fixed credentials
void login() {
    string uname, pass;
    cout << "===== GENIUS BOOKS LOGIN =====\n";
    cout << "Username: ";
    cin >> uname;
    cout << "Password: ";
    cin >> pass;

    if (uname == USERNAME && pass == PASSWORD) {
        cout << "Login successful!\n\n";
        loggedIn = true;
    } else {
        cout << "Invalid credentials. Exiting.\n";
        exit(0);        // Exit program if login fails
    }
}

// Displays the main menu and handles user's choice
void mainMenu() {
    int choice;
    do {
        cout << "\n===== GENIUS BOOKS MAIN MENU =====\n";
        cout << "1. Book Management\n";
        cout << "2. Sales Management\n";
        cout << "3. View History / Company Info\n";
        cout << "4. Logout or Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Clear input buffer

        switch (choice) {
            case 1: bookMenu(); break;
            case 2: manageSales(); break;
            case 3: viewHistoryOrInfo(); break;
            case 4: logoutOrExit(); return;
            default: cout << "Invalid choice!\n"; break;
        }
    } while (true);
}

// Displays Book Management submenu and handles options
void bookMenu() {
    int choice;
    do {
    cout << "\n--- Book Management ---\n";
    cout << "1. View Books\n2. Add Book\n3. Update Book\n4. Delete Book\n5. Return to main menue\n";
    cout << "Enter choice: ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Clear input buffer

    switch (choice) {
        case 1: viewBooks(); break;
        case 2: addBook(); break;
        case 3: updateBook(); break;
        case 4: deleteBook(); break;
        case 5: cout << "Returning to main menue\n"; return;
        default: cout << "Invalid!\n"; break;
        }
    }while(true);
}

// Lists all books currently in the system
void viewBooks() {
    vector<Book> books = loadBooks();
    cout << "\n--- Book List ---\n";
    for (const auto& book : books) {
        cout << book.id << " | " << book.title << " by " << book.author
             << " | Price: Rs. " << fixed << setprecision(2) << book.price
             << " | Stock: " << book.quantity << endl;
    }
    waitForEnter();
}

// Adds a new book to the system
void addBook() {
    Book newBook;
    cout << "\nEnter Book ID: "; 
    getline(cin, newBook.id);

    if (bookExists(newBook.id)) {
        cout << "Book already exists!\n";
        waitForEnter();
        return;
    }
    cout << "Enter Title: "; 
    getline(cin, newBook.title);
    cout << "Enter Author: "; 
    getline(cin, newBook.author);
do {
    cout << "Enter Price: "; 
    cin >> newBook.price;
    if (newBook.price <= 0) cout << "Invalid! Price must be positive.\n";
} while (newBook.price <= 0);

do{
    cout << "Enter Quantity: "; 
    cin >> newBook.quantity;
    if (newBook.quantity <= 0) cout << "Invalid! Quantity must be positive.\n";
} while (newBook.quantity <= 0);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Load existing books, add new book, then save all back
    vector<Book> books = loadBooks();
    books.push_back(newBook);
    saveBooksToFile(books);

    // Log this addition to book history file
    logBookHistory("Added", newBook);
    cout << "Book added successfully!\n";
    waitForEnter();
}

// Updates an existing book's details
void updateBook() {
    string id;
    cout << "\nEnter Book ID to update: "; 
    getline(cin, id);

    if (!bookExists(id)) {
        cout << "Book not found!\n";
        waitForEnter();
        return;
    }
    vector<Book> books = loadBooks();
    for (auto& book : books) {
        if (book.id == id) {
            // Take new values for the book
            cout << "Enter new Title: "; 
            getline(cin, book.title);
            cout << "Enter new Author: "; 
            getline(cin, book.author);
        do {
            cout << "Enter new Price: ";
            cin >> book.price;
            if (book.price <= 0) cout << "Invalid! Price must be positive.\n";
        } while (book.price <= 0);

        do {
            cout << "Enter new Quantity: ";
            cin >> book.quantity;
            if (book.quantity <= 0) cout << "Invalid! Quantity must be positive.\n";
        } while (book.quantity <= 0);

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

              // Log the update in history
            logBookHistory("Updated", book);
            break;
        }
    }
    // Save updated book list
    saveBooksToFile(books);
    cout << "Book updated.\n";
    waitForEnter();
}

// Deletes a book from the system
void deleteBook() {
    string id;
    cout << "\nEnter Book ID to delete: ";
    getline(cin, id);

    if (!bookExists(id)) {
        cout << "Book not found!\n";
        waitForEnter();
        return;
    }

    vector<Book> books = loadBooks();
    vector<Book> updatedBooks;

    // Filter out the book to delete
    for (const auto& book : books) {
        if (book.id != id) {
            updatedBooks.push_back(book);
        } else {
            // Log the deletion in history file
            logBookHistory("Deleted", book);
        }
    }
    // Save updated book list without deleted book
    saveBooksToFile(updatedBooks);
    cout << "Book deleted successfully.\n";
    waitForEnter();
}

// Manages sales: sell books and update stock
void manageSales() {
    string id;
    int qty;
    cout << "\nEnter Book ID to sell: "; 
    getline(cin, id);

    if (!bookExists(id)) {
        cout << "Book not found!\n";
        waitForEnter();
        return;
    }
do {
    cout << "Enter Quantity to sell: ";
    cin >> qty;
    if (qty <= 0) cout << "Invalid! Quantity must be positive.\n";
} while (qty <= 0);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Book> books = loadBooks();
    for (auto& book : books) {
        if (book.id == id) {
            if (book.quantity < qty) {
                cout << "Not enough stock!\n";
                waitForEnter();
                return;
            }
            book.quantity -= qty;
            double total = book.price * qty;

            // Log sale to sales file with pipe delimiter
            ofstream fout(SALES_FILE, ios::app);
            fout << id << "|" << qty << "|" << total << endl;
            fout.close();

            // Save updated stock to file
            saveBooksToFile(books);
            cout << "Sale recorded. Total: Rs. " << fixed << setprecision(2) << total << endl;
            break;
        }
    }
    waitForEnter();
}

// Displays sales history from sales file
void viewSalesHistory() {
    ifstream fin(SALES_FILE);
    if (!fin) {
        cout << "No sales history available.\n";
        waitForEnter();
        return;
    }

    string line;
    cout << "\n--- Sales History ---\n";
    while (getline(fin, line)) {
        if (line.empty()) continue;
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        if (pos1 == string::npos || pos2 == string::npos) continue;
        string id = line.substr(0, pos1);
        string qty = line.substr(pos1 + 1, pos2 - pos1 -1);
        string total = line.substr(pos2 +1);

        cout << "Book ID: " << id << " | Qty: " << qty << " | Total: Rs. " << total << endl;
    }
    fin.close();
    waitForEnter();
}

// Displays book add/update/delete history from history file
void viewBookHistory() {
    ifstream fin(HISTORY_FILE);
    if (!fin) {
        cout << "No history available.\n";
        waitForEnter();
        return;
    }

    string line;
    cout << "\n--- Book History ---\n";
    while (getline(fin, line)) {
        if (line.empty()) continue;
        vector<string> fields;
        size_t pos = 0, prev_pos = 0;
        while ((pos = line.find('|', prev_pos)) != string::npos) {
            fields.push_back(line.substr(prev_pos, pos - prev_pos));
            prev_pos = pos + 1;
        }
        fields.push_back(line.substr(prev_pos));

        if (fields.size() == 5) {
            cout << fields[0] << " - " << fields[1]
                 << " by " << fields[2]
                 << " | Rs. " << fields[3]
                 << " | Qty: " << fields[4] << endl;
        }
    }
    fin.close();
    waitForEnter();
}

// Displays company details
void viewCompanyDetails() {
    cout << "\nGENIUS BOOKS (PVT) LTD\n";
    cout << "Address: Colombo 07, Sri Lanka\n";
    cout << "Email: contact@geniusbooks.lk\n";
    cout << "Phone: +94 77 123 4567\n";
    waitForEnter();
}

// Handles logout or exit choice from user
void logoutOrExit() {
    int choice;
    cout << "\n1. Logout\n2. Exit\nEnter choice: ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (choice == 1) {
        loggedIn = false;
        cout << "Logged out successfully.\n";
    } else {
        cout << "Exiting program.\n";
        exit(0);
    }
}

// Displays menu to view sales history, book history, or company info
void viewHistoryOrInfo() {
    int choice; 
    do {
    cout << "\n--- History and Info ---\n";
    cout << "1. View Sales History\n2. View Book History\n3. View Company Info\n4. Returning to main menue\n";
    cout << "Enter choice: ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    switch (choice) {
        case 1: viewSalesHistory(); break;
        case 2: viewBookHistory(); break;
        case 3: viewCompanyDetails(); break;
        case 4: cout << "Returing to main menue\n";return;
        default: cout << "Invalid!\n"; break;
    }
} while (true);
}

// Checks if a book with given ID exists in the system
bool bookExists(string id) {
    vector<Book> books = loadBooks();
    for (const auto& b : books) {
        if (b.id == id) return true;
    }
    return false;
}

// Retrieves a book struct by its ID
Book getBookByID(string id) {
    vector<Book> books = loadBooks();
    for (const auto& b : books) {
        if (b.id == id) return b;
    }
    return Book();
}

// Loads all books from file into a vector<Book>
// Expects pipe-delimited fields
vector<Book> loadBooks() {
    vector<Book> books;
    ifstream fin(BOOK_FILE);
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        Book b;
        size_t pos = 0, prev_pos = 0;
        vector<string> fields;
        while ((pos = line.find('|', prev_pos)) != string::npos) {
            fields.push_back(line.substr(prev_pos, pos - prev_pos));
            prev_pos = pos + 1;
        }
        fields.push_back(line.substr(prev_pos));
        if (fields.size() == 5) {
            b.id = fields[0];
            b.title = fields[1];
            b.author = fields[2];
            b.price = stod(fields[3]);
            b.quantity = stoi(fields[4]);
            books.push_back(b);
        }
    }
    fin.close();
    return books;
}

// Saves the vector<Book> to file in pipe-delimited format
void saveBooksToFile(vector<Book> &books) {
    ofstream fout(BOOK_FILE);
    for (const auto& b : books) {
        fout << b.id << "|" << b.title << "|" << b.author << "|" << b.price << "|" << b.quantity << endl;
    }
    fout.close();
}

// Logs add/update/delete actions to book history file
void logBookHistory(const string& action, const Book& book) {
    ofstream fout(HISTORY_FILE, ios::app);
    if (fout.is_open()) {
        fout << action << "|" << book.title << "|" << book.author << "|" <<book.price << "|" << book.quantity << endl;
        fout.close();
    } else{
        cout << "Error: Could not open history file.\n";
    }
}

// Helper function to pause program until user presses Enter
void waitForEnter() {
    cout << "\nPress Enter to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

