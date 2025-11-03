#ifndef DIALOG_IMPORT_TRIAXIALCOMPRESSION_CSV_H
#define DIALOG_IMPORT_TRIAXIALCOMPRESSION_CSV_H

#include <QDialog>

#include "triaxialcompression.h"
#include "import_triaxialcompression_csv_types.h"
#include "import_triaxialcompression_csv_readsaveparams.h"

#define XML_FILENAME_BY_DEFAULT "import_triaxialcompression_csv.xml"

namespace Ui {
class Dialog_Import_TriaxialCompression_CSV;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
class Dialog_Import_TriaxialCompression_CSV : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_Import_TriaxialCompression_CSV (QWidget *parent = 0);
            ~Dialog_Import_TriaxialCompression_CSV ();

private slots:
    void OkEnableDisable ();
    void EditButtonsEnableDisable ();
    void SlotCheckValues ();
    void ShowImportParams ();
    void GetImportParams  ();
    void SelectVygruzkaFileName    ();
    void SelectImportParamFileName ();
    void NewImportParamFileName ();
    void ChangeImportParamFileName ();
    void SaveImportParamFileName ();
    void SaveAsImportParamFileName ();
    void CancelImportParamFileName ();
    void EditModeOn  ();
    void EditModeOff ();
private:
    Ui::Dialog_Import_TriaxialCompression_CSV *ui;

    bool EditMode;
    QString VygruzkaFileName;
    QString ImportParamFileName;

    TDataImportParams CurrParamsProfile;
    ReadSaveParams    ReadSaveParamsObject;
/*
    QVector <TDataImportParams> ParamsProfiles;
    QString                     XMLFileName;
*/
    void EditModeOnOff (bool);
};
/*------------------------------------------------------------------*/

#endif // DIALOG_IMPORT_TRIAXIALCOMPRESSION_CSV_H
