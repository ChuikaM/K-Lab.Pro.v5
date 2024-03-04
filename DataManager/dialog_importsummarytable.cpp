#include "dialog_importsummarytable.h"
#include "ui_dialog_importsummarytable.h"

Dialog_importSummaryTable::Dialog_importSummaryTable(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_importSummaryTable)
{
    ui->setupUi(this);

    ui->label_info->setText ("Скопируйте нужные данные в Вашей таблице, \nпосле чего перейдите в это окно и нажмите Ctrl-V");
    ui->label_info->setStyleSheet ("color: rgb(50, 250, 50); font: bold 14px;");
    ui->label_info->setAlignment (Qt::AlignHCenter | Qt::AlignVCenter);


    ui->tableWidget->resizeColumnsToContents ();
    ui->tableWidget->horizontalHeader()->setStretchLastSection (true);
    ui->tableWidget->setSelectionBehavior (QAbstractItemView::SelectRows);
    ui->tableWidget->verticalHeader()->setHidden (true);

    pFrameHint = new QFrame (this);
    pFrameHint->setGeometry (ui->tableWidget->geometry());

    pLabelHint = new QLabel (this);
    pLabelHint->setText ("Скопируйте нужные данные в Вашей таблице, \nпосле чего перейдите в это окно и нажмите Ctrl-V");
    pLabelHint->setStyleSheet ("color: rgb(255, 50, 50); font: bold 14px;");
    pLabelHint->setAlignment (Qt::AlignHCenter | Qt::AlignVCenter);

    QGridLayout *p_layout = new QGridLayout;
    p_layout->addWidget (pLabelHint);
    pFrameHint->setLayout (p_layout);

}

Dialog_importSummaryTable::~Dialog_importSummaryTable()
{
    delete ui;
}
