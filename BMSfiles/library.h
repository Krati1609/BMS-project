#ifndef LIBRARY_H
#define LIBRARY_H

#include <iostream>
#include <vector>
#include <string>
#include <QInputDialog>
#include <QMessageBox>
using namespace std;

class Book {
private:
    string title, author, category, review;
    bool isRead;
    int rating=0;

public:
    Book(string t, string a, string c, bool read = false);

    void markAsRead();
    void markAsReadDirectly(int r, string rev);
    string getTitle() const;
    string getAuthor()const;
    string getCategory()const;
    bool getIsRead() const;
    int getRating() const;
    string getReview() const;

    void setIsRead(bool val);
    void setRating(int r);
    void setReview(string r);

};

class Library {
private:
    vector<Book> books;

public:
    //void addBook();
    QString markBookAsRead(const QString &title, int rating, const QString &review);
    const std::vector<Book>& getBooks() const;
    //bool markBookAsRead(const std::string &title);

    QString viewBooksString() const;
    void addBook(QString title, QString author, QString category);
    void viewBooks();
    void markBookAsRead();
    void showStats();
    void deleteBook();
    void searchBook();
    void saveToFile(const string& filename);
    void loadFromFile();
};

#endif // LIBRARY_H
