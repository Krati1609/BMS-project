#include "showstatsdialog.h"
#include "ui_showstatsdialog.h"

showstatsdialog::showstatsdialog(Library &library, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::showstatsdialog)
    , library(library)
{
    ui->setupUi(this);

    const auto &books = library.getBooks();
    int totalBooks = books.size();
    int readBooks = 0;
    QString recentBook = "No books read yet";

    // Find most recently read book (loop from end)
    for (auto it = books.rbegin(); it != books.rend(); ++it) {
        if (it->getIsRead()) {
            recentBook = QString::fromStdString(it->getTitle());
            break;
        }
    }

    for (const auto &book : books) {
        if (book.getIsRead())
            readBooks++;
    }

    int unreadBooks = totalBooks - readBooks;

    ui->labelTotalBooks->setText("Total Books: " + QString::number(totalBooks));
    ui->labelReadBooks->setText("Books Read: " + QString::number(readBooks));
    ui->labelUnreadBooks->setText("Books Unread: " + QString::number(unreadBooks));
    ui->labelRecentBook->setText("Most Recently Read Book: " + recentBook);
}

showstatsdialog::~showstatsdialog()
{
    delete ui;
}
