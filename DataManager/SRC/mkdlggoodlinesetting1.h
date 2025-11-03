#ifndef MKDLGGOODLINESETTING1_H
#define MKDLGGOODLINESETTING1_H

#include <QDialog>

namespace Ui {
class MKDlgGoodLineSetting1;
}

class MKDlgGoodLineSetting1 : public QDialog
{
    Q_OBJECT

public:
    explicit MKDlgGoodLineSetting1(QWidget *parent = nullptr);
    ~MKDlgGoodLineSetting1();

private:
    Ui::MKDlgGoodLineSetting1 *ui;
signals:
//    signalCalcRound(double ,double,double*)
    int signalCalcRound(double c,double fi,double* pkR);
    void sigLineCalcUsingKR(double* KR1,double* pfi,double* c);
    void signalSave(double* KR1,int kRCoint);
private slots:
    void on_pushButtonCalcRound_clicked();
//    void on_toolButtonNext_clicked();
    void on_pushButton_NewCalc_clicked();

    void on_pushButton_Save_clicked();
};

#endif // MKDLGGOODLINESETTING1_H
