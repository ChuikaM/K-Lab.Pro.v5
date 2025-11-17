#include "dlguseragreement.h"
#include "ui_dlguseragreement.h"

DlgUserAgreement::DlgUserAgreement(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DlgUserAgreement)
{
    ui->setupUi(this);
}

DlgUserAgreement::~DlgUserAgreement()
{
    delete ui;
}

void DlgUserAgreement::on_btnAgree_clicked()
{
    accept ();
}


void DlgUserAgreement::on_btnCancel_clicked()
{
    reject();
}

