#include <QMessageBox>
#include <QDebug>
#include "mkdlggoodlinesetting1.h"
#include "ui_mkdlggoodlinesetting1.h"

MKDlgGoodLineSetting1::MKDlgGoodLineSetting1(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MKDlgGoodLineSetting1)
{
    ui->setupUi(this);
    setWindowTitle("Идеальная прямая!!");
    ui->doubleSpinBoxR1->setMaximum(10000);
    ui->doubleSpinBoxR2->setMaximum(10000);
    ui->doubleSpinBoxR3->setMaximum(10000);
    ui->doubleSpinBoxR1->setDecimals(7);
    ui->doubleSpinBoxR2->setDecimals(7);
    ui->doubleSpinBoxR3->setDecimals(7);
    ui->tabWidget->setCurrentIndex(0);
}

MKDlgGoodLineSetting1::~MKDlgGoodLineSetting1()
{
    delete ui;
}

void MKDlgGoodLineSetting1::on_pushButtonCalcRound_clicked()
{
    double kR[3];
    int rc = emit  signalCalcRound(ui->doubleSpinBox_C->value(),ui->doubleSpin_fi->value(),kR);
    if (rc==1) QMessageBox::information(this,"Cообщение","Число кругов не равно 3");
    else {

        ui->doubleSpinBoxR1->setValue(kR[0]);
        ui->doubleSpinBoxR2->setValue(kR[1]);
        ui->doubleSpinBoxR3->setValue(kR[2]);

        ui->tab_2->setEnabled(true);
        ui->tab->setEnabled(false);
    }
}

//void MKDlgGoodLineSetting1::on_toolButtonNext_clicked()
//{
////   ui->tab_2->setEnabled(true);
////   ui->tab_2->setMaximumWidth(16777215);
//}

void MKDlgGoodLineSetting1::on_pushButton_NewCalc_clicked()
{
//  double fi1=1.2;
// QString str;
// str.setNum(fi1);
// ui->label_NewCalcLine->setText(str);

 double fi,c;
 double kR[3];

 kR[0]=ui->doubleSpinBoxR1->value();
 kR[1]=ui->doubleSpinBoxR2->value();
 kR[2]=ui->doubleSpinBoxR3->value();

 emit sigLineCalcUsingKR(kR,&fi,&c);

 ui->label_NewCalcLine->setText ("φ=" + QString::number(fi)+" °,  c=" + QString::number(c)+" (кПа)");

}

void MKDlgGoodLineSetting1::on_pushButton_Save_clicked()
{
    double kR[3];

    kR[0]=ui->doubleSpinBoxR1->value();
    kR[1]=ui->doubleSpinBoxR2->value();
    kR[2]=ui->doubleSpinBoxR3->value();

    emit signalSave( kR,3);
    close();
}
