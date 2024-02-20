#include "mkdlggoodlinesetting1.h"
#include "ui_mkdlggoodlinesetting1.h"

MKDlgGoodLineSetting1::MKDlgGoodLineSetting1(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MKDlgGoodLineSetting1)
{
    ui->setupUi(this);
}

MKDlgGoodLineSetting1::~MKDlgGoodLineSetting1()
{
    delete ui;
}
