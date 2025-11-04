#include "library.h"
#include <QMessageBox>
#include <QInputDialog>
#include <fstream>
#include <sstream>
#include <iostream>
#include <QDebug>
using namespace std;

// ---------- BOOK CLASS IMPLEMENTATION ----------
Book::Book(string t, string a, string c, bool read) {
    title = t;
    author = a;
    category = c;
    isRead = read;
    rating = 0;
    review = "";
}

void Book::markAsRead() {
    isRead = true;
    bool ok;

    int inputRating = QInputDialog::getInt(
        nullptr,
        "Rate Book",
        QString("Enter rating for \"%1\" (1–5):").arg(QString::fromStdString(title)),
        5, 1, 5, 1, &ok
        );

    if (!ok) {
        isRead = false;
        return;
    }
    rating = inputRating;

    QString inputReview = QInputDialog::getMultiLineText(
        nullptr,
        "Write Review",
        QString("Write a short review for \"%1\":").arg(QString::fromStdString(title)),
        ""
        );

    review = inputReview.toStdString();
    QMessageBox::information(nullptr, "Book Updated", "Book marked as read successfully!");
}

void Book::markAsReadDirectly(int r, string rev) {
    isRead = true;
    rating = r;
    review = rev;
}

std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getCategory() const { return category; }
bool Book::getIsRead() const { return isRead; }
int Book::getRating() const { return rating; }
std::string Book::getReview() const { return review; }

void Book::setIsRead(bool val) { isRead = val; }
void Book::setRating(int r) { rating = r; }
void Book::setReview(string r) { review = r; }


// ---------- LIBRARY CLASS IMPLEMENTATION ----------

void Library::addBook(QString title, QString author, QString category) {
    Book newBook(title.toStdString(), author.toStdString(), category.toStdString(), false);
    books.push_back(newBook);
    saveToFile("books.txt");
}

/*void Library::addBook() {
    bool ok;
    QString title = QInputDialog::getText(nullptr, "Add Book", "Enter book title:", QLineEdit::Normal, "", &ok);
    if (!ok || title.isEmpty()) return;

    QString author = QInputDialog::getText(nullptr, "Add Book", "Enter author name:", QLineEdit::Normal, "", &ok);
    if (!ok || author.isEmpty()) return;

    QString category = QInputDialog::getText(nullptr, "Add Book", "Enter category (Fiction, Self-help, etc.):", QLineEdit::Normal, "", &ok);
    if (!ok || category.isEmpty()) return;

    addBook(title.toStdString(), author.toStdString(), category.toStdString());
    QMessageBox::information(nullptr, "Success", "Book added successfully!");
}*/

void Library::viewBooks() {
    if (books.empty()) {
        QMessageBox::information(nullptr, "Library", "No books in your library yet.");
        return;
    }

    QString list;
    for (int i = 0; i < books.size(); i++) {
        list += QString("Book #%1\n").arg(i + 1);
        list += QString::fromStdString(books[i].getTitle()) + "\n----------------------\n";
    }

    QMessageBox::information(nullptr, "Your Books", list);
}

void Library::markBookAsRead() {
    if (books.empty()) {
        QMessageBox::information(nullptr, "Library", "No books to mark.");
        return;
    }

    bool ok;
    QStringList titles;
    for (auto &b : books)
        titles << QString::fromStdString(b.getTitle());

    QString choice = QInputDialog::getItem(nullptr, "Mark as Read", "Select a book:", titles, 0, false, &ok);
    if (!ok || choice.isEmpty()) return;

    for (auto &b : books) {
        if (QString::fromStdString(b.getTitle()) == choice) {
            b.markAsRead();
            //QMessageBox::information(nullptr, "Success", "Book marked as read!");
            return;
        }
    }
}

void Library::showStats() {
    int total = books.size();
    int readCount = 0;

    for (auto &b : books)
        if (b.getIsRead()) readCount++;

    QString stats = QString("📚 Total books: %1\n✅ Books read: %2\n📖 Books not read: %3")
                        .arg(total)
                        .arg(readCount)
                        .arg(total - readCount);

    QMessageBox::information(nullptr, "Library Stats", stats);
}

void Library::saveToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file for saving!\n";
        return;
    }

    for (auto &book : books) {
        file << book.getTitle() << "|"
             << book.getAuthor() << "|"
             << book.getCategory() << "|"
             << (book.getIsRead() ? "1" : "0") << "|"
             << book.getRating() << "|"
             << book.getReview() << "\n";
    }
    file.close();
}

