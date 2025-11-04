#include "viewbooksdialog.h"
#include "ui_viewbooksdialog.h"
#include <QDebug>

viewbooksdialog::viewbooksdialog(const Library &library, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::viewbooksdialog)
    , library(library)

{
    ui->setupUi(this);
    qDebug() << "Books count:" << library.getBooks().size();
    ui->textEditBooks->setPlainText(library.viewBooksString());
}

viewbooksdialog::~viewbooksdialog()
{
    delete ui;
}
