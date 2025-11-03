#include "dialogimport0.h"
#include "ui_dialogimport0.h"

DialogImport0 :: DialogImport0(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogImport0)
{
    ui->setupUi(this);

    // очистка combobox выбора типа эксперимента и типа источника данных
    ui->cmbExperimentType->clear ();
    ui->cmbDataSourceType->clear ();

    // элемент управления данными
    pDM = 0;

    // Привязка кнопок
    QObject :: connect (ui->buttonBox, SIGNAL(accepted()), this, SLOT(SlotAcceptSelectionAndExit()));
    QObject :: connect (ui->buttonBox, SIGNAL(rejected()), this, SLOT(SlotRejectSelectionAndExit()));
}

void DialogImport0 :: SetImportDataManager (ImportDataManager *argpDM)
{
    pDM = argpDM;

    QObject :: disconnect (ui->cmbExperimentType, SIGNAL (activated(int)), this, SLOT (SlotSetExperimentType ()));

    // очистка combobox выбора типа эксперимента и типа источника данных
    ui->cmbExperimentType->clear ();
    ui->cmbDataSourceType->clear ();

    // заполнение combobox выбора типа эксперимента
    QList <QString> list;
    pDM->GetListOfExperimentTypes (list);
    for (int i=0; i<list.count(); i++)
    {
        ui->cmbExperimentType->addItem (list[i], i);
    }
    QObject :: connect (ui->cmbExperimentType, SIGNAL (activated(int)), this, SLOT (SlotSetExperimentType ()));
}

DialogImport0 :: ~DialogImport0()
{
    delete ui;
}

void DialogImport0 :: SlotSetExperimentType ()
{
    int experiment_type_idx = ui->cmbExperimentType->currentIndex ();

    // заполнение combobox выбора типа источника данных
//  QObject :: disconnect (ui->cmbDataSourceType, SIGNAL (activated(int)), this, SLOT (SlotSetDataSourceType ()));

    ui->cmbDataSourceType->clear ();
    if (!pDM) return;

    QList <QString> list;
    pDM->GetListOfDataSourceTypes (experiment_type_idx, list);
    for (int i=0; i<list.count(); i++)
    {
        ui->cmbDataSourceType->addItem (list[i], i);
    }

//  QObject :: connect (ui->cmbDataSourceType, SIGNAL (activated(int)), this, SLOT (SlotSetDataSourceType ()));

//  sel_obj_idx = ui->cmbObjectSelect->currentData ().toInt ();
//  sel_obj_idx = ui->cmbObjectSelect->itemData (curr_idx).toInt ();
}

void DialogImport0 :: SlotAcceptSelectionAndExit ()
{
    if (!pDM) {accept (); return;}

    pDM->SelectExperimentType (ui->cmbExperimentType->currentIndex ());
    pDM->SelectDataSourceType (ui->cmbDataSourceType->currentIndex ());

    accept ();
    return;
}

void DialogImport0 :: SlotRejectSelectionAndExit ()
{
    if (!pDM) {reject (); return;}

    pDM->SelectExperimentType (-1);
    pDM->SelectDataSourceType (-1);

    reject ();
    return;
}
