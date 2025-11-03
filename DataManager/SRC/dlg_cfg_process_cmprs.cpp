#include "dlg_cfg_process_cmprs.h"
#include "ui_dlg_cfg_process_cmprs.h"

#include "programm_options.h"
#include "datatablestruct.h"



TDialogCfgProcessCmprs :: TDialogCfgProcessCmprs (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TDialogCfgProcessCmprs)
{
    ui->setupUi(this);

    QObject :: connect (ui->buttonBox, SIGNAL(accepted()), this, SLOT(SaveAndExit()));
    QObject :: connect (ui->buttonBox, SIGNAL(rejected()), this, SLOT(       Exit()));

    GetDefaults ();
    Redraw ();
}

TDialogCfgProcessCmprs::~TDialogCfgProcessCmprs()
{
    delete ui;
}

/// \brief GetDefaults - считывание значений по умолчанию для тех
/// параметров, которые хранятся в настройках программы
void TDialogCfgProcessCmprs :: GetDefaults ()
{
    QSettings settings(QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));

    QString param_name = "";
    QString param_value = "";

    // тип сглаживания компреccионной кривой
    param_name = PROGRAMM_OPTION_PROCESS_CMPRS_APPROX_TYPE;
    ui->rbtSmoothLinear->setChecked (true);
    if (settings.contains (param_name))
    {
        param_value = settings.value(param_name).toString();
/*
        if (0);
        else if (param_value == PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR) ui->rbtSmoothLinear->setChecked (true);
        else if (param_value == PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA   ) ui->rbtSmoothPPA   ->setChecked (true);
        else if (param_value == PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT) ui->rbtSmoothSplInt->setChecked (true);
*/
    }
    ParamValue_ApproxType = param_value;
}
/// \brief SaveDefaults - сохранение значений по умолчанию для тех
/// параметров, которые хранятся в настройках программы
void TDialogCfgProcessCmprs :: SaveDefaults ()
{
    QSettings settings(QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));

    QString param_name = "";
    QString param_value = "";

    // тип сглаживания компреccионной кривой
/*
    param_name  = PROGRAMM_OPTION_PARAM_NAME_APPROX_TYPE;
    param_value = PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR;
    if (0);
    else if (ui->rbtSmoothLinear->isChecked ()) param_value = PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR;
    else if (ui->rbtSmoothPPA   ->isChecked ()) param_value = PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA   ;
    else if (ui->rbtSmoothSplInt->isChecked ()) param_value = PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT;
    settings.setValue (param_name, param_value);
    // выбранное значение сохраняется также в переменной ParamValue_xxx, чтобы его можно было считать после закрытия диалога
    ParamValue_ApproxType = param_value;
*/
    param_name  = PROGRAMM_OPTION_PROCESS_CMPRS_APPROX_TYPE;
    param_value = ParamValue_ApproxType;
    settings.setValue (param_name, param_value);
}

void TDialogCfgProcessCmprs :: SaveAndExit ()
{
    ApplyChoices ();
    if (ui->chkSmoothSetDefault->isChecked()) SaveDefaults ();
    accept ();
}
void TDialogCfgProcessCmprs ::        Exit ()
{
    reject ();
}

/// \brief Redraw - отрисовывает текущее состояние настроек
void TDialogCfgProcessCmprs :: Redraw ()
{
    if (0);
    else if (ParamValue_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR) ui->rbtSmoothLinear->setChecked (true);
    else if (ParamValue_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA   ) ui->rbtSmoothPPA   ->setChecked (true);
    else if (ParamValue_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT) ui->rbtSmoothSplInt->setChecked (true);
    else                                                                      ui->rbtSmoothLinear->setChecked (true);
}

/// \brief ApplyChoices - преобразует состояние элементов редактирования в значения настроек
/// (операция, обратная методу Redraw ())
void TDialogCfgProcessCmprs :: ApplyChoices ()
{
    QString param_value = "";

    param_value = PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR;
    if (0);
    else if (ui->rbtSmoothLinear->isChecked ()) param_value = PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR;
    else if (ui->rbtSmoothPPA   ->isChecked ()) param_value = PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA   ;
    else if (ui->rbtSmoothSplInt->isChecked ()) param_value = PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT;
    ParamValue_ApproxType = param_value;
}
