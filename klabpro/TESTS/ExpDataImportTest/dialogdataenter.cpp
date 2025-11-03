#include "dialogdataenter.h"
#include "ui_dialogdataenter.h"

#include "dialogdataenter_abort.h"
#include "dialogdataenter_done.h"
#include "dialogdataenter_overwrite.h"

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogDataEnter::DialogDataEnter(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogDataEnter)
{
    ui->setupUi(this);

    // очистка combobox выбора типа эксперимента и типа источника данных
    ui->cmbExperimentType->clear ();
    ui->cmbSourceType    ->clear ();

    // элемент управления данными
    pDM = 0;

    State = stateINIT;

    ui->tabWidget->setCurrentIndex (0);
    EnableElements ();

    ui->cmbObject   ->setCurrentIndex (-1);
    ui->cmbSkvazhina->setCurrentIndex (-1);
    ui->cmbProba    ->setCurrentIndex (-1);

    QObject :: connect (ui->cmbProba     , SIGNAL(activated(int)), this, SLOT(SlotCheckReadyForSourceFileSelection()));
    QObject :: connect (ui->cmbSourceType, SIGNAL(activated(int)), this, SLOT(SlotCheckReadyForSourceFileSelection()));

    QObject :: connect (ui->tabWidget  , SIGNAL (currentChanged(int)), this, SLOT(SlotTabSelected()));
    QObject :: connect (ui->btnForward , SIGNAL (clicked       (   )), this, SLOT(SlotForward    ()));
    QObject :: connect (ui->btnBackward, SIGNAL (clicked       (   )), this, SLOT(SlotBackward   ()));

    QObject :: connect (ui->edtSourceFile   , SIGNAL(textChanged(QString)), this, SLOT(SlotSourceFileChanged   ()));
    QObject :: connect (ui->edtIdentificator, SIGNAL(textChanged(QString)), this, SLOT(SlotIdentificatorChanged()));

    QObject :: connect (ui->btnApply, SIGNAL(clicked()), this, SLOT(SlotApply()));
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogDataEnter::~DialogDataEnter()
{
    delete ui;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: SetImportDataManager (ImportDataManager *argpDM)
{
    pDM = argpDM;

    QObject :: disconnect (ui->cmbExperimentType, SIGNAL (activated(int)), this, SLOT (SlotExperimentTypeSelected ()));

    // очистка combobox выбора типа эксперимента и типа источника данных
    ui->cmbExperimentType->clear ();
    ui->cmbSourceType    ->clear ();

    // заполнение combobox выбора типа эксперимента
    QList <QString> list;
    pDM->GetListOfExperimentTypes (list);
    for (int i=0; i<list.count(); i++)
    {
        ui->cmbExperimentType->addItem (list[i], i);
    }
    ui->cmbExperimentType->setCurrentText ("");
    ui->cmbExperimentType->setCurrentIndex (-1);
    QObject :: connect (ui->cmbExperimentType, SIGNAL (activated(int)), this, SLOT (SlotExperimentTypeSelected ()));
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: SlotExperimentTypeSelected ()
{
    if (!ui->cmbExperimentType->currentText().isEmpty())
    {
        if (State == stateINIT) State = stateSELECT_STORE_TYPE;
        EnableElements ();

        int experiment_type_idx = ui->cmbExperimentType->currentIndex ();

        // заполнение combobox выбора типа источника данных
//      QObject :: disconnect (ui->cmbDataSourceType, SIGNAL (activated(int)), this, SLOT (SlotSetDataSourceType ()));

        ui->cmbSourceType->clear ();
        if (!pDM) return;

        QList <QString> list;
        pDM->GetListOfDataSourceTypes (experiment_type_idx, list);
        for (int i=0; i<list.count(); i++)
        {
            ui->cmbSourceType->addItem (list[i], i);
        }

//      QObject :: connect (ui->cmbDataSourceType, SIGNAL (activated(int)), this, SLOT (SlotSetDataSourceType ()));

//      sel_obj_idx = ui->cmbObjectSelect->currentData ().toInt ();
//      sel_obj_idx = ui->cmbObjectSelect->itemData (curr_idx).toInt ();
    }
    else
    {
        State = stateINIT;
        ui->cmbSourceType->clear ();
        EnableElements ();
    }
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: SlotCheckReadyForSourceFileSelection ()
{
    if ((!ui->cmbSourceType->currentText().isEmpty()) &&
        (!ui->cmbProba     ->currentText().isEmpty())  )
    {
        if (State == stateSELECT_STORE_TYPE) State = stateSELECT_STORE_FILE;
        EnableElements ();

        QString text;
        text = ui->cmbProba->currentText () + " " + ui->cmbExperimentType->currentText() + " " + ui->edtDateTime->text();
        ui->edtIdentificator->setText (text);
    }
    else
    {
        if (State != stateINIT) State = stateSELECT_STORE_TYPE;
        EnableElements ();
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: SlotSourceFileChanged ()
{
    if ((!ui->edtSourceFile->text().isEmpty()))
    {
        if (State == stateSELECT_STORE_FILE) State = stateSET_IDENTIFICATOR;
        EnableElements ();
    }
    else
    {
        if ((State != stateINIT) && (State != stateSELECT_STORE_TYPE)) State = stateSELECT_STORE_FILE;
        EnableElements ();
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: SlotIdentificatorChanged ()
{
    EnableElements ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: SlotTabSelected ()
{
    EnableElements ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: SlotForward ()
{
    int cur_tab = ui->tabWidget->currentIndex ();
    if (cur_tab < (ui->tabWidget->tabBar()->count() - 1)) cur_tab ++ ;
    ui->tabWidget->setCurrentIndex (cur_tab);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: SlotBackward ()
{
    int cur_tab = ui->tabWidget->currentIndex ();
    if (cur_tab > 0) cur_tab -- ;
    ui->tabWidget->setCurrentIndex (cur_tab);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: SlotApply ()
{
    QString text;
    text = ui->edtIdentificator->text ();
    text = text.right (1);

    if (text == "1")
    {
        DialogDataEnter_Done *p_dlg = new DialogDataEnter_Done (this);
        p_dlg->exec ();
    }
    else if (text == "2")
    {
        DialogDataEnter_Overwrite *p_dlg = new DialogDataEnter_Overwrite (this);
        p_dlg->exec ();
    }
    else
    {
        DialogDataEnter_Abort *p_dlg = new DialogDataEnter_Abort (this);
        p_dlg->exec ();
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogDataEnter :: EnableElements ()
{
    if (State == stateINIT)
    {
        ui->tabWidget->setTabEnabled (0, true );
        ui->tabWidget->setTabEnabled (1, false);
        ui->tabWidget->setTabEnabled (2, false);

        ui->edtDateTime->setEnabled         (true );
        ui->cmbExperimentType->setEnabled   (true );
        ui->cmbSourceType    ->setEnabled   (false);

        ui->cmbObject     ->setEnabled (true );
        ui->cmbSkvazhina  ->setEnabled (true );
        ui->cmbProba      ->setEnabled (true );
        ui->btnProbaSelect->setEnabled (true );


        ui->edtSourceFile      ->setEnabled (false);
        ui->cmbSourceFileFormat->setEnabled (false);
        ui->grpSourceFileExtraParams->setEnabled (false);
        ui->btnTest->setEnabled (false);


        ui->edtIdentificator->setEnabled (false);
        ui->edtDescription  ->setEnabled (false);

        ui->btnApply   ->setEnabled (false);
        ui->btnCancel  ->setEnabled (true );
        ui->btnBackward->setEnabled (ui->tabWidget->currentIndex() > 0);
        ui->btnForward ->setEnabled (false);
    }
    else if (State == stateSELECT_STORE_TYPE)
    {
        ui->tabWidget->setTabEnabled (0, true );
        ui->tabWidget->setTabEnabled (1, false);
        ui->tabWidget->setTabEnabled (2, false);

        ui->edtDateTime->setEnabled         (true );
        ui->cmbExperimentType->setEnabled   (true );
        ui->cmbSourceType    ->setEnabled   (true );

        ui->cmbObject     ->setEnabled (true );
        ui->cmbSkvazhina  ->setEnabled (true );
        ui->cmbProba      ->setEnabled (true );
        ui->btnProbaSelect->setEnabled (true );


        ui->edtSourceFile      ->setEnabled (false);
        ui->cmbSourceFileFormat->setEnabled (false);
        ui->grpSourceFileExtraParams->setEnabled (false);
        ui->btnTest->setEnabled (false);


        ui->edtIdentificator->setEnabled (false);
        ui->edtDescription  ->setEnabled (false);

        ui->btnApply   ->setEnabled (false);
        ui->btnCancel  ->setEnabled (true );
        ui->btnBackward->setEnabled (ui->tabWidget->currentIndex() > 0);
        ui->btnForward ->setEnabled (false);
    }
    else if (State == stateSELECT_STORE_FILE)
    {
        ui->tabWidget->setTabEnabled (0, true );
        ui->tabWidget->setTabEnabled (1, true );
        ui->tabWidget->setTabEnabled (2, false);

        ui->edtDateTime->setEnabled         (true );
        ui->cmbExperimentType->setEnabled   (true );
        ui->cmbSourceType    ->setEnabled   (true );

        ui->cmbObject     ->setEnabled (true );
        ui->cmbSkvazhina  ->setEnabled (true );
        ui->cmbProba      ->setEnabled (true );
        ui->btnProbaSelect->setEnabled (true );


        ui->edtSourceFile      ->setEnabled (true );
        ui->cmbSourceFileFormat->setEnabled (true );
        ui->grpSourceFileExtraParams->setEnabled (true );
        ui->btnTest->setEnabled (false);


        ui->edtIdentificator->setEnabled (false);
        ui->edtDescription  ->setEnabled (false);

        ui->btnApply   ->setEnabled (false);
        ui->btnCancel  ->setEnabled (true );
        ui->btnBackward->setEnabled (ui->tabWidget->currentIndex() > 0);
        ui->btnForward ->setEnabled (ui->tabWidget->currentIndex() < 1);
    }
    else if (State == stateSET_IDENTIFICATOR)
    {
        ui->tabWidget->setTabEnabled (0, true );
        ui->tabWidget->setTabEnabled (1, true );
        ui->tabWidget->setTabEnabled (2, true );

        ui->edtDateTime->setEnabled         (true );
        ui->cmbExperimentType->setEnabled   (true );
        ui->cmbSourceType    ->setEnabled   (true );

        ui->cmbObject     ->setEnabled (true );
        ui->cmbSkvazhina  ->setEnabled (true );
        ui->cmbProba      ->setEnabled (true );
        ui->btnProbaSelect->setEnabled (true );


        ui->edtSourceFile      ->setEnabled (true );
        ui->cmbSourceFileFormat->setEnabled (true );
        ui->grpSourceFileExtraParams->setEnabled (true );
        ui->btnTest->setEnabled (true );


        ui->edtIdentificator->setEnabled (true );
        ui->edtDescription  ->setEnabled (true );

        ui->btnApply   ->setEnabled (!ui->edtIdentificator->text().isEmpty());
        ui->btnCancel  ->setEnabled (true );
        ui->btnBackward->setEnabled (ui->tabWidget->currentIndex() > 0);
        ui->btnForward ->setEnabled (ui->tabWidget->currentIndex() < 2);
    }
    else
    {
        ui->tabWidget->setTabEnabled (0, true );
        ui->tabWidget->setTabEnabled (1, false);
        ui->tabWidget->setTabEnabled (2, false);

        ui->edtDateTime->setEnabled         (true );
        ui->cmbExperimentType->setEnabled   (true );
        ui->cmbSourceType    ->setEnabled   (false);

        ui->cmbObject     ->setEnabled (true );
        ui->cmbSkvazhina  ->setEnabled (true );
        ui->cmbProba      ->setEnabled (true );
        ui->btnProbaSelect->setEnabled (true );


        ui->edtSourceFile      ->setEnabled (false);
        ui->cmbSourceFileFormat->setEnabled (false);
        ui->grpSourceFileExtraParams->setEnabled (false);
        ui->btnTest->setEnabled (false);


        ui->edtIdentificator->setEnabled (false);
        ui->edtDescription  ->setEnabled (false);

        ui->btnApply   ->setEnabled (false);
        ui->btnCancel  ->setEnabled (true );
        ui->btnBackward->setEnabled (ui->tabWidget->currentIndex() > 0);
        ui->btnForward ->setEnabled (false);
    }
}

/*------------------------------------------------------------------*/