void Library::deleteBook() {
    if (books.empty()) {
        QMessageBox::information(nullptr, "Library", "No books to delete!");
        return;
    }

    bool ok;
    QStringList titles;
    for (auto &b : books)
        titles << QString::fromStdString(b.getTitle());

    QString choice = QInputDialog::getItem(nullptr, "Delete Book", "Select a book to delete:", titles, 0, false, &ok);
    if (!ok || choice.isEmpty()) return;

    for (auto it = books.begin(); it != books.end(); ++it) {
        if (QString::fromStdString(it->getTitle()) == choice) {
            books.erase(it);
            QMessageBox::information(nullptr, "Deleted", "Book deleted successfully!");
            saveToFile("books.txt");
            return;
        }
    }
}

void Library::searchBook() {
    if (books.empty()) {
        QMessageBox::information(nullptr, "Library", "No books available.");
        return;
    }

    bool ok;
    QString keyword = QInputDialog::getText(nullptr, "Search Book", "Enter book title or author:", QLineEdit::Normal, "", &ok);
    if (!ok || keyword.isEmpty()) return;

    QString results;
    for (auto &b : books) {
        QString t = QString::fromStdString(b.getTitle());
        QString a = QString::fromStdString(b.getAuthor());
        if (t.contains(keyword, Qt::CaseInsensitive) || a.contains(keyword, Qt::CaseInsensitive)) {
            results += QString("📖 %1 by %2\nCategory: %3\nStatus: %4\n\n")
                           .arg(t)
                           .arg(a)
                           .arg(QString::fromStdString(b.getCategory()))
                           .arg(b.getIsRead() ? "Read ✅" : "Not Read ❌");
        }
    }

    if (results.isEmpty())
        results = "No matching books found.";

    QMessageBox::information(nullptr, "Search Results", results);
}

void Library::loadFromFile() {
    ifstream file("books.txt");
    if (!file.is_open()) return;

    books.clear();
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string title, author, category, isReadStr, ratingStr, review;
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, category, '|');
        getline(ss, isReadStr, '|');
        getline(ss, ratingStr, '|');
        getline(ss, review, '|');

        Book newBook(title, author, category, isReadStr == "1");
        if (isReadStr == "1") {
            newBook.setRating(stoi(ratingStr));
            newBook.setReview(review);
        }
        books.push_back(newBook);
    }
    file.close();
}

QString Library::viewBooksString() const {
    if (books.empty())
        return "No books in your collection yet!";

    QString result;
    int index = 1;

    for (const auto &book : books) {
        result += QString("%1. Title: %2\nAuthor: %3\nCategory: %4\nStatus: %5\n")
        .arg(index++)
            .arg(QString::fromStdString(book.getTitle()))
            .arg(QString::fromStdString(book.getAuthor()))
            .arg(QString::fromStdString(book.getCategory()))
            .arg(book.getIsRead() ? "Read ✅" : "Unread ❌");

        if(book.getIsRead()){
            result +=QString("Rating: %1/5\nReview: %2\n\n")
                          .arg(book.getRating())
                          .arg(QString::fromStdString(book.getReview()));
        }
        result +="\n";
    }

    return result;
}

const std::vector<Book>& Library::getBooks() const {
    return books;
}

/*bool Library::markBookAsRead(const std::string &title){
    for(auto &b : books){
        if(b.getTitle()==title){
            b.setIsRead(true);
            return true;
        }
    }
    return false;
}*/

/*void Library::markBookAsRead(const QString &title, int rating, const QString &review) {
    for (auto &b : books) {
        if (QString::fromStdString(b.getTitle()) == title) {
            b.markAsReadDirectly(rating, review.toStdString());
            saveToFile("books.txt");
            return;
        }
    }
}*/

QString Library::markBookAsRead(const QString &title, int rating, const QString &review) {
    for (auto &book : books) {
        if (QString::fromStdString(book.getTitle()) == title) {
            if (book.getIsRead()) {
                // Already marked → unmark it
                book.setIsRead(false);
                book.setRating(0);
                book.setReview("");
                return "unmarked";
            } else {
                // Mark as read
                book.setIsRead(true);
                book.setRating(rating);
                book.setReview(review.toStdString());
                return "marked";
            }
        }
    }
    return "notfound";
}
