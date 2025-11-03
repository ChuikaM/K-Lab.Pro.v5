#include "dlg_onerecproba.h"
//#include "ui_dialogonerecproba.h"
#include "ui_dlg_onerecproba.h"
#include <QMessageBox>

DBOneRecDialogProba::DBOneRecDialogProba(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DBOneRecDialogProba)
{
    ui->setupUi(this);

    FillGruntsComboBox ();
//  QObject :: connect (ui->btnEdit, SIGNAL (clicked()), this, SLOT (SetModeEdit()));

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

DBOneRecDialogProba::~DBOneRecDialogProba()
{
    delete ui;
}

void DBOneRecDialogProba :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}

void DBOneRecDialogProba :: SetData (TDBTableRecordProba *pRec)
{
    QString id_str;
    QString id_ved_str;
    QString id_skv_str;
    QString obj_id_str;


    /* Общие данные */
    id_str     = QString::number  (pRec->ID                 );
    ui->lblID          ->setText  (id_str                   );
//  id_ved_str = QString::number  (pRec->VEDOMOST_ID        );
//  ui->lblVedomostID  ->setText  (id_ved_str               );
    id_skv_str = QString::number  (pRec->SKVAZHINA_DATA.ID  );
    ui->lblSkvazhinaID  ->setText (id_skv_str               );
//  ui->lblVedomostName->setText  (pRec->VEDOMOST_NAME      );
    ui->lblSkvazhinaName->setText (pRec->SKVAZHINA_DATA.NAME);
    ui->edtProbaName   ->setText  (pRec->PROBA_NAME         );
    ui->edtShurfName   ->setText  (pRec->SHURF_NAME         );
    ui->spnDeep        ->setValue (pRec->DEEP               );
    ui->spnNaturalPress->setValue (pRec->NATURAL_PRESSURE   );
//  ui->edtGruntName   ->setText  (pRec->GRUNT_NAME         );
    SelectGruntsInComboBoxByID (pRec->GRUNT_TYPE);

    ui->lblObjectID         ->setText (QString::number(pRec->SKVAZHINA_DATA.OBJECT_DATA.ID));
    ui->lblObjectName       ->setText (pRec->SKVAZHINA_DATA.OBJECT_DATA.NAME);
    ui->lblObjectDescription->setText (pRec->SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION);

    /* Гранулометрический состав */
    ui->spnGranP10     ->setValue (pRec->GRAN_P10     );
    ui->spnGran10_5    ->setValue (pRec->GRAN_10_5    );
    ui->spnGran5_2     ->setValue (pRec->GRAN_5_2     );
    ui->spnGran2_1     ->setValue (pRec->GRAN_2_1     );
    ui->spnGran1_05    ->setValue (pRec->GRAN_1_05    );
    ui->spnGran05_025  ->setValue (pRec->GRAN_05_025  );
    ui->spnGran025_01  ->setValue (pRec->GRAN_025_01  );
    ui->spnGran01_005  ->setValue (pRec->GRAN_01_005  );
    ui->spnGran005_001 ->setValue (pRec->GRAN_005_001 );
    ui->spnGran001_0005->setValue (pRec->GRAN_001_0005);
    ui->spnGranM0005   ->setValue (pRec->GRAN_m0005   );

    /* Плотность (г/см3) */
    ui->spnRoS->setValue (pRec->RO_S);
    ui->spnRo ->setValue (pRec->RO  );
    ui->spnRoD->setValue (pRec->RO_D);

    /* Прочие физ. параметры */
    ui->spnPoristN->setValue (pRec->PORIST_N);
    ui->spnPoristE->setValue (pRec->PORIST_E);
    ui->spnWlazhnW->setValue (pRec->WLAZHN_W);
    ui->spnWlazhnG->setValue (pRec->WLAZHN_G);

    /* Пластичность/текучесть */
    ui->spnPlastGrTek->setValue (pRec->PLAST_GR_TEK);
    ui->spnPlastGrRas->setValue (pRec->PLAST_GR_RAS);
    ui->spnPlastIp   ->setValue (pRec->PLAST_IP    );
    ui->spnPlastIL   ->setValue (pRec->PLAST_IL    );

    /* Прочие геолог. параметры */
    ui->spnOrgCont    ->setValue (pRec->ORG_CONT    );
    ui->spnStratIdx   ->setValue (pRec->STRAT_IDX   );
    ui->spnIGENo      ->setValue (pRec->IGE_NO      );
    ui->spnGrWaterDeep->setValue (pRec->GRWATER_DEEP);
    ui->spnBuildPress ->setValue (pRec->BUILD_PRESS );
    ui->spnCotlDeep   ->setValue (pRec->COTL_DEEP   );

    /* Скальные грунты */
    ui->spnSkalnSigmaSzh ->setValue (pRec->SKALN_SIGMA_SZH );
    ui->spnSkalnSigmaRast->setValue (pRec->SKALN_SIGMA_RAST);

    /* Результаты обработки */
/*
    ui->spnPrs3FCE_C ->setValue (pRec->PRS3_FCE_C );
    ui->spnPrs3FCE_Fi->setValue (pRec->PRS3_FCE_FI);
    ui->spnPrs3FCE_E ->setValue (pRec->PRS3_FCE_E );
*/
    return;
}

