#include "dlg_onerecobrazec.h"
//#include "ui_dialogonerecobrazec.h"
#include "ui_dlg_onerecobrazec.h"
#include "math.h"

DBOneRecDialogObrazec::DBOneRecDialogObrazec(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DBOneRecDialogObrazec)
{
    ui->setupUi(this);

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);

    // Теперь, когда мы отказались от понятия "тип эксперимента" у образца
    // (это произошло одновременно с переходом к версии 2.0 структуры базе данных),
    // нам становятся не нужны элементы выбора типа эксперимента.
    //
    ui->cmbExperimentType     ->setVisible (false);
    ui->lblTitleExperimentType->setVisible (false);
}

DBOneRecDialogObrazec::~DBOneRecDialogObrazec()
{
    delete ui;
}

void DBOneRecDialogObrazec :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}

void DBOneRecDialogObrazec :: SetData (TDBTableRecordObrazec *pRec)
{
    QString id_str;
    QString id_obj_str;
    QString id_proba_str;
    QString id_skv_str;
    QString proba_deep;

    // Общие данные
    id_str     = QString::number  (pRec->ID);
    ui->lblID          ->setText  (id_str              );

    id_obj_str = QString::number  (pRec->PROBA_DATA.SKVAZHINA_DATA.OBJECT_DATA.ID);
    ui->lblObjectID         ->setText (id_obj_str);
    ui->lblObjectName       ->setText (pRec->PROBA_DATA.SKVAZHINA_DATA.OBJECT_DATA.NAME);
    ui->lblObjectDescription->setText (pRec->PROBA_DATA.SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION);

    id_skv_str = QString::number  (pRec->PROBA_DATA.SKVAZHINA_DATA.ID);
    ui->lblSkvazhinaID  ->setText (id_skv_str          );
    ui->lblSkvazhinaName->setText (pRec->PROBA_DATA.SKVAZHINA_DATA.NAME);

    id_proba_str = QString::number  (pRec->PROBA_DATA.ID);
    ui->lblProbaID  ->setText (id_proba_str          );
    ui->lblProbaName->setText (pRec->PROBA_DATA.PROBA_NAME);
    proba_deep = QString::number  (pRec->PROBA_DATA.DEEP);
    ui->lblProbaDeep->setText (proba_deep);

    // Данные образца
    ui->spnOrazecNo->setValue (pRec->OBRAZEC_NO);
//  ui->cmbExperimentType->setCurrentIndex (pRec->EXPERIMENT_TYPE);
    ui->edtExperimentDate->setDateTime (pRec->DATE);
    ui->edtDescription->setText (pRec->DESCRIPTION);
/*
    !!!ATT!!! Размеры образца теперь задаются как дробное число
    int diametr_mm = (int) round (pRec->BEGIN_SIZE_DIAM * 1000.0);
    int height_mm  = (int) round (pRec->BEGIN_SIZE_H    * 1000.0);
    ui->spnDiameter->setValue (diametr_mm); // размеры образца хранятся в метрах, но пользователю показываются в мм
    ui->spnHeight  ->setValue (height_mm ); // размеры образца хранятся в метрах, но пользователю показываются в мм
*/
    double diametr_mm = pRec->BEGIN_SIZE_DIAM * 1000.0;
    double height_mm  = pRec->BEGIN_SIZE_H    * 1000.0;
    ui->spnDiameter->setValue (diametr_mm); // размеры образца хранятся в метрах, но пользователю показываются в мм
    ui->spnHeight  ->setValue (height_mm ); // размеры образца хранятся в метрах, но пользователю показываются в мм

    return;
}

void DBOneRecDialogObrazec :: GetData (TDBTableRecordObrazec *pRec)
{
    // Данные образца
    pRec->OBRAZEC_NO = ui->spnOrazecNo->value ();
//  pRec->EXPERIMENT_TYPE = ui->cmbExperimentType->currentIndex ();
    pRec->DATE = ui->edtExperimentDate->dateTime ();
    pRec->DESCRIPTION = ui->edtDescription->text ();
/*
    !!!ATT!!! Размеры образца теперь задаются как дробное число
    pRec->BEGIN_SIZE_DIAM = ((double) (ui->spnDiameter->value ())) / 1000.0; // размеры образца хранятся в метрах, но пользователю показываются в мм
    pRec->BEGIN_SIZE_H    = ((double) (ui->spnHeight  ->value ())) / 1000.0; // размеры образца хранятся в метрах, но пользователю показываются в мм
*/
    pRec->BEGIN_SIZE_DIAM = ui->spnDiameter->value () / 1000.0; // размеры образца хранятся в метрах, но пользователю показываются в мм
    pRec->BEGIN_SIZE_H    = ui->spnHeight  ->value () / 1000.0; // размеры образца хранятся в метрах, но пользователю показываются в мм

    return;
}

void DBOneRecDialogObrazec :: SetModeEdit ()
{
    SetEditable (true );
}

void DBOneRecDialogObrazec :: SetModeView ()
{
    SetEditable (false);
}

void DBOneRecDialogObrazec :: SetEditable (bool editable)
{
    // Кнопки Ok/Cancel/Close
    ui->btnOk    ->setVisible ( editable);
    ui->btnCancel->setVisible ( editable);
    ui->btnClose ->setVisible (!editable);

    // Данные образца
    ui->spnOrazecNo      ->setEnabled (editable);
    ui->cmbExperimentType->setEnabled (editable);
    ui->edtExperimentDate->setEnabled (editable);
    ui->edtDescription   ->setEnabled (editable);
    ui->spnDiameter      ->setEnabled (editable);
    ui->spnHeight        ->setEnabled (editable);

    return;
}




