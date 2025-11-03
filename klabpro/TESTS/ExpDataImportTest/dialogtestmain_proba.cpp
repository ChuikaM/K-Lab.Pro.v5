#include "dialogtestmain_proba.h"
#include "ui_dialogtestmain_proba.h"

DialogTestMain_Proba::DialogTestMain_Proba(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogTestMain_Proba)
{
    ui->setupUi(this);
}

DialogTestMain_Proba::~DialogTestMain_Proba()
{
    delete ui;
}
