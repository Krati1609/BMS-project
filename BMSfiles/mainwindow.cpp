#include <QPushButton>
#include <QLabel>
#include <QRandomGenerator>
#include <QStringList>
#include <QLineEdit>
#include <QMessageBox>
#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "addbookdialog.h"
#include "viewbooksdialog.h"
#include "markasreaddialog.h"
#include "library.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    displayRandomQuote();
    library.loadFromFile(); // in constructor

    //connect(ui->addBookButton, &QPushButton::clicked, this, &MainWindow::on_addBookButton_clicked);
    connect(ui->viewBooksButton, &QPushButton::clicked, this, &MainWindow::onViewBooksCollectionClicked);
    connect(ui->markReadButton, &QPushButton::clicked, this, &MainWindow::onMarkAsReadClicked);
    connect(ui->showStatsButton, &QPushButton::clicked, this, &MainWindow::onShowStatsClicked);
    connect(ui->exitButton, &QPushButton::clicked, this, &MainWindow::close);
    connect(ui->deleteBookButton, &QPushButton::clicked, this, &MainWindow::onDeleteBookClicked);
    connect(ui->searchBookButton, &QPushButton::clicked, this, &MainWindow::onSearchBookClicked);
}

MainWindow::~MainWindow()
{
    library.saveToFile("books.txt");   // in destructor
    delete ui;
}

/*void MainWindow::onViewBooksCollectionClicked() {
    library.viewBooks();
}*/
void MainWindow::onMarkAsReadClicked() {
    markasreaddialog dialog(library, this);
    dialog.exec();
}

void MainWindow::onShowStatsClicked() {
    showstatsdialog statsDialog(library, this);
    statsDialog.exec();
}

void MainWindow::onDeleteBookClicked() {
    library.deleteBook();
}

void MainWindow::onSearchBookClicked() {
    library.searchBook();
}

void MainWindow::onViewBooksCollectionClicked() {
    viewbooksdialog dialog(library, this);
    dialog.exec();
}

void MainWindow::on_addBookButton_clicked()
{
    addbookdialog dialog(this);

    if (dialog.exec() == QDialog::Accepted) {
        QString title = dialog.getTitle();
        QString author = dialog.getAuthor();
        QString category = dialog.getCategory();

        library.addBook(title, author, category);
    }
}


void MainWindow::on_markButton_clicked(){
    markasreaddialog dialog(library, this);
    dialog.exec();
}

void MainWindow::displayRandomQuote()
{
    QStringList quotes = {
        "The scent of old pages feels like home.",
        "In another life, I’m reading the same book again.",
        "Some words linger longer than people do.",
        "Under the yellow lamplight, the world softens.",
        "Ink remembers what hearts forget.",
        "Moonlight and margins — my favorite kind of quiet.",
        "Between coffee and chapters, I found myself.",
        "Every book is a time machine bound in paper.",
        "Dust and dreams rest on my bookshelf.",
        "Some stories hum even after the last page closes."
    };

    int index = QRandomGenerator::global()->bounded(quotes.size());
    QString selectedQuote = quotes.at(index);

    ui->labelQuote->setText(selectedQuote);
}
