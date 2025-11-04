#ifndef SHOWSTATSDIALOG_H
#define SHOWSTATSDIALOG_H

#include <QDialog>
#include "library.h"

namespace Ui {
class showstatsdialog;
}

class showstatsdialog : public QDialog
{
    Q_OBJECT

public:
    explicit showstatsdialog(Library &library, QWidget *parent = nullptr);
    ~showstatsdialog();

private:
    Ui::showstatsdialog *ui;
    Library &library;
};

#endif // SHOWSTATSDIALOG_H
