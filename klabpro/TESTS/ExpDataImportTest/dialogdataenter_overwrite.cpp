#include "dialogdataenter_overwrite.h"
#include "ui_dialogdataenter_overwrite.h"

DialogDataEnter_Overwrite::DialogDataEnter_Overwrite(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogDataEnter_Overwrite)
{
    ui->setupUi(this);
}

DialogDataEnter_Overwrite::~DialogDataEnter_Overwrite()
{
    delete ui;
}
