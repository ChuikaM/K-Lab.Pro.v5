#ifndef DLG_EXPERIMENT_SCALEPARAMS_H
#define DLG_EXPERIMENT_SCALEPARAMS_H

#include <QDialog>

namespace Ui {
class DialogExperiment_ScaleParams;
}

class DialogExperiment_ScaleParams : public QDialog
{
    Q_OBJECT

public:
    explicit DialogExperiment_ScaleParams (QWidget *parent = 0);
    ~DialogExperiment_ScaleParams ();

    class TOneParamData
    {
      public:
        double ValueCur;
        double ValueNew;
        bool   SetNewFlag;

        TOneParamData () {SetNewFlag = false;}
    };

    typedef struct TDataSet
    {
        TOneParamData YMin  ;
        TOneParamData YMax  ;
        TOneParamData XMin;
        TOneParamData XMax;
    }
    TDataSet;

    void SetData (TDataSet  DataSet);
    void GetData (TDataSet &DataSet);

    void SetAxisTitle (QString inTextX, QString inTextY);
    void SetDecimals  (int inDecimalX, int inDecimalY);
    void SetIncrementSteps  (double inStepX, double inStepY);
    void SetMinValues (double inValX, double inValY);
    void SetMaxValues (double inValX, double inValY);

private:
    Ui::DialogExperiment_ScaleParams *ui;

private slots:
    void SlotEnableStateCheck ();    // отрисовка доступности элементов ввода при изм. пользовательского выбора
};

#endif // DLG_EXPERIMENT_SCALEPARAMS_H


