#include "dlg_experiment_scaleparams.h"
#include "ui_dlg_experiment_scaleparams.h"

#include <QTimer>

DialogExperiment_ScaleParams::DialogExperiment_ScaleParams(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogExperiment_ScaleParams)
{
    ui->setupUi(this);
    setWindowTitle ("Папаметры подготовки данных эксперимента");

    // первоначальная отрисовка доступности элементов ввода
    SlotEnableStateCheck ();

    // вызов отрисовки  доступности элементов ввода при изм. пользовательского выбора
    QObject::connect (ui->chkChangeMin_Y, SIGNAL(stateChanged(int)), this, SLOT(SlotEnableStateCheck ()));
    QObject::connect (ui->chkChangeMax_Y, SIGNAL(stateChanged(int)), this, SLOT(SlotEnableStateCheck ()));
    QObject::connect (ui->chkChangeMin_X, SIGNAL(stateChanged(int)), this, SLOT(SlotEnableStateCheck ()));
    QObject::connect (ui->chkChangeMax_X, SIGNAL(stateChanged(int)), this, SLOT(SlotEnableStateCheck ()));

    // дополнительный вызов отрисовки доступности элементов ежесекундно
    QTimer *p_check_timer = new QTimer (this);
    p_check_timer->start (1000);
    QObject::connect (p_check_timer, SIGNAL(timeout()), this, SLOT(SlotEnableStateCheck ()));
}

DialogExperiment_ScaleParams::~DialogExperiment_ScaleParams()
{
    delete ui;
}

void DialogExperiment_ScaleParams :: SetData (TDataSet  DataSet)
{
    ui->lblCurMin_Y->setText (QString::number(DataSet.YMin.ValueCur));
    ui->lblCurMax_Y->setText (QString::number(DataSet.YMax.ValueCur));
    ui->lblCurMin_X->setText (QString::number(DataSet.XMin.ValueCur));
    ui->lblCurMax_X->setText (QString::number(DataSet.XMax.ValueCur));

    ui->spnNewMin_Y->setValue (DataSet.YMin.ValueCur);
    ui->spnNewMax_Y->setValue (DataSet.YMax.ValueCur);
    ui->spnNewMin_X->setValue (DataSet.XMin.ValueCur);
    ui->spnNewMax_X->setValue (DataSet.XMax.ValueCur);

    ui->chkChangeMin_Y->setChecked (false);
    ui->chkChangeMax_Y->setChecked (false);
    ui->chkChangeMin_X->setChecked (false);
    ui->chkChangeMax_X->setChecked (false);
}
void DialogExperiment_ScaleParams :: GetData (TDataSet &DataSet)
{
    DataSet.YMin.ValueNew = ui->spnNewMin_Y->value ();
    DataSet.YMax.ValueNew = ui->spnNewMax_Y->value ();
    DataSet.XMin.ValueNew = ui->spnNewMin_X->value ();
    DataSet.XMax.ValueNew = ui->spnNewMax_X->value ();

    DataSet.YMin.SetNewFlag = ui->chkChangeMin_Y->isChecked ();
    DataSet.YMax.SetNewFlag = ui->chkChangeMax_Y->isChecked ();
    DataSet.XMin.SetNewFlag = ui->chkChangeMin_X->isChecked ();
    DataSet.XMax.SetNewFlag = ui->chkChangeMax_X->isChecked ();
}
// отрисовка доступности элементов ввода при изм. пользовательского выбора
void DialogExperiment_ScaleParams :: SlotEnableStateCheck ()
{
    ui->spnNewMin_Y->setEnabled (ui->chkChangeMin_Y->isChecked ());
    ui->spnNewMax_Y->setEnabled (ui->chkChangeMax_Y->isChecked ());
    ui->spnNewMin_X->setEnabled (ui->chkChangeMin_X->isChecked ());
    ui->spnNewMax_X->setEnabled (ui->chkChangeMax_X->isChecked ());
}
void DialogExperiment_ScaleParams :: SetAxisTitle (QString inTextX, QString inTextY)
{
    ui->grpX->setTitle (inTextX);
    ui->grpY->setTitle (inTextY);
}
void DialogExperiment_ScaleParams :: SetDecimals  (int inDecimalX, int inDecimalY)
{
    ui->spnNewMin_X->setDecimals (inDecimalX);
    ui->spnNewMax_X->setDecimals (inDecimalX);
    ui->spnNewMin_Y->setDecimals (inDecimalY);
    ui->spnNewMax_Y->setDecimals (inDecimalY);
}
void DialogExperiment_ScaleParams :: SetIncrementSteps  (double inStepX, double inStepY)
{
    ui->spnNewMin_X->setSingleStep (inStepX);
    ui->spnNewMax_X->setSingleStep (inStepX);
    ui->spnNewMin_Y->setSingleStep (inStepY);
    ui->spnNewMax_Y->setSingleStep (inStepY);
}
void DialogExperiment_ScaleParams :: SetMinValues (double inValX, double inValY)
{
    ui->spnNewMin_X->setMinimum (inValX);
    ui->spnNewMax_X->setMinimum (inValX);
    ui->spnNewMin_Y->setMinimum (inValY);
    ui->spnNewMax_Y->setMinimum (inValY);
}
void DialogExperiment_ScaleParams :: SetMaxValues (double inValX, double inValY)
{
    ui->spnNewMin_X->setMaximum (inValX);
    ui->spnNewMax_X->setMaximum (inValX);
    ui->spnNewMin_Y->setMaximum (inValY);
    ui->spnNewMax_Y->setMaximum (inValY);
}

