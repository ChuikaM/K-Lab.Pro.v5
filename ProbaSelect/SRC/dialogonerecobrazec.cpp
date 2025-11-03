#include "dialogonerecobrazec.h"
#include "ui_dialogonerecobrazec.h"

DBOneRecDialogObrazec::DBOneRecDialogObrazec(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DBOneRecDialogObrazec)
{
    ui->setupUi(this);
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

    // Данные эксперимента
    ui->spnOrazecNo->setValue (pRec->OBRAZEC_NO);
    ui->cmbExperimentType->setCurrentIndex (pRec->EXPERIMENT_TYPE);
    ui->edtExperimentDate->setDateTime (pRec->DATE);
    ui->edtDescription->setText (pRec->DESCRIPTION);

    return;
}

void DBOneRecDialogObrazec :: GetData (TDBTableRecordObrazec *pRec)
{
    // Данные эксперимента
    pRec->OBRAZEC_NO = ui->spnOrazecNo->value ();
    pRec->EXPERIMENT_TYPE = ui->cmbExperimentType->currentIndex ();
    pRec->DATE = ui->edtExperimentDate->dateTime ();
    pRec->DESCRIPTION = ui->edtDescription->text ();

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

    // Данные эксперимента
    ui->spnOrazecNo      ->setEnabled (editable);
    ui->cmbExperimentType->setEnabled (editable);
    ui->edtExperimentDate->setEnabled (editable);
    ui->edtDescription   ->setEnabled (editable);

    return;
}




