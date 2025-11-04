#ifndef ADDBOOKDIALOG_H
#define ADDBOOKDIALOG_H

#include <QDialog>
#include "library.h"
namespace Ui {
class addbookdialog;
}

class addbookdialog : public QDialog
{
    Q_OBJECT

public:
    explicit addbookdialog(QWidget *parent = nullptr);
    ~addbookdialog();

    QString getTitle() const;
    QString getAuthor() const;
    QString getCategory() const;

private slots:
    void on_saveButton_clicked();

private:
    Ui::addbookdialog *ui;
};

#endif // ADDBOOKDIALOG_H
