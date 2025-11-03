#include "dialogdataenter_abort.h"
#include "ui_dialogdataenter_abort.h"

DialogDataEnter_Abort::DialogDataEnter_Abort(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogDataEnter_Abort)
{
    ui->setupUi(this);
}

DialogDataEnter_Abort::~DialogDataEnter_Abort()
{
    delete ui;
}
