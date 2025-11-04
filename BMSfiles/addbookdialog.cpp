#include "addbookdialog.h"
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include "ui_addbookdialog.h"
#include "library.h"

addbookdialog::addbookdialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addbookdialog)
{
    ui->setupUi(this);
    // When Save is clicked, accept() the dialog
    connect(ui->saveButton, &QDialogButtonBox::accepted, this, &QDialog::accept);

    // When Cancel is clicked, reject() the dialog
    connect(ui->saveButton, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

addbookdialog::~addbookdialog()
{
    delete ui;
}

QString addbookdialog::getTitle() const
{
    return ui->titleinput->text();
}

QString addbookdialog::getAuthor() const
{
    return ui->authorinput->text();
}

QString addbookdialog::getCategory() const
{
    return ui->categoryinput->text();
}
void addbookdialog::on_saveButton_clicked()
{
    accept();
}
