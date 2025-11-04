#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Class to represent a single book
class Book {
private:
    string title;
    string author;
    string category;
    bool isRead;
    int rating;          // from 1 to 5
    string review;

public:
    // Constructor
    Book(string t, string a, string c) {
        title = t;
        author = a;
        category = c;
        isRead = false;
        rating = 0;
        review = "";
    }

    // Member functions
    void markAsRead() {
        isRead = true;
        cout << "Enter rating (1-5): ";
        cin >> rating;
        cin.ignore(); // ignore leftover newline
        cout << "Write a short review: ";
        getline(cin, review);
        cout << "Book marked as read!\n";
    }

    string getTitle() {
        return title;
    }

    bool getIsRead() {
        return isRead;
    }

    void displayBook() {
        cout << "----------------------------------\n";
        cout << "Title     : " << title << endl;
        cout << "Author    : " << author << endl;
        cout << "Category  : " << category << endl;
        cout << "Status    : " << (isRead ? "Read :)" : "Not Read :(") << endl;
        if (isRead) {
            cout << "Rating    : " << rating << "/5\n";
            cout << "Review    : " << review << endl;
        }
        cout << "----------------------------------\n";
    }
};

// Class to manage the collection of books
class Library {
private:
    vector<Book> books;

public:
    // Add a new book
    void addBook() {
        string title, author, category;
        cout << "\nEnter book title: ";
        getline(cin >> ws, title);
        cout << "Enter author name: ";
        getline(cin >> ws, author);
        cout << "Enter category (Fiction, Self-help, Sci-fi, etc.): ";
        getline(cin >> ws, category);

        Book newBook(title, author, category);
        books.push_back(newBook);
        cout << "Book added successfully!\n";
    }

    // View all books
    void viewBooks() {
        if (books.empty()) {
            cout << "\nNo books in your library yet.\n";
            return;
        }

        cout << "\n====== Your Books ======\n";
        for (int i = 0; i < books.size(); i++) {
            cout << "Book #" << i + 1 << endl;
            books[i].displayBook();
        }
    }

    // Mark a book as read
    void markBookAsRead() {
        if (books.empty()) {
            cout << "\nNo books to mark.\n";
            return;
        }

        int index;
        cout << "\nEnter the book number to mark as read: ";
        cin >> index;
        cin.ignore(); // ignore newline

        if (index < 1 || index > books.size()) {
            cout << "Invalid book number!\n";
            return;
        }

        books[index - 1].markAsRead();
    }

    // Show basic stats
    void showStats() {
        int total = books.size();
        int readCount = 0;

        for (int i = 0; i < books.size(); i++) {
            if (books[i].getIsRead())
                readCount++;
        }

        cout << "\n====== STATS ======\n";
        cout << "Total books: " << total << endl;
        cout << "Books read: " << readCount << endl;
        cout << "Books not read: " << total - readCount << endl;
    }
};

// Function to show menu
void showMenu() {
    cout << "\n======= BOOK MANAGEMENT MENU =======\n";
    cout << "1. Add a Book\n";
    cout << "2. View All Books\n";
    cout << "3. Mark Book as Read (add rating & review)\n";
    cout << "4. Show Stats\n";
    cout << "5. Exit\n";
    cout << "Choose an option: ";
}

/*int main() {
    Library myLibrary;
    int choice = 0;;

    do {
        showMenu();
        cin >> choice;
        cin.ignore(); // ignore leftover newline

        switch (choice) {
        case 1:
            myLibrary.addBook();
            break;
        case 2:
            myLibrary.viewBooks();
            break;
        case 3:
            myLibrary.markBookAsRead();
            break;
        case 4:
            myLibrary.showStats();
            break;
        case 5:
            cout << "\nExiting program. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice, try again.\n";
        }

    } while (choice != 5);

    return 0;
}*/

