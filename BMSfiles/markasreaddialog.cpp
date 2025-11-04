#include "markasreaddialog.h"
#include "ui_markasreaddialog.h"
#include <QMessageBox>
#include "library.h"

markasreaddialog::markasreaddialog(Library &lib, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::markasreaddialog)
    , library(lib)
{
    ui->setupUi(this);

    // populate the combo box with all book titles
    const auto &books = library.getBooks();
    for (const auto &b : books) {
        ui->comboBoxBooks->addItem(QString::fromStdString(b.getTitle()));
    }

    // set range for rating
    ui->spinBoxRating->setRange(1, 5);

    // connect the "Mark" button to the function
   // connect(ui->markButton, &QPushButton::clicked, this, &on_markButton_clicked);
}

markasreaddialog::~markasreaddialog()
{
    delete ui;
}

void markasreaddialog::on_markButton_clicked()
{
    QString title = ui->comboBoxBooks->currentText();
    int rating = ui->spinBoxRating->value();
    QString review = ui->textEditReview->toPlainText();

    if (title.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please select a book.");
        return;
    }
    QString result = library.markBookAsRead(title, rating, review);

    if (result == "marked") {
        QMessageBox::information(this, "Success", "Book marked as read!");
    } else if (result == "unmarked") {
        QMessageBox::information(this, "Updated", "Book has been unmarked as read!");
    } else {
        QMessageBox::warning(this, "Error", "Book not found!");
    }
}
