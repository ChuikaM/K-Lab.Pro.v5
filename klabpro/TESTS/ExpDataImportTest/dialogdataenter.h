#ifndef DIALOGDATAENTER_H
#define DIALOGDATAENTER_H

#include <QDialog>

#include "dm.h"

namespace Ui {
class DialogDataEnter;
}

class DialogDataEnter : public QDialog
{
    Q_OBJECT

public:
    explicit DialogDataEnter(QWidget *parent = 0);
    ~DialogDataEnter();

    void SetImportDataManager (ImportDataManager *pDM);

private slots:
    void SlotExperimentTypeSelected ();
    void SlotCheckReadyForSourceFileSelection ();
    void SlotSourceFileChanged ();
    void SlotIdentificatorChanged ();
    void SlotApply ();
    void SlotTabSelected ();
    void SlotForward  ();
    void SlotBackward ();

private:
    Ui::DialogDataEnter *ui;
    ImportDataManager *pDM;

    enum TState
    {
        stateINIT = 0,
        stateSELECT_STORE_TYPE = 1,
        stateSELECT_STORE_FILE = 2,
        stateSET_IDENTIFICATOR = 3,

        stateStub = 0
    };

    TState State;

    void EnableElements ();

};

#endif // DIALOGDATAENTER_H
