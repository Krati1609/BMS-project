#ifndef VIEWBOOKSDIALOG_H
#define VIEWBOOKSDIALOG_H

#include <QDialog>
#include "library.h"

namespace Ui {
class viewbooksdialog;
}

class viewbooksdialog : public QDialog
{
    Q_OBJECT

public:
    explicit viewbooksdialog(const Library &library, QWidget *parent = nullptr);
    ~viewbooksdialog();

private:
    Ui::viewbooksdialog *ui;
    const Library &library;
};

#endif // VIEWBOOKSDIALOG_H