void DBOneRecDialogProba :: GetData (TDBTableRecordProba *pRec)
{

    /* Общие данные */
    int id     = ui->lblID         ->text().toInt ();
//  int id_ved = ui->lblVedomostID ->text().toInt ();
    int id_skv = ui->lblSkvazhinaID->text().toInt ();

    Q_UNUSED (id_skv)

    pRec->ID               = id;
//  pRec->VEDOMOST_ID      = id_ved;
//  pRec->VEDOMOST_NAME    = ui->lblVedomostName ->text  ();
//  pRec->SKVAZHINA_ID     = id_skv;
//  pRec->SKVAZHINA_NAME   = ui->lblSkvazhinaName->text  ();
    pRec->PROBA_NAME       = ui->edtProbaName    ->text  ();
    pRec->SHURF_NAME       = ui->edtShurfName    ->text  ();
    pRec->DEEP             = ui->spnDeep         ->value ();
    pRec->NATURAL_PRESSURE = ui->spnNaturalPress ->value ();
//  pRec->GRUNT_NAME       = ui->edtGruntName    ->text  ();
    pRec->GRUNT_TYPE       = ui->cmbedtGruntName->itemData (ui->cmbedtGruntName->currentIndex()).toInt ();
//  pRec->GRUNT_NAME       = TGrunts :: Name (pRec->GRUNT_TYPE);
    pRec->GRUNT_NAME       = Soil :: nameByTypeID (pRec->GRUNT_TYPE);

    /* Гранулометрический состав */
    pRec->GRAN_P10      = ui->spnGranP10     ->value ();
    pRec->GRAN_10_5     = ui->spnGran10_5    ->value ();
    pRec->GRAN_5_2      = ui->spnGran5_2     ->value ();
    pRec->GRAN_2_1      = ui->spnGran2_1     ->value ();
    pRec->GRAN_1_05     = ui->spnGran1_05    ->value ();
    pRec->GRAN_05_025   = ui->spnGran05_025  ->value ();
    pRec->GRAN_025_01   = ui->spnGran025_01  ->value ();
    pRec->GRAN_01_005   = ui->spnGran01_005  ->value ();
    pRec->GRAN_005_001  = ui->spnGran005_001 ->value ();
    pRec->GRAN_001_0005 = ui->spnGran001_0005->value ();
    pRec->GRAN_m0005    = ui->spnGranM0005   ->value ();

    /* Плотность (г/см3) */
    pRec->RO_S = ui->spnRoS->value ();
    pRec->RO   = ui->spnRo ->value ();
    pRec->RO_D = ui->spnRoD->value ();

    /* Прочие физ. параметры */
    pRec->PORIST_N = ui->spnPoristN->value ();
    pRec->PORIST_E = ui->spnPoristE->value ();
    pRec->WLAZHN_W = ui->spnWlazhnW->value ();
    pRec->WLAZHN_G = ui->spnWlazhnG->value ();

    /* Пластичность/текучесть */
    pRec->PLAST_GR_TEK = ui->spnPlastGrTek->value ();
    pRec->PLAST_GR_RAS = ui->spnPlastGrRas->value ();
    pRec->PLAST_IP     = ui->spnPlastIp   ->value ();
    pRec->PLAST_IL     = ui->spnPlastIL   ->value ();

    /* Прочие геолог. параметры */
    pRec->ORG_CONT     = ui->spnOrgCont    ->value ();
    pRec->STRAT_IDX    = ui->spnStratIdx   ->value ();
    pRec->IGE_NO       = ui->spnIGENo      ->value ();
    pRec->GRWATER_DEEP = ui->spnGrWaterDeep->value ();
    pRec->BUILD_PRESS  = ui->spnBuildPress ->value ();
    pRec->COTL_DEEP    = ui->spnCotlDeep   ->value ();

    /* Скальные грунты */
    pRec->SKALN_SIGMA_SZH  = ui->spnSkalnSigmaSzh ->value ();
    pRec->SKALN_SIGMA_RAST = ui->spnSkalnSigmaRast->value ();

    /* Результаты обработки */
/*
    pRec->PRS3_FCE_C  = ui->spnPrs3FCE_C ->value ();
    pRec->PRS3_FCE_FI = ui->spnPrs3FCE_Fi->value ();
    pRec->PRS3_FCE_E  = ui->spnPrs3FCE_E ->value ();
*/
    return;
}

void DBOneRecDialogProba :: SetModeEdit ()
{
    SetEditable (true );
}

void DBOneRecDialogProba :: SetModeView ()
{
    SetEditable (false);
}

