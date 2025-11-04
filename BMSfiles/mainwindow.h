#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "markasreaddialog.h"
#include "showstatsdialog.h"
#include "library.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onViewBooksCollectionClicked();
    void onMarkAsReadClicked();
    void onShowStatsClicked();
    void on_addBookButton_clicked();
    void on_markButton_clicked();
    void onSearchBookClicked();
    void onDeleteBookClicked();
    void displayRandomQuote();

private:
    Ui::MainWindow *ui;
    Library library;
};
#endif // MAINWINDOW_H
