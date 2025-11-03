#ifndef DBONERECDIALOGPROBA_H
#define DBONERECDIALOGPROBA_H

#include <QDialog>

//#include "datamanager_interface.h"
#include "datamanager.h"

namespace Ui {
class DBOneRecDialogProba;
}

class DBOneRecDialogProba : public QDialog
{
    Q_OBJECT

public:
    explicit DBOneRecDialogProba(QWidget *parent = 0);
    ~DBOneRecDialogProba();

    void SetMainTitle (QString s);
    void SetData      (TDBTableRecordProba *pRec);
    void GetData      (TDBTableRecordProba *pRec);

public slots:
    void SetModeView  ();
    void SetModeEdit  ();

private slots:

    void SlotAdjustSize () {this->adjustSize ();}

    void on_spnDeep_editingFinished();

private:
    Ui::DBOneRecDialogProba *ui;
    void SetEditable (bool mode);

//  QList <TGruntData> Grunts;
//  QList <TGrunts::TGruntData> Grunts;
//  Soil Grunts;
    void FillGruntsComboBox ();
    void SelectGruntsInComboBoxByID (int TypeID);
};

#endif // DBONERECDIALOGPROBA_H
