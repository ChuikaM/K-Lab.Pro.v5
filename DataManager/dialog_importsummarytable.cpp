#include "dialog_importsummarytable.h"
#include "ui_dialog_importsummarytable.h"

Dialog_importSummaryTable::Dialog_importSummaryTable(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_importSummaryTable)
{
    ui->setupUi(this);
}

Dialog_importSummaryTable::~Dialog_importSummaryTable()
{
    delete ui;
}
