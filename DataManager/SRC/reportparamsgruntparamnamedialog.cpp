#include "reportparamsgruntparamnamedialog.h"
#include "ui_reportparamsgruntparamnamedialog.h"

ReportParamsGruntParamNameDialog::ReportParamsGruntParamNameDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ReportParamsGruntParamNameDialog)
{
    ui->setupUi(this);
//  QObject :: connect (ui->edtParamName, SIGNAL(textChanged()), this, SLOT(SlotTextChanged()));

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

ReportParamsGruntParamNameDialog::~ReportParamsGruntParamNameDialog()
{
    delete ui;
}

void    ReportParamsGruntParamNameDialog :: SetParamName (QString ParamName)
{
    ui->lblParamName->setText (ParamName);
    ui->edtParamName->setText (ParamName);
}

QString ReportParamsGruntParamNameDialog :: GetParamName ()
{
    return ui->lblParamName->text ();
}

void ReportParamsGruntParamNameDialog :: SlotTextChanged ()
{
    ui->lblParamName->setText (ui->edtParamName->text ());
}

void ReportParamsGruntParamNameDialog::on_edtParamName_textChanged(const QString &arg1)
{
    Q_UNUSED (arg1)
    ui->lblParamName->setText (ui->edtParamName->text ());
}