void DBOneRecDialogProba :: SetEditable (bool editable)
{
    ui->btnClose ->setVisible (!editable);
//  ui->btnEdit  ->setVisible (!editable);
    ui->btnOk    ->setVisible (editable);
    ui->btnCancel->setVisible (editable);

//  ui->edtGruntName->setEnabled (editable);
    ui->cmbedtGruntName->setEnabled (editable);
    ui->edtProbaName   ->setEnabled (editable);
    ui->edtShurfName   ->setEnabled (editable);
    ui->spnDeep        ->setEnabled (editable);
    ui->spnNaturalPress->setEnabled (editable);

    ui->spnGran001_0005->setEnabled (editable);
    ui->spnGran005_001 ->setEnabled (editable);
    ui->spnGran01_005  ->setEnabled (editable);
    ui->spnGran025_01  ->setEnabled (editable);
    ui->spnGran05_025  ->setEnabled (editable);
    ui->spnGran10_5    ->setEnabled (editable);
    ui->spnGran1_05    ->setEnabled (editable);
    ui->spnGran2_1     ->setEnabled (editable);
    ui->spnGran5_2     ->setEnabled (editable);
    ui->spnGranM0005   ->setEnabled (editable);
    ui->spnGranP10     ->setEnabled (editable);

    ui->spnRo ->setEnabled (editable);
    ui->spnRoD->setEnabled (editable);
    ui->spnRoS->setEnabled (editable);

    ui->spnPoristE     ->setEnabled (editable);
    ui->spnPoristN     ->setEnabled (editable);
    ui->spnWlazhnG->setEnabled (editable);
    ui->spnWlazhnW->setEnabled (editable);

    ui->spnPlastGrTek->setEnabled (editable);
    ui->spnPlastGrRas->setEnabled (editable);
    ui->spnPlastIp   ->setEnabled (editable);
    ui->spnPlastIL   ->setEnabled (editable);

    ui->spnOrgCont    ->setEnabled (editable);
    ui->spnStratIdx   ->setEnabled (editable);
    ui->spnIGENo      ->setEnabled (editable);
    ui->spnGrWaterDeep->setEnabled (editable);
    ui->spnBuildPress ->setEnabled (editable);
    ui->spnCotlDeep   ->setEnabled (editable);
/*
    ui->spnPrs3FCE_C   ->setEnabled (editable);
    ui->spnPrs3FCE_E   ->setEnabled (editable);
    ui->spnPrs3FCE_Fi  ->setEnabled (editable);
*/
    return;
}

void DBOneRecDialogProba :: FillGruntsComboBox ()
{
//  TGrunts :: GetGruntsData (Grunts);

    ui->cmbedtGruntName->clear ();
/*
    for (int i=0; i<Grunts.count(); i++)
    {
        ui->cmbedtGruntName->addItem (Grunts[i].Name, Grunts[i].TypeID);
    }
*/
//  ui->cmbedtGruntName->addItems (Soil::names);
    for (int i=0; i<Soil::Count(); i++)
    {
        int     type_id = Soil::type(i).TypeID;
        QString name    = Soil::nameByTypeID(type_id);
        ui->cmbedtGruntName->addItem (name, type_id);
    }
}
void DBOneRecDialogProba :: SelectGruntsInComboBoxByID (int TypeID)
{
    int index = ui->cmbedtGruntName->findData (TypeID);
    ui->cmbedtGruntName->setCurrentIndex (index);
}



// когда меняется значение глубины взятия пробы,
// может производиться автоматический пересчёт
// бытового давления.
void DBOneRecDialogProba :: on_spnDeep_editingFinished()
{
/*
    // если величина бытового давления не задана
    // (значение несуществующее или равно 0 или отрицательноe),
    // то производится его расчёт по упрощённой формуле
    double p = ui->spnNaturalPress->value ();
    if ((!TVoidValueWork::HasValue (p)) || (p <= 0.0))
    {
        p = 2.0 * 9.81 * ui->spnDeep->value ();    // величина быт. давления в кПа исходя из средней плотности 2.0 тыс. кг на м3
        if (p > 0.0) ui->spnNaturalPress->setValue (p);
    }
*/
    static bool already_run = false;

    if (already_run) return;
    already_run = true ;

    double deep, p_old, p_new;

    // если глубина взятия пробы ненулевая, то
    // производится его расчёт по упрощённой формуле
    deep = ui->spnDeep->value ();
    if (deep <= 0.0) goto END;
    p_new = 2.0 * 9.81 * deep;    // величина быт. давления в кПа исходя из средней плотности 2.0 тыс. кг на м3
    if (p_new <= 0.0) goto END;

    // далее, если величина бытового давления не задана
    // (значение несуществующее или равно 0 или отрицательноe),
    // то рассчитанное значение присваивается автоматически
    p_old = ui->spnNaturalPress->value ();
    if (p_new == p_old) goto END;
    if ((!TVoidValueWork::HasValue (p_old)) || (p_old <= 0.0))
    {
        ui->spnNaturalPress->setValue (p_new);
    }
    // иначе - запрос пользователю на изменение значения
    // бытового давления
    else
    {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question (this, QString::fromUtf8("Изменилась глубина отбора монолита."),
                              QString::fromUtf8 ("Сделать упрощённый пересчёт бытового давления?"),
                              QMessageBox::Yes | QMessageBox::No);
        if (reply != QMessageBox::Yes) goto END;
        ui->spnNaturalPress->setValue (p_new);
    }

END:
    already_run = false;
    return;
}
