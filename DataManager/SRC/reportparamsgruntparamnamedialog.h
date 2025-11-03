#ifndef REPORTPARAMSGRUNTPARAMNAMEDIALOG_H
#define REPORTPARAMSGRUNTPARAMNAMEDIALOG_H

#include <QDialog>

namespace Ui {
class ReportParamsGruntParamNameDialog;
}

class ReportParamsGruntParamNameDialog : public QDialog
{
    Q_OBJECT
    
public:
    explicit ReportParamsGruntParamNameDialog(QWidget *parent = 0);
    ~ReportParamsGruntParamNameDialog();

    void    SetParamName (QString ParamName);
    QString GetParamName ();

private slots:
    void SlotTextChanged ();
    void on_edtParamName_textChanged(const QString &arg1);
    
    void SlotAdjustSize () {this->adjustSize ();}

private:
    Ui::ReportParamsGruntParamNameDialog *ui;
};

#endif // REPORTPARAMSGRUNTPARAMNAMEDIALOG_H
