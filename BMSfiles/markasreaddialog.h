#ifndef MARKASREADDIALOG_H
#define MARKASREADDIALOG_H

#include <QDialog>
#include "ui_markasreaddialog.h"
#include "library.h"

namespace Ui {
class markasreaddialog;
}

class markasreaddialog : public QDialog
{
    Q_OBJECT

public:
    explicit markasreaddialog(Library &library, QWidget *parent = nullptr);
    ~markasreaddialog();

private slots:
    void on_markButton_clicked();

private:
    Ui::markasreaddialog *ui;
    Library &library;   // ✅ keep this lowercase ‘library’
};

#endif // MARKASREADDIALOG_H
