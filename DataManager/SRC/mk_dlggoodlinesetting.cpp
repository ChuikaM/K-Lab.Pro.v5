#include "mk_dlggoodlinesetting.h"
#include "ui_mk_dlggoodlinesetting.h"

Mk_DlgGoodLineSetting::Mk_DlgGoodLineSetting(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Mk_DlgGoodLineSetting)
{
    ui->setupUi(this);

}

Mk_DlgGoodLineSetting::~Mk_DlgGoodLineSetting()
{
    delete ui;
}
