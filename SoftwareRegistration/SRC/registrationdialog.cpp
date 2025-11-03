#include "registrationdialog.h"
#include "ui_registrationdialog.h"

RegistrationDialog::RegistrationDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RegistrationDialog)
{
    ui->setupUi(this);
    this->setWindowTitle ("Активация программы");
}

RegistrationDialog::~RegistrationDialog()
{
    delete ui;
}

void RegistrationDialog :: SetCompCode (QString CompCode)
{
    ui->edtCompCode->setText (CompCode);
}

QString RegistrationDialog :: GetActivationCode ()
{
    return ui->edtActivationCode->text ();
}
