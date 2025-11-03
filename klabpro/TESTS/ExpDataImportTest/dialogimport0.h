#ifndef DIALOGIMPORT0_H
#define DIALOGIMPORT0_H

#include <QDialog>

#include "dm.h"

namespace Ui {
class DialogImport0;
}

class DialogImport0 : public QDialog
{
    Q_OBJECT

public:
    explicit DialogImport0(QWidget *parent = 0);
    ~DialogImport0();
    void SetImportDataManager (ImportDataManager *pDM);

private slots:
    void SlotSetExperimentType ();
    void SlotAcceptSelectionAndExit ();
    void SlotRejectSelectionAndExit ();

private:
    Ui::DialogImport0 *ui;

    ImportDataManager *pDM;
/*
    int SelectedExperimentType;
    int SelectedDataSourceType;
*/
};

#endif // DIALOGIMPORT0_H
