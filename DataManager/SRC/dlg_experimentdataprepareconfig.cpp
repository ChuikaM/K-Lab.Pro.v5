#include "dlg_experimentdataprepareconfig.h"
#include "ui_dlg_experimentdataprepareconfig.h"

#include "experiment_data.h"

// глобальный набор настроек алгоритмов подготовки данных эксперимента
// определён в experiment_data.cpp
extern TExperimentDataPrepareConfig ExperimentDataPrepareConfig;


DialogExperimentDataPrepareConfig :: DialogExperimentDataPrepareConfig (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogExperimentDataPrepareConfig)
{
    ui->setupUi(this);

    setWindowTitle ("Параметы подготовки данных эксперимента");

    ExperimentDataPrepareConfig.ReadValuesFromAppSettings ();
    ShowCurrentSettings ();

    QObject :: connect (ui->buttonBox, SIGNAL(accepted()), this, SLOT(SaveAndExit()));
    QObject :: connect (ui->buttonBox, SIGNAL(rejected()), this, SLOT(       Exit()));

#ifdef __DELETED_FRAGMENT__
    Permissions = "0";
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ExperimentDataPermissions"))
    {
        Permissions = settings.value("ExperimentDataPermissions").toString();
    }
/*
    if (Permissions == "A")
    {
    }
*/
#endif /*__DELETED_FRAGMENT__*/

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

DialogExperimentDataPrepareConfig :: ~DialogExperimentDataPrepareConfig ()
{
    delete ui;
}

void DialogExperimentDataPrepareConfig :: SaveAndExit ()
{
    ExperimentDataPrepareConfig.SetCommon_PolynomPower                       (ui->spnCommon_PolynomPower                      ->value());
    ExperimentDataPrepareConfig.SetCommon_MinimalPointsForPrepare            (ui->spnCommon_MinimalPointsForPrepare           ->value());
    ExperimentDataPrepareConfig.SetCommon_MinimalPointsForLocalApproximation (ui->spnCommon_MinimalPointsForLocalApproximation->value());

    ExperimentDataPrepareConfig.SetSmooth_PointsAsBase (ui->spnSmooth_PointsAsBase->value());

    ExperimentDataPrepareConfig.SetPrs3Combo_FirstIntervalsCount          (ui->spnPrs3Combo_FirstIntervalsCount         ->value());
    ExperimentDataPrepareConfig.SetPrs3Combo_MinimalIntervalsCount        (ui->spnPrs3Combo_MinimalIntervalsCount       ->value());
    ExperimentDataPrepareConfig.SetPrs3Combo_IntervalTune_K1_Limit        (ui->spnPrs3Combo_IntervalTune_K1_Limit       ->value());
    ExperimentDataPrepareConfig.SetPrs3Combo_IntervalTune_K2_Quant        (ui->spnPrs3Combo_IntervalTune_K2_Quant       ->value());
    ExperimentDataPrepareConfig.SetPrs3Combo_IntervalTune_MinPoints       (ui->spnPrs3Combo_IntervalTune_MinPoints      ->value());
    ExperimentDataPrepareConfig.SetPrs3Combo_SignedInterval_DiapazonRatio (ui->spnPrs3Combo_SignedInterval_DiapazonRatio->value());

    ExperimentDataPrepareConfig.SetShearCombo_ArgPolynomPower                (ui->spnShearCombo_ArgPolynomPower               ->value());
    ExperimentDataPrepareConfig.SetShearCombo_ArgMinimalPointsForLocalApprox (ui->spnShearCombo_ArgMinimalPointsForLocalApprox->value());
    ExperimentDataPrepareConfig.SetShearCombo_ArgDeviationDetectCoef         (ui->spnShearCombo_ArgDeviationDetectCoef        ->value());
    ExperimentDataPrepareConfig.SetShearCombo_ArgMaxWrongPointsCount         (ui->spnShearCombo_ArgMaxWrongPointsCount        ->value());

    ExperimentDataPrepareConfig.SetShearCombo_ValPolynomPower                (ui->spnShearCombo_ValPolynomPower               ->value());
    ExperimentDataPrepareConfig.SetShearCombo_ValMinimalPointsForLocalApprox (ui->spnShearCombo_ValMinimalPointsForLocalApprox->value());
    ExperimentDataPrepareConfig.SetShearCombo_ValDeviationDetectCoef         (ui->spnShearCombo_ValDeviationDetectCoef        ->value());
    ExperimentDataPrepareConfig.SetShearCombo_ValMaxWrongPointsCount         (ui->spnShearCombo_ValMaxWrongPointsCount        ->value());

    ExperimentDataPrepareConfig.StoreValuesToAppSettings ();
    accept ();
}

void DialogExperimentDataPrepareConfig :: Exit ()
{
    ExperimentDataPrepareConfig.ReadValuesFromAppSettings ();
    reject ();
}

void DialogExperimentDataPrepareConfig::on_pushButton_clicked()
{
}

void DialogExperimentDataPrepareConfig :: ShowCurrentSettings ()
{
    ui->spnCommon_PolynomPower                      ->setValue (ExperimentDataPrepareConfig.GetCommon_PolynomPower                       ());
    ui->spnCommon_MinimalPointsForPrepare           ->setValue (ExperimentDataPrepareConfig.GetCommon_MinimalPointsForPrepare            ());
    ui->spnCommon_MinimalPointsForLocalApproximation->setValue (ExperimentDataPrepareConfig.GetCommon_MinimalPointsForLocalApproximation ());

    ui->spnSmooth_PointsAsBase                      ->setValue (ExperimentDataPrepareConfig.GetSmooth_PointsAsBase                       ());

    ui->spnPrs3Combo_FirstIntervalsCount            ->setValue (ExperimentDataPrepareConfig.GetPrs3Combo_FirstIntervalsCount             ());
    ui->spnPrs3Combo_MinimalIntervalsCount          ->setValue (ExperimentDataPrepareConfig.GetPrs3Combo_MinimalIntervalsCount           ());
    ui->spnPrs3Combo_IntervalTune_K1_Limit          ->setValue (ExperimentDataPrepareConfig.GetPrs3Combo_IntervalTune_K1_Limit           ());
    ui->spnPrs3Combo_IntervalTune_K2_Quant          ->setValue (ExperimentDataPrepareConfig.GetPrs3Combo_IntervalTune_K2_Quant           ());
    ui->spnPrs3Combo_IntervalTune_MinPoints         ->setValue (ExperimentDataPrepareConfig.GetPrs3Combo_IntervalTune_MinPoints          ());
    ui->spnPrs3Combo_SignedInterval_DiapazonRatio   ->setValue (ExperimentDataPrepareConfig.GetPrs3Combo_SignedInterval_DiapazonRatio    ());

    ui->spnShearCombo_ArgPolynomPower               ->setValue (ExperimentDataPrepareConfig.GetShearCombo_ArgPolynomPower                ());
    ui->spnShearCombo_ArgMinimalPointsForLocalApprox->setValue (ExperimentDataPrepareConfig.GetShearCombo_ArgMinimalPointsForLocalApprox ());
    ui->spnShearCombo_ArgDeviationDetectCoef        ->setValue (ExperimentDataPrepareConfig.GetShearCombo_ArgDeviationDetectCoef         ());
    ui->spnShearCombo_ArgMaxWrongPointsCount        ->setValue (ExperimentDataPrepareConfig.GetShearCombo_ArgMaxWrongPointsCount         ());

    ui->spnShearCombo_ValPolynomPower               ->setValue (ExperimentDataPrepareConfig.GetShearCombo_ValPolynomPower                ());
    ui->spnShearCombo_ValMinimalPointsForLocalApprox->setValue (ExperimentDataPrepareConfig.GetShearCombo_ValMinimalPointsForLocalApprox ());
    ui->spnShearCombo_ValDeviationDetectCoef        ->setValue (ExperimentDataPrepareConfig.GetShearCombo_ValDeviationDetectCoef         ());
    ui->spnShearCombo_ValMaxWrongPointsCount        ->setValue (ExperimentDataPrepareConfig.GetShearCombo_ValMaxWrongPointsCount         ());

    ui->lblCommon_PolynomPowerMax->setText (QString("(не более ") + QString::number(ExperimentDataPrepareConfig.GetCommon_PolynomPowerMax()) + QString(")"));
}

void DialogExperimentDataPrepareConfig::on_btnDefaultValues_clicked()
{
    // устанавливаются значения по умолчанию
    ExperimentDataPrepareConfig.GetDefaultValues ();
    // значения отображаются
    ShowCurrentSettings ();
}
