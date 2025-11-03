#include "dialogdataenter_done.h"
#include "ui_dialogdataenter_done.h"

DialogDataEnter_Done::DialogDataEnter_Done(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogDataEnter_Done)
{
    ui->setupUi(this);
}

DialogDataEnter_Done::~DialogDataEnter_Done()
{
    delete ui;
}
