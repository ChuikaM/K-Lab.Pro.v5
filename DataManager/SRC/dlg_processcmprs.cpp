#include <QList>

#include "dlg_processcmprs.h"
//#include "ui_dialogprocesscmprs.h"
#include "ui_dlg_processcmprs.h"

//#include "reportparamsdialog.h"
#include "reportparamsdialog_v2.h"

#include "dlg_cfg_process_cmprs.h"
#include "programm_options.h"
#include "dlg_processcmprs_intervals.h"

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL

#define ROUND_INTERVALS 100; // число отрезков, из которых строится круг на графике

/*

stk idx | содержимое
--------|------------------------------------------------------------
  0     | pltReport_KPoristSigma
  1     | pltReport_dHSigma
  2     | Расчёт параметров
  3     | pltReport_ExperimentSourceData - График исходных данных эксперимента, pltReport_EoedK - График расчёта EoedK
  4     | pltEpsylonEoed - отображение текущего расчёта
  5     | pltReport_EpsylonEoed, pltReport_EpsylonEoed_v2

*/

// СП 22.13330.2011
/*
5.3.6 В лабораторных условиях модули деформации глинистых грунтов могут быть
определены в компрессионных приборах и прибоpax трехосного сжатия (ГОСТ 12248).
Для  сооружений  I  и  II  уровней  ответственности  значения E по  лабораторным
данным должны уточняться на основе их сопоставления с результатами параллельно
проводимых испытаний того же грунта штампами, прессиометрами (см. 5.3.3, 5.3.4), а
также  в  приборах  трехосного  сжатия.  Для  сооружений  III  уровня  ответственности
допускается определять значения E только по результатам компрессионных испытаний,
корректируя их с помощью повышающих коэффициентов mk, приведенных в таблице 5.1.
Эти  коэффициенты  распространяются  на  четвертичные  глинистые  грунты
с показателем  текучести  0  < IL ≤  1,  при  этом  значения  модуля  деформации
по компрессионным испытаниям следует вычислять в интервале давлений 0,1—0,2 МПа, а
значение коэффициента β, учитывающего отсутствие поперечных деформаций грунтов,
принимать в соответствии с рекомендациями ГОСТ 12248.
*/

/*
СП 22.13330.2016
5.3.7
...
Для сооружений геотехнической категории 1 допускается определять значения Е
только по результатам компрессионных испытаний, корректируя их с помощью
повышающих коэффициентов moed, приведенных в таблице 5.1. Эти коэффициенты
распространяются на четвертичные глинистые грунты с показателем текучести
0  < IL ≤  1. При этом в качестве модуля деформации по компрессионным
испытаниям принимается значение секущего модуля Eoed (ГОСТ 12248),
вычисленного в интервале давлений 0,1-0,2 МПа
*/
#define DEFAULT_INTERVAL_P_BEGIN_KPA 100.0    // нижняя граница диапазона 0,1—0,2 МПа
#define DEFAULT_INTERVAL_P_END_KPA   200.0    // верхняя граница диапазона 0,1—0,2 МПа


/*==================================================================*/
/*             вспомогательные классы, данные и функции             */
/*==================================================================*/


/*------------------------------------------------------------------*/
/* функция и необходимые для неё данные, требуемые для расчёта      */
/* показателя аппроксимирующей функции степенной функции для Eoed   */
/*------------------------------------------------------------------*/
static TDataForEoedPowerFunApprox DataForEoedPowerFunApprox;

#ifdef __DELETED_FRAGMENT__
// вариант функции, рассчитывающей отклонение по разности
// площадей под участками графика Eoed и апроксимирующей
// степенной функции (то есть, между произведениями Eoed_i
// на ширину i-го интервала и интегралом от степенной
// ф-ции на этих интервалах)
static double EoedPowerFunDeviation (double PowerCoef_m)
{
    double delta_s = 0.0;

    int n;
    n = DataForEoedPowerFunApprox.Intervals.size ();

    for (int i=0; i<n; i++)
    {
        double p_i   = DataForEoedPowerFunApprox.Intervals.at(i).P_curr;
        double p_i_1 = DataForEoedPowerFunApprox.Intervals.at(i).P_prev;
        double e_oed = DataForEoedPowerFunApprox.Intervals.at(i).E_oed ;

        double p_ref     = DataForEoedPowerFunApprox.Pref    ;
        double e_oed_ref = DataForEoedPowerFunApprox.Eoed_ref;

        double s_original_i    = e_oed * (p_i - p_i_1);
        double s_approximate_i;

        double m_plus_1 = PowerCoef_m + 1.0;
        double divider1 = pow (p_ref, PowerCoef_m);
        double divider2 = m_plus_1;
        if (fabs(divider1) < 1.0e-10) continue;
        if (fabs(divider2) < 1.0e-10) continue;
        s_approximate_i = e_oed_ref / divider1 * (pow (p_i, m_plus_1) - pow (p_i_1, m_plus_1)) / m_plus_1;

        delta_s = delta_s + fabs (s_approximate_i - s_original_i);
    }

    return -delta_s; /* возвращается минус сумма разниц площадей, так как нам надо найти её минимум, а используем для этого алгоритм максимизации */
}
#endif /*__DELETED_FRAGMENT__*/

// вариант 2 функции, рассчитывающей отклонение по
// квадрату разности значений Eoed на границах интервалов
// и значений аппроксимирующей степенной функции в этих
// точках
static double EoedPowerFunDeviationV2 (double PowerCoef_m)
{
    double delta_s = 0.0;

    int n;
    n = DataForEoedPowerFunApprox.Intervals.size ();

    for (int i=0; i<n; i++)
    {
        double p_i   = DataForEoedPowerFunApprox.Intervals.at(i).P_curr;
        double p_i_1 = DataForEoedPowerFunApprox.Intervals.at(i).P_prev;
        double e_oed = DataForEoedPowerFunApprox.Intervals.at(i).E_oed ;

        double p_ref     = DataForEoedPowerFunApprox.Pref    ;
        double e_oed_ref = DataForEoedPowerFunApprox.Eoed_ref;

        double e_oed_app_i   = e_oed_ref * pow ((p_i   / p_ref), PowerCoef_m);
        double e_oed_app_i_1 = e_oed_ref * pow ((p_i_1 / p_ref), PowerCoef_m);

        double d_e_oed_i   = e_oed_app_i   - e_oed;
        double d_e_oed_i_1 = e_oed_app_i_1 - e_oed;

        delta_s = delta_s + (d_e_oed_i * d_e_oed_i) + (d_e_oed_i_1 * d_e_oed_i_1);
    }

    return -delta_s; /* возвращается минус сумма разниц площадей, так как нам надо найти её минимум, а используем для этого алгоритм максимизации */
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/



/*==================================================================*/
/*                методы класса DialogProcessCmprs                  */
/*==================================================================*/



/*------------------------------------------------------------------*/
/*                           конструктор                            */
/*------------------------------------------------------------------*/
DialogProcessCmprs :: DialogProcessCmprs (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogProcessCmprs),
    pHelpBrowser(0)
{
    ui->setupUi(this);

    setWindowTitle ("Обработка данных эксперимента1");

    pMainObject = 0;
    pProbaDataModel = 0;
    Obrazcy.clear ();
    ProcessDataForObrazcy.clear ();
    pExperimentData = 0;
    ColorSelectCounter = -1;

    IndexOfSelectedObrazec  = -1;
    SelectedGraphForCalcAll = -1;

    GraphCalcEoed     = 0;
    GraphCalcSelectedIntervalEpsylon = 0;
    GraphCalcSelectedIntervalEoed    = 0;
    GraphCalcSelectedIntervalVertical1  = 0;
    GraphCalcSelectedIntervalVertical2  = 0;
    GraphCalcSelectedIntervalVertical3  = 0;
    GraphCalcSelectedIntervalVertical4  = 0;
    GraphCalcSelectedIntervalHorizontal = 0;
    GraphCalcPref = 0;
    GraphCalcPrefPolynom = 0;
    GraphCalcEoedRef = 0;
    GraphCalcEoedPowerFun = 0;

    MainMode = mainmodeView;
    CalcMode = calcmodeNone;

    UsingForCalc.clear ();

//  ReportFileName = "";

    QObject :: connect (ui->btnOk, SIGNAL(clicked()), this, SLOT(SlotApply()));

    ui->pltEpsylonEoed   ->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltEpsylonEoed   ->yAxis ->setLabel ("Отн. деформация ε    .");
//  ui->pltEpsylonEoed   ->yAxis2->setLabel ("Модуль деформации Eoed, кПа");
//  ui->pltEpsylonEoed   ->yAxis2->setVisible (true );

    ui->pltReport_EpsylonEoed->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltReport_EpsylonEoed->yAxis ->setLabel ("Отн. деформация ε    .");

    ui->pltReport_KPoristSigma->xAxis2->setLabel ("Вертикальное давление, кПа    .");
    ui->pltReport_KPoristSigma->xAxis2->setVisible (true );
    ui->pltReport_KPoristSigma->xAxis ->setVisible (false);
    ui->pltReport_KPoristSigma->yAxis ->setLabel ("Коффициент пористости    .");
    ui->pltReport_KPoristSigma->xAxis2->setScaleType (QCPAxis::stLogarithmic);
//  ui->pltReport_KPoristSigma->yAxis ->setRangeReversed (true );
    ui->pltReport_KPoristSigma->xAxis2->grid()->setVisible (true);
    ui->pltReport_KPoristSigma->xAxis2->grid()->setSubGridVisible (true);

    ui->pltCalc_EpsylonEoed->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltCalc_EpsylonEoed->yAxis ->setLabel ("Отн. деформация ε    .");
    ui->pltCalc_EpsylonEoed->yAxis2->setLabel ("Модуль деформации Eoed, кПа    .");
    ui->pltCalc_EpsylonEoed->yAxis2->setVisible (true );

    ui->pltReport_dHSigma->xAxis2->setLabel ("Вертикальное давление    .");
    ui->pltReport_dHSigma->xAxis2->setVisible (true );
    ui->pltReport_dHSigma->xAxis ->setVisible (false);
    ui->pltReport_dHSigma->yAxis ->setLabel ("Высота образца (деформация)    .");
    ui->pltReport_dHSigma->yAxis ->setRangeReversed (true );

    ui->pltReport_ExperimentSourceData->xAxis2->setLabel ("Вертикальное давление    .");
    ui->pltReport_ExperimentSourceData->xAxis2->setVisible (true );
    ui->pltReport_ExperimentSourceData->xAxis ->setVisible (false);
    ui->pltReport_ExperimentSourceData->yAxis ->setLabel ("Отн. деформация ε    .");
    ui->pltReport_ExperimentSourceData->yAxis ->setRangeReversed (true );
    ui->pltReport_ExperimentSourceData->xAxis2->grid()->setVisible (true );
    ui->pltReport_ExperimentSourceData->yAxis ->grid()->setVisible (true );

    ui->pltCalc_EpsylonEoedK->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltCalc_EpsylonEoedK->yAxis ->setLabel ("Отн. деформация ε    .");

    ui->pltReport_EoedK->xAxis2->setLabel ("Вертикальное давление    .");
    ui->pltReport_EoedK->xAxis2->setVisible (true );
    ui->pltReport_EoedK->xAxis ->setVisible (false);
    ui->pltReport_EoedK->yAxis ->setLabel ("Отн. деформация ε    .");
    ui->pltReport_EoedK->yAxis ->setRangeReversed (true );
    ui->pltReport_EoedK->xAxis2->grid()->setVisible (true );
    ui->pltReport_EoedK->yAxis ->grid()->setVisible (true );

    // Разрешаем выделение строк
//  ui->tableWidget->setSelectionBehavior (QAbstractItemView::SelectRows);
    // Устанавливаем режим выделения нескольких строк в таблице
//  ui->tableWidget->setSelectionMode (QAbstractItemView::MultiSelection);
    // Изначально устанавливаем запрет на выделение ячеек таблицы
    ui->tableWidget->setSelectionMode (QAbstractItemView::NoSelection);
    // Устанавливаем размер колонок по содержимому
    ui->tableWidget->resizeColumnsToContents ();
//  ui->tableWidget->setItemDelegate (new QSqlRelationalDelegate (ui->tableView));
    ui->tableWidget->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tableWidget->horizontalHeader()->setStretchLastSection (true);

    QObject :: connect (ui->tableWidget->selectionModel(), SIGNAL(selectionChanged(const QItemSelection, const QItemSelection)), this, SLOT(SlotSelectionChanged()));
    QObject :: connect (ui->tableWidget, SIGNAL(cellClicked(int,int)), this, SLOT(SlotOnTableClicked(int,int)));

    QObject :: connect (ui->tblCalc->selectionModel(), SIGNAL(selectionChanged(const QItemSelection, const QItemSelection)), this, SLOT(SlotIntervalSelected()));

//  QObject :: connect (ui->spnCalcPref, SIGNAL(valueChanged(double)), this, SLOT(SlotPrefChanged()));
    QObject :: connect (ui->spnCalcPref, SIGNAL(editingFinished   ()), this, SLOT(SlotPrefChanged()));
    QObject :: connect (ui->chkShowEpsylonApproxPref, SIGNAL(stateChanged(int)), this, SLOT(SlotShowEpsylonApproxPref()));

    QObject :: connect (ui->pltCalc_EpsylonEoed , SIGNAL(mouseRelease(QMouseEvent *)), this, SLOT(contextMenuRequest(QMouseEvent *)));
    QObject :: connect (ui->pltCalc_EpsylonEoedK, SIGNAL(mouseRelease(QMouseEvent *)), this, SLOT(contextMenuRequest(QMouseEvent *)));

//  ui->label_6 ->setVisible (false);

    ui->btnTest1->setVisible (false);
    ui->btnCalcParamEoedK->setVisible (false);

// !!!ATT!!! эти параметры ранее не рассчитывались и их отображение было скрыто
//           теперь (24.08.2021 г.) расчёт сделан и отображение восстанавливается
//           если всё будет работать, то этот фрагмент можно будет удалить
//  ui->lblTitleM0      ->setVisible (false);
//  ui->lblValM0        ->setVisible (false); // ui->     spnM0      ->setVisible (false);
//  ui->lblUnitsM0      ->setVisible (false);
//  ui->lblTitlePoristE0->setVisible (false);
//  ui->lblValPoristE0  ->setVisible (false); // ui->     spnPoristE0->setVisible (false);
//  ui->lblUnitsPoristE0->setVisible (false);
//  ui->lblTitleEk      ->setVisible (false);
//  ui->lblValEk        ->setVisible (false); // ui->     spnEk      ->setVisible (false);
//  ui->lblUnitsEk      ->setVisible (false);
//  ui->lblTitleBeta    ->setVisible (false);
//  ui->lblValBeta      ->setVisible (false); // ui->     spnBeta    ->setVisible (false);
//  ui->lblUnitsBeta    ->setVisible (false);

    ui->btnCalcPref     ->setVisible (false);

/* !!!ATT!!! отображение значений Ek и m0 раньше было скрыто, так как эти параметры не рассчитывались.
 * теперь, с 18.08.2021 г., будет производиться их расчёт и они снова отображаются
    ui->lblTitleCalcM0 ->setVisible (false);
    ui->lblCalcM0      ->setVisible (false);
    ui->lblTitleCalcEk ->setVisible (false);
    ui->lblCalcEk      ->setVisible (false);
*/
    PolynomCoef.clear ();

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);

    // настройка вывода графиков для отчёта
    Report_Plot_Format.Pressure_Unit_MPa     = false;
    Report_Plot_Format.Pressure_Precision    = 0;
    Report_Plot_Format.EpsylonDirection_Down = false;
    Report_Plot_Format.Legend                = false;
    Report_Plot_Format.LegendPos             = reppltlegendposUpLeft;

    // Для расчёта по новому ГОСТ 12248.4 требуется значение
    // вертикального напряжения от собственного веса грунта
    // (бытовое давление)
    SigmaZGravity_MPa = 0.0;

    // первоначальная установка параметров расчёта EoedK (ГОСТ 12248.4)
    CalcModeEtangent = etancalcmodeAUTO;
//  CalcModeEtangent = etancalcmodeGOST;
    CalcEoedKManual_Point1_Epsylon = 0.0;
    CalcEoedKManual_Point1_Sigma   = 0.0;
    CalcEoedKManual_Point2_Epsylon = 0.0;
    CalcEoedKManual_Point2_Sigma   = 0.0;
    NewCalcVal_Epsylon1A  = 0.0;
    NewCalcVal_Epsylon1ZG = 0.0;

    FlagCalcEoedKCoefB_IsUnknown = true ;

    // первоначальное скрытие параметров расчёта E
    HideCalcParamsEoedK ();

    // !!!ATT!!!
    // Панель работы с отчётами скрыта, все её функции теперь
    // перенесены из этого диалога обработки данных в главноe
    // окно, в контекстноe меню.
    // Следующим шагом будет полное удаление панели из этого
    // диалога, а также всего, что на неё ссылается
    ui->grpReport->setVisible (false);

//  ui->btnHelp->setVisible (false);

    CalcPlot_LegendShow = true;
    QSettings settings(QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));
    if (settings.contains (PROGRAMM_OPTION_PROCESS_CMPRS_CALC_PLOT_LeGeND_SHOW))
    {
        CalcPlot_LegendShow = (settings.value(PROGRAMM_OPTION_PROCESS_CMPRS_CALC_PLOT_LeGeND_SHOW).toInt() != 0);
    }

    pSmoothedCalcExperimentData = 0;
}
/*------------------------------------------------------------------*/
/*                            деструктор                            */
/*------------------------------------------------------------------*/
DialogProcessCmprs :: ~DialogProcessCmprs ()
{
    delete ui;

    if (pSmoothedCalcExperimentData != 0) delete pSmoothedCalcExperimentData;
    pSmoothedCalcExperimentData = 0;
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SetMainObject (TDataManager *argpMainObject)
{
    // инициализируется ссылка на DataManager (она пригодится много раз)
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    // инициализируется элемент, предназначенный для считывания данных экспериментов из хранилища
    pExperimentData = new TExperimentData_Cmprs (0);
//  pExperimentData->SetDBDirName (pMainObject->GetDBDirPath());
    pExperimentData->SetFileArchieveDirName (pMainObject->GetFileArchieveDirPath());
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SetProbaDataModel (QAbstractItemModel *pModel)
{
    pProbaDataModel = pModel;
    if (pProbaDataModel == 0) return;

    // считывание из модели данных по пробе (монолиту)
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    Proba = v.value <TDBTableRecordProba> ();

    // заполнение шапки (заголовка) окна данными по объекту/скважине/пробе
//  ui->lblID         ->setText (QString::number (Proba.ID));
    ui->lblProbaID  ->setText (QString::number (Proba.ID));
    ui->lblProbaDeep->setText (QString::number (Proba.DEEP));
    ui->lblProbaName->setText (Proba.PROBA_NAME);
    ui->lblTitleDescription->hide (); // метка Description скрыта, потому что пока неясно, что в ней выводить
    ui->lblDescription     ->hide ();
    ui->lblProbaNaturalPress->setText (QString::number (Proba.NATURAL_PRESSURE));

    ui->lblSkvazhinaID  ->setText (QString::number (Proba.SKVAZHINA_DATA.ID));
    ui->lblSkvazhinaName->setText (Proba.SKVAZHINA_DATA.NAME);

    ui->lblObjectID         ->setText (QString::number (Proba.SKVAZHINA_DATA.OBJECT_DATA.ID));
    ui->lblObjectName       ->setText (Proba.SKVAZHINA_DATA.OBJECT_DATA.NAME);
    ui->lblObjectDescription->setText (Proba.SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION);

    // считывание из модели данных по образцам, относящимся к пробе
    // и считывание данных экспериментов по ним
    Obrazcy.clear ();
    ProcessDataForObrazcy.clear ();
    int obrazcy_count = pProbaDataModel->data (QModelIndex(), pdrltypeGET_OBRAZCY_COUNT).toInt();

//  UsingForFiC .clear ();
//  UsingForE   .clear ();
    UsingForCalc.clear ();

    for (int i=0; i<obrazcy_count; i++)
    {
        // считывание данных, описывающих образец
        TDBTableRecordObrazec obrazec;
        QModelIndex obrazec_pointer = pProbaDataModel->index (i, 0);
        v = pProbaDataModel->data (obrazec_pointer, pdrltypeGET_OBRAZEC_DATA);
        obrazec = v.value <TDBTableRecordObrazec> ();
//      if (obrazec.PRS3_IS_EXPERIMENT_DATA)
        {
            Obrazcy.append (obrazec);
        }

        // считывание данных эксперимента, проведённого над данным образцом
        TProcessDataForOneObrazec process_data_for_obrazec;
        ClearProcessDataForOneObrazec (&process_data_for_obrazec);
        GetExperimentDataForObrazec (i, &process_data_for_obrazec);
        ProcessDataForObrazcy.append (process_data_for_obrazec);

        UsingForCalc.append (false);
    }

    // создание столбцов в таблице данных
    ui->tableWidget->setColumnCount (3);
    // формирование заголовков таблицы данных
    QTableWidgetItem *newItem0 = new QTableWidgetItem(QString("№"));
    ui->tableWidget->setHorizontalHeaderItem (0, newItem0);
    QTableWidgetItem *newItem1 = new QTableWidgetItem(QString("Исп. в\nрасч."));
    ui->tableWidget->setHorizontalHeaderItem (1, newItem1);
    QTableWidgetItem *newItem2 = new QTableWidgetItem(QString("Образец"));
    ui->tableWidget->setHorizontalHeaderItem (2, newItem2);

    // скрываем вертикальный заголовок
    ui->tableWidget->verticalHeader()->setHidden (true);
    // делаем первые три столбца минимальной ширины
    ui->tableWidget->horizontalHeader()->resizeSection (0, 40);
    ui->tableWidget->horizontalHeader()->resizeSection (1, 40);
//  ui->tableWidget->horizontalHeader()->resizeSection (2, 40);

    // первоначально очищаем таблицу данных
//  ui->tableWidget->clear ();
    ui->tableWidget->setRowCount (0);

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    // заполнение таблицы данными по образцам
    for (int i=0; i<Obrazcy.count(); i++)
    {
        QString val;
        QTableWidgetItem *p_item[20];
        int col;

        // добавление новой строки в таблицу
        ui->tableWidget->insertRow (i);
        col = 0;

        for (col=0; col<20; col++)
        {
            if (false); // просто для удобства форматирования

            // столбец 0 - порядковый номер строки в таблице и индикатор цвета,
            //             которым будет выводиться график соответствующего образца
            else if (col == 0)
            {
                val = QString::number (i + 1);
//              val = QString::number (i + 1) + ": " + Obrazcy.at(i).DESCRIPTION;
//              val = QString::number (Obrazcy.at(i).OBRAZEC_NO);
                p_item[col] = new QTableWidgetItem (val);
                QColor backcolor = AutoColorForTrend ();
                QColor textcolor = ContrastTextColor (backcolor);
                p_item[col]->setBackground (QBrush(backcolor));
                p_item[col]->setForeground (QBrush(textcolor));
                ui->tableWidget->setItem (i, col, p_item[col]);
                ui->tableWidget->item(i, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 1 - чекбокс, показывающий, используется ли данный
            //             образец в расчёте значений
            else if (col == 1)
            {
                // Создаём виджет, который будет содержать в себе чекбокс
                QWidget * fic_checkbox_widget = new QWidget ();
                QLabel    *fic_label    = new QLabel    ();           // объявляем и инициализируем метку (для вывода изображения - галочки)
//              QCheckBox *fic_checkbox = new QCheckBox ();           // объявляем и инициализируем чекбокс
//              fic_checkbox->setEnabled (false);
                fic_label   ->setText    (" "  );
                QHBoxLayout *fic_layout_checkbox = new QHBoxLayout (fic_checkbox_widget); // создаём слой с привязкой к виджету
//              fic_layout_checkbox->addWidget (fic_checkbox);        // Устанавливаем чекбокс в слой
                fic_layout_checkbox->addWidget (fic_label   );        // Устанавливаем метку   в слой
                fic_layout_checkbox->setAlignment (Qt::AlignCenter);  // Отцентровываем чекбокс
                fic_layout_checkbox->setContentsMargins (0,0,0,0);    // Устанавливаем нулевые отступы

//              QObject :: connect (fic_checkbox, SIGNAL(clicked()), this, SLOT(SlotOnFiCChkBox()));

                // Устанавливаем чекбокс в соответствующую колонку
                ui->tableWidget->setCellWidget (i, col, fic_checkbox_widget);
                // При необходимости, устанавливаем чекбоксу нужные флаги
//              ui->tableWidget->item(i, col)->setFlags (Qt::NoItemFlags        |
//                                                       Qt::ItemIsSelectable   |
//                                                       Qt::ItemIsEditable     |
//                                                       Qt::ItemIsDragEnabled  |
//                                                       Qt::ItemIsDropEnabled  |
//                                                       Qt::ItemIsUserCheckable|
//                                                       Qt::ItemIsEnabled      |
//                                                       Qt::ItemIsAutoTristate |
//                                                       Qt::ItemIsTristate     |
//                                                       Qt::ItemNeverHasChildren|
//                                                       Qt::ItemIsUserTristate |
//                                                       Qt::NoItemFlags        );
            }

#ifdef __DELETED_FRAGMENT__
            // столбец 2 - чекбокс, показывающий, используется ли данный
            //             образец в расчёте значения E
            else if (col == 2)
            {
/*
                val = QString::number (0);
                p_item[col] = new QTableWidgetItem (val);
                ui->tableWidget->setItem (i, col, p_item[col]);
*/
                // Создаём виджет, который будет содержать в себе чекбокс
                QWidget   *e_checkbox_widget = new QWidget ();
                QCheckBox *e_checkbox = new QCheckBox ();           // объявляем и инициализируем чекбокс
                QLabel    *e_label    = new QLabel    ();           // объявляем и инициализируем метку (для вывода изображения - галочки)
                e_checkbox->setEnabled (false);
                e_label   ->setText    (" "  );
//              QLabel    *e_label    = new QLabel    ();           // объявляем и инициализируем текст
                QHBoxLayout *e_layout_checkbox = new QHBoxLayout (e_checkbox_widget); // создаём слой с привязкой к виджету
//              e_layout_checkbox->addWidget (e_checkbox);        // Устанавливаем чекбокс в слой
                e_layout_checkbox->addWidget (e_label   );        // Устанавливаем метку   в слой
//              e_layout_checkbox->addWidget (e_label   );        // Устанавливаем текст   в слой
                e_layout_checkbox->setAlignment (Qt::AlignCenter);  // Отцентровываем
                e_layout_checkbox->setContentsMargins (0,0,0,0);    // Устанавливаем нулевые отступы
//              e_label->setText ("E = ###");

//              QObject :: connect (e_checkbox, SIGNAL(clicked()), this, SLOT(SlotOnEChkBox()));

                // Устанавливаем виджет в соответствующую колонку
                ui->tableWidget->setCellWidget (i, col, e_checkbox_widget);
                // При необходимости, устанавливаем чекбоксу нужные флаги
//              ui->tableWidget->item(i, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);

/*
                p_item[col] = new QTableWidgetItem ("");
                p_item[col]->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
                ui->tableWidget->setItem (i, col, p_item[col]);
*/
            }
#endif /*__DELETED_FRAGMENT__*/

            // столбец 2 - краткое обозначение образца
            else if (col == 2)
            {
                val = QString::number (Obrazcy.at(i).OBRAZEC_NO) + ": " +
//                    "Ϭ3 = " + QString::number (ProcessDataForObrazcy.at(i).Sigma3) +
                      "    " + Obrazcy.at(i).DESCRIPTION;
                p_item[col] = new QTableWidgetItem (val);
                TDBTableRecordObrazec obr = Obrazcy.at(i);
                bool is_experiment_data = obr.CMPRS_IS_EXPERIMENT_DATA ();
//              if (Obrazcy.at(i).CMPRS_IS_EXPERIMENT_DATA)
                if (is_experiment_data)
                {
                    p_item[col]->setIcon (QIcon(":/PICS/experiment_data_5.png"));
                }
                else
                {
                    p_item[col]->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
                }
                ui->tableWidget->setItem (i, col, p_item[col]);
            }

            else break;

        } // end for col

    } // end for row

    // режимы произведения расчёта параметров отключены
    SetCalcModeNone ();

    // Для расчёта по новому ГОСТ 12248.4 требуется значение
    // вертикального напряжения от собственного веса грунта
    // (бытовое давление)
    // Этот параметр теперь (с 20.07.2021 г.) добавлен в перечень данных пробы (монолита).
    // Значение параметра будет использоваться в расчётах.
    // Однако, так как в предыдущих версиях программы этого параметра не было,
    // в базах данных пользователей будут встречаться монолиты, для которых
    // значение бытового давления не было задано. В этих случаях будет использоваться
    // упрощённая формула расчёта бытового давления, предложенная Д. Жмылёвым 29.06.2021 г.
    // P = ro * g * h,
    // где h - глубина взятия пробы, а плотность берём фиксированную == 2 г/см3 (2000.0 кг/м3)
    double natural_pressure_kpa = Proba.NATURAL_PRESSURE;
    if ((TVoidValueWork::HasValue(natural_pressure_kpa)) && (natural_pressure_kpa > 0.0))
    {
        SigmaZGravity_MPa = natural_pressure_kpa / 1000.0;    // сразу переводится в МПа
    }
    else
    {
        SigmaZGravity_MPa = Proba.DEEP * 2000.0 * 9.81 / 1000000.0;    // сразу переводится в МПа
    }
}
/*------------------------------------------------------------------*/
//void DialogProcessPrs3FCE :: GetProbaDataModel (QAbstractItemModel *pModel)
QAbstractItemModel * DialogProcessCmprs :: GetProbaDataModel ()
{
    return pProbaDataModel;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SetData (TDBTableProcess_Cmprs &argProcessData)
{
    ProcessData = argProcessData;
//  if (ProcessData == 0) return;

    // Проверка, есть ли в переданной обработке выбранный образец
    // если есть, то производится для него расчёт точек по интервалам
    IndexOfSelectedObrazec = -1;
    if (ProcessData.USED_EXP.ExpID >= 0)
    {
        // проход по всем образцам (экспериментам)
        for (int i=0; i<Obrazcy.count(); i++)
        {
            // простановка образцам галочек "использован при расчёте всех параметров"
            bool used_flag_all = false;

            int  obrazec_idx = Obrazcy.at(i).ID;

            // проверка, используется ли данный образец при расчёте всех параметров
            if (obrazec_idx == ProcessData.USED_EXP.ExpID) used_flag_all = true;
            // заполнение признака использования данного образца в расчёте Fi, C
            ProcessDataForObrazcy[i].UsedFlagAll = used_flag_all;

            if (used_flag_all) {IndexOfSelectedObrazec = i; break;}
        }

        NewCalcVal_e0   = ProcessData.Porist_e0;
        NewCalcVal_Beta = ProcessData.beta     ;

        // смотрим, нет ли в обработке данных по точкам расчёта
        // (ступеням напряжения)
        // если эти данные есть, то считываем их, находим для
        // них относительные и абсолютные деформации и записываем
        // в рабочие структуры
        QString property_name = TDBTableProcess_Cmprs::EXTRA_PROPERTY_ManuallySetIntervalPoints;
        bool is_points_data = ProcessData.ExtraPropertiesString.HasVal (property_name);
        if (is_points_data && (IndexOfSelectedObrazec >= 0))
        {
            // попытка считывания текущих данных по границам интервалов из БД
            ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Current.clear ();
            QString man_set_interval_points_str = ProcessData.ExtraPropertiesString.GetVal (property_name);
            if (!man_set_interval_points_str.isEmpty() &&
                 man_set_interval_points_str.size() > 0 )
            {
                QStringList s_list = man_set_interval_points_str.split (" ", QString::SkipEmptyParts);
                if (s_list.count() > 0)
                {
                    TOneIntervalBorderPoint point;
                    point.PointIdx = -1;
                    point.Pressure = 0.0;
                    ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Current.append (point);
                    for (int i=0; i<s_list.count(); i++)
                    {
                        double val = s_list.at(i).toDouble();
                        if (val < 1.0e-5) continue; // нулевые значения (если вдруг они окажутся) пропускаем
                        point.Pressure = val;
                        ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Current.append (point);
                    }

                    // Пересчёт значений в новых точках компрессионной кривой
                    {
                        TMathMethods *p_interpolation_epsylon;
                        TMathMethods *p_interpolation_delta_h;
                        p_interpolation_epsylon = new TMathMethods;
                        p_interpolation_delta_h = new TMathMethods;
                        // предварительная подготовка = формирование набора точек для расчёта сглаживающих кривых
                        int k = ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Original.count ();
                        double interpolation_pressure [k];
                        double interpolation_epsylon  [k];
                        double interpolation_delta_h  [k];
                        for (int j=0; j<k; j++)
                        {
                            interpolation_pressure [j] = ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Original[j].Pressure;
                            interpolation_epsylon  [j] = ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Original[j].Epsylon ;
                            interpolation_delta_h  [j] = ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Original[j].deltaH  ;
                        }
                        p_interpolation_epsylon->SetDataPointArray (interpolation_pressure, interpolation_epsylon, k);
                        p_interpolation_delta_h->SetDataPointArray (interpolation_pressure, interpolation_delta_h, k);

                        // собственно пересчёт epsylon и delta_h
                        int l = ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Current.count ();
                        for (int j=0; j<l; j++)
                        {
                            double pressure = ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Current.at(j).Pressure;
                            double epsylon;
                            double delta_h;

                            if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR)
                            {
                                epsylon = p_interpolation_epsylon->LinInt_CalcFunction (pressure);
                                delta_h = p_interpolation_delta_h->LinInt_CalcFunction (pressure);
                            }
                            else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA)
                            {
                                epsylon = p_interpolation_epsylon->PPA_CalcFunction (pressure);
                                delta_h = p_interpolation_delta_h->PPA_CalcFunction (pressure);
                            }
                            else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT)
                            {
                                p_interpolation_epsylon->SplInt_Recalc ();
                                p_interpolation_delta_h->SplInt_Recalc ();
                                epsylon = p_interpolation_epsylon->SplInt_CalcFunction (pressure);
                                delta_h = p_interpolation_delta_h->SplInt_CalcFunction (pressure);
                            }
                            else
                            {
                                epsylon = p_interpolation_epsylon->LinInt_CalcFunction (pressure);
                                delta_h = p_interpolation_delta_h->LinInt_CalcFunction (pressure);
                            }

                            ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Current[j].Epsylon = epsylon;
                            ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Current[j].deltaH  = delta_h;
                            ProcessDataForObrazcy[IndexOfSelectedObrazec].IntervalBorderPoints_Current[j].Epsylon = epsylon;
                        }

                    }

                    CopyCurrentIntervalBorderPointsToArrays (&(ProcessDataForObrazcy[IndexOfSelectedObrazec]));

                } // end of s_list.count() > 0
            }
        }


        CalcParamsForExperimentPoints ();
    }

    SlotShowProcessedData ();

    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: GetData (TDBTableProcess_Cmprs &argProcessData)
{
    argProcessData = ProcessData;
}
/*------------------------------------------------------------------*/
/*           метод для показа текущего состояния расчёта.           */
/* Это включает:                                                    */
/* - текущие значения параметров Fi, c и E, если они рассчитаны     */
/* - галочки в столбцах 1 и 2 таблицы напротив образцов, использу-  */
/*   емых в расчётах                                                */
/* - линии на странице показа графиков и построений, текущих рас-   */
/*   чётов                                                          */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SlotShowProcessedData ()
{   /*
VAR: */
    // данные для заполнения графиков диаграмм Кулона-Мора
    QVector <double> sigma;
    QVector <double> tau  ;

    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;
    double pressure_0 = 0.0, pressure_k = 0.0;
    double epsylon_0  = 0.0, epsylon_k  = 0.0;
    double delta_h_0  = 0.0, delta_h_k  = 0.0;
    double e_oed_0    = 0.0, e_oed_k    = 0.0;
    double k_porist_0 = 0.0, k_porist_k = 0.0;

    double e_oed_kas          = 0.0;    // EoedK
//  double e_oed_kas_p1_eps   = 0.0;    // CalcEoedKManual_Point1_Epsylon
//  double e_oed_kas_p2_eps   = 0.0;    // CalcEoedKManual_Point1_Sigma
//  double e_oed_kas_p1_sigma = 0.0;    // CalcEoedKManual_Point2_Epsylon
//  double e_oed_kas_p2_sigma = 0.0;    // CalcEoedKManual_Point2_Sigma
    double e_oed_sigma_zg     = 0.0;

    double src_pressure_0 = 0.0, src_pressure_k = 0.0;
    double src_epsylon_0  = 0.0, src_epsylon_k  = 0.0;
    double src_delta_h_0  = 0.0, src_delta_h_k  = 0.0;

    QString approx_type = QString ();

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

    bool used_flag_all;

    QCPGraph *gr_p_epsylon = 0;
    QCPGraph *gr_p_epsylon_smooth = 0;
    QCPGraph *gr_p_e_oed = 0;
    QCPGraph *gr_rep_p_epsylon = 0;
    QCPGraph *gr_rep_eoedk = 0;
    QCPGraph *gr_rep_eoedk_tangent = 0;

    QCPCurve *p_curve_rep_p_epsylon = 0;
    QCPCurve *p_curve_rep_p_e_oed = 0;
    QCPCurve *p_curve_rep_kporist_sigma = 0;
    QCPCurve *p_curve_rep_dh_sigma = 0;
    QCPCurve *p_curve_rep_experiment_src = 0;
    QCPCurve *p_curve_rep_experiment_src2= 0;
    QCPCurve *p_curve_rep_eoedk = 0;

    QVector <double> gr_scaled_data_sigma1  ;
    QVector <double> gr_scaled_data_sigma1_src;

    double for_gr_all_p_min = 0;
    double for_gr_rep_all_p_min = 0;
    double for_gr_all_p_max = 0;
    double for_gr_rep_all_p_max = 0;

    double  report_pressure_unit_coef = 1.0;
    QString report_pressure_unit_str  = "кПа";

    TMathMethods math_methods;
BEGIN:

//  Q_UNUSED (gr_rep_p_e_oed)
    Q_UNUSED (for_gr_all_p_min)
    Q_UNUSED (for_gr_rep_all_p_min)
    Q_UNUSED (for_gr_all_p_max)
    Q_UNUSED (for_gr_rep_all_p_max)

    if (Report_Plot_Format.Pressure_Unit_MPa)
    {
        report_pressure_unit_str  = "МПа";
        report_pressure_unit_coef = 0.001;
    }

    // отображение рассчитанных значений
    ShowValOnLabel (ui->lblValBeta    , ProcessData.beta     ); // ui->spnBeta    ->setValue (ProcessData.beta     );
    ShowValOnLabel (ui->lblValPoristE0, ProcessData.Porist_e0); // ui->spnPoristE0->setValue (ProcessData.Porist_e0);

    ShowValOnLabel (ui->lblValPi_1    , ProcessData.Pi_1     ); // ui->spnPi_1    ->setValue (ProcessData.Pi_1     );
    ShowValOnLabel (ui->lblValPi      , ProcessData.Pi       ); // ui->spnPi      ->setValue (ProcessData.Pi       );

    ShowValOnLabel (ui->lblValEoed    , ProcessData.Eoed     ); // ui->spnEoed    ->setValue (ProcessData.Eoed     );
    ShowValOnLabel (ui->lblValM0      , ProcessData.m0       ); // ui->spnM0      ->setValue (ProcessData.m0       );
    ShowValOnLabel (ui->lblValEk      , ProcessData.Ek       ); // ui->spnEk      ->setValue (ProcessData.Ek       );

    ShowValOnLabel (ui->lblValPref    , ProcessData.Pref     ); // ui->spnPref    ->setValue (ProcessData.Pref     );
    ShowValOnLabel (ui->lblValEoed_ref, ProcessData.Eoed_ref ); // ui->spnEoed_ref->setValue (ProcessData.Eoed_ref );
    ShowValOnLabel (ui->lblValM       , ProcessData.m        ); // ui->spnM       ->setValue (ProcessData.m        );

    e_oed_kas = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK);
    ShowValOnLabel (ui->lblValEoedK   , e_oed_kas            ); // ui->spnEoed    ->setValue (ProcessData.EoedK    );

    e_oed_sigma_zg = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_SigmaZG);
    ShowValOnLabel (ui->lblValSigmaZG , e_oed_sigma_zg       ); // ui->lblValSigmaZG->setValue (ProcessData.EoedK_SigmaZG);

    // первоначально очищаем графики
    ui->pltEpsylonEoed                ->clearGraphs ();
    ui->pltReport_EpsylonEoed         ->clearGraphs ();
    ui->pltReport_EpsylonEoed         ->clearGraphs ();
    ui->pltReport_KPoristSigma        ->clearGraphs ();
    ui->pltReport_dHSigma             ->clearGraphs ();
    ui->pltReport_ExperimentSourceData->clearGraphs ();
    ui->pltReport_EoedK               ->clearGraphs ();

    ui->pltEpsylonEoed                ->clearPlottables ();
    ui->pltReport_EpsylonEoed         ->clearPlottables ();
    ui->pltReport_EpsylonEoed         ->clearPlottables ();
    ui->pltReport_KPoristSigma        ->clearPlottables ();

    ui->pltReport_dHSigma             ->clearPlottables ();
    ui->pltReport_ExperimentSourceData->clearPlottables ();
    ui->pltReport_EoedK               ->clearPlottables ();


    for (int i=0; (i<Obrazcy.count()) && (i<UsingForCalc.count()); i++) {UsingForCalc[i] = false;}

    // проход по всем образцам (экспериментам)
    for (int i=0; i<Obrazcy.count(); i++)
    {
        QColor trend_color = QColor ();

        // простановка образцам галочек "использован при расчёте параметров"
        used_flag_all = false;

        int  obrazec_idx = Obrazcy.at(i).ID;

        // проверка, используется ли данный образец при расчёте всех параметров
        if      (obrazec_idx == ProcessData.USED_EXP.ExpID) used_flag_all = true;
        // Считывание цвета отображения данных образца на графике
        if      (obrazec_idx == ProcessData.USED_EXP.ExpID) trend_color = ProcessData.USED_EXP.TrendColor;
        // заполнение признака использования данного образца в расчёте
        ProcessDataForObrazcy[i].UsedFlagAll = used_flag_all;
        // Отображения на чекбоксе признака использования в расчёте
        QWidget *used_flag_item = ui->tableWidget->cellWidget (i, 1);
        if (!used_flag_item) continue;
        QLabel *used_flag_label = qobject_cast <QLabel*> (used_flag_item->layout()->itemAt(0)->widget());
        if (!used_flag_label) continue;
        used_flag_label->setText (used_flag_all ? "YES" : " - ");
        used_flag_label->setPixmap (used_flag_all ? QPixmap(":/PICS/Ok_2.png").scaled(QSize(25,25)) : QPixmap(":/PICS/void_02_m.png").scaled(QSize(25,25)));

        if ((!used_flag_all)) continue;

        // если есть данные о цвете вывода графика, устанавливаем этот цвет соответствующей ячейке в таблице
        if (trend_color.isValid ()) ui->tableWidget->item (i, 0)->setBackgroundColor (trend_color);

        // масштабирование данных графиков, попадающих в отчёт в соответствии c имеющимися настройками
        gr_scaled_data_sigma1    .clear ();
        for (int j=0; j<ProcessDataForObrazcy.at(i).Pressure    .count(); j++) gr_scaled_data_sigma1    .append (ProcessDataForObrazcy.at(i).Pressure    [j] * report_pressure_unit_coef);
        gr_scaled_data_sigma1_src.clear ();
        for (int j=0; j<ProcessDataForObrazcy.at(i).Src_Pressure.count(); j++) gr_scaled_data_sigma1_src.append (ProcessDataForObrazcy.at(i).Src_Pressure[j] * report_pressure_unit_coef);

        // создание графиков диаграмм

        {    // предварительная подготовка = формирование набора точек для расчёта сглаживающих кривых
        int n = (ProcessDataForObrazcy.at(i).Pressure.count() <= ProcessDataForObrazcy.at(i).Epsylon.count()) ? ProcessDataForObrazcy.at(i).Pressure.count() : ProcessDataForObrazcy.at(i).Epsylon.count();
        double smooth_pressure [n];
        double smooth_epsylon  [n];
        for (int j=0; j<n; j++)
        {
            smooth_pressure [j] = ProcessDataForObrazcy.at(i).Pressure [j];
            smooth_epsylon  [j] = ProcessDataForObrazcy.at(i).Epsylon  [j];
            math_methods.SetDataPointArray (smooth_pressure, smooth_epsylon , n);
        }
        }

        if (used_flag_all)
        {
            // отрисовка графика отображения компрессионной кривой текущего расчёта
            // (отображение графика выполняется разными способами в зависимости от
            // выбранного типа сглаживания данных)
            gr_p_epsylon = ui->pltEpsylonEoed->addGraph ();
            gr_p_epsylon->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).Epsylon);

            /*QString*/ approx_type = ProcessData.ExtraPropertiesString.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_ApproxType);
            if (approx_type == PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR)
            {
                gr_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                gr_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
                gr_p_epsylon_smooth = ui->pltEpsylonEoed->addGraph ();
                gr_p_epsylon_smooth->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).Epsylon);
            }
            else if (approx_type == PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA)
            {
                gr_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                gr_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
                {
                double x0, xk;
                QVector <double> x, y;
                x0 = 0.0;
                xk = ProcessDataForObrazcy[i].PressureMax;
                for (int i=0; i<100; i++)
                {
                    double x_cur, y_cur;
                    x_cur = x0 + (xk-x0) / 100.0 * i;
                    y_cur = math_methods.PPA_CalcFunction (x_cur);    // Кусочно-полиномиальная аппроксимация
                    x.append (x_cur);
                    y.append (y_cur);
                }
                gr_p_epsylon_smooth = ui->pltEpsylonEoed->addGraph ();
                gr_p_epsylon_smooth->setData (x, y);
                }
            }
            else if (approx_type == PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT)
            {
                gr_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                gr_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
                {
                math_methods.SplInt_Recalc ();
                double x0, xk;
                QVector <double> x, y;
                x0 = 0.0;
                xk = ProcessDataForObrazcy[i].PressureMax;
                for (int i=0; i<100; i++)
                {
                    double x_cur, y_cur;
                    x_cur = x0 + (xk-x0) / 100.0 * i;
                    y_cur = math_methods.SplInt_CalcFunction (x_cur);    // Кусочно-полиномиальная аппроксимация
                    x.append (x_cur);
                    y.append (y_cur);
                }
                gr_p_epsylon_smooth = ui->pltEpsylonEoed->addGraph ();
                gr_p_epsylon_smooth->setData (x, y);
                }
            }
            else
            {
                gr_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                gr_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
                gr_p_epsylon_smooth = ui->pltEpsylonEoed->addGraph ();
                gr_p_epsylon_smooth->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).Epsylon);
            }

            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                p_curve_rep_p_epsylon = new QCPCurve (ui->pltReport_EpsylonEoed->xAxis, ui->pltReport_EpsylonEoed->yAxis);
                ui->pltReport_EpsylonEoed->addPlottable (p_curve_rep_p_epsylon);
                p_curve_rep_p_epsylon->clearData ();
                p_curve_rep_p_epsylon->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                p_curve_rep_p_epsylon->setName ("ε - отн. деформ.");

                gr_rep_p_epsylon = ui->pltReport_EpsylonEoed->addGraph ();
                gr_rep_p_epsylon->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                gr_rep_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                gr_rep_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

                ui->pltReport_EpsylonEoed->yAxis ->setRangeReversed (false);
                ui->pltReport_EpsylonEoed->xAxis ->setVisible (true );
                ui->pltReport_EpsylonEoed->xAxis2->setVisible (false);

                // совмещённый график компрессионной кривой и исходных данных
                p_curve_rep_experiment_src = new QCPCurve (ui->pltReport_ExperimentSourceData->xAxis, ui->pltReport_ExperimentSourceData->yAxis);
                ui->pltReport_ExperimentSourceData->addPlottable (p_curve_rep_experiment_src);
                p_curve_rep_experiment_src->clearData ();
                p_curve_rep_experiment_src->setData (gr_scaled_data_sigma1_src, ProcessDataForObrazcy.at(i).Src_Epsylon);
                p_curve_rep_experiment_src->setName ("ε - отн. деформ.");

                p_curve_rep_experiment_src2 = new QCPCurve (ui->pltReport_ExperimentSourceData->xAxis, ui->pltReport_ExperimentSourceData->yAxis);
                ui->pltReport_ExperimentSourceData->addPlottable (p_curve_rep_experiment_src2);
                p_curve_rep_experiment_src2->clearData ();
                p_curve_rep_experiment_src2->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                p_curve_rep_experiment_src2->setName ("компрессионная кривая");

                ui->pltReport_ExperimentSourceData->yAxis ->setRangeReversed (false);
                ui->pltReport_ExperimentSourceData->xAxis ->setVisible (true );
                ui->pltReport_ExperimentSourceData->xAxis2->setVisible (false);

                // график расчёта EoedK
                p_curve_rep_eoedk = new QCPCurve (ui->pltReport_EoedK->xAxis, ui->pltReport_EoedK->yAxis);
                ui->pltReport_EoedK->addPlottable (p_curve_rep_eoedk);
                p_curve_rep_eoedk->clearData ();
                p_curve_rep_eoedk->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                p_curve_rep_eoedk->setName ("ε - отн. деформ.");

                gr_rep_eoedk = ui->pltReport_EoedK->addGraph ();
                gr_rep_eoedk->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                gr_rep_eoedk->setLineStyle (QCPGraph::lsNone);    // убираем линии
                gr_rep_eoedk->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

                ui->pltReport_EoedK->yAxis ->setRangeReversed (false);
                ui->pltReport_EoedK->xAxis ->setVisible (true );
                ui->pltReport_EoedK->xAxis2->setVisible (false);
            }
            else
            {
                p_curve_rep_p_epsylon = new QCPCurve (ui->pltReport_EpsylonEoed->xAxis2, ui->pltReport_EpsylonEoed->yAxis);
                ui->pltReport_EpsylonEoed->addPlottable (p_curve_rep_p_epsylon);
                p_curve_rep_p_epsylon->clearData ();
                p_curve_rep_p_epsylon->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                p_curve_rep_p_epsylon->setName ("ε - отн. деформ.");

                gr_rep_p_epsylon = ui->pltReport_EpsylonEoed->addGraph ();
                gr_rep_p_epsylon->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                gr_rep_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                gr_rep_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

                ui->pltReport_EpsylonEoed->yAxis ->setRangeReversed (true);
                ui->pltReport_EpsylonEoed->xAxis ->setVisible (false);
                ui->pltReport_EpsylonEoed->xAxis2->setVisible (true );

                // совмещённый график компрессионной кривой и исходных данных
                p_curve_rep_experiment_src = new QCPCurve (ui->pltReport_ExperimentSourceData->xAxis2, ui->pltReport_ExperimentSourceData->yAxis);
                ui->pltReport_ExperimentSourceData->addPlottable (p_curve_rep_experiment_src);
                p_curve_rep_experiment_src->clearData ();
                p_curve_rep_experiment_src->setData (gr_scaled_data_sigma1_src, ProcessDataForObrazcy.at(i).Src_Epsylon);
                p_curve_rep_experiment_src->setName ("ε - отн. деформ.");

                p_curve_rep_experiment_src2 = new QCPCurve (ui->pltReport_ExperimentSourceData->xAxis2, ui->pltReport_ExperimentSourceData->yAxis);
                ui->pltReport_ExperimentSourceData->addPlottable (p_curve_rep_experiment_src2);
                p_curve_rep_experiment_src2->clearData ();
                p_curve_rep_experiment_src2->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                p_curve_rep_experiment_src2->setName ("компрессионная кривая");

                ui->pltReport_ExperimentSourceData->yAxis ->setRangeReversed (true);
                ui->pltReport_ExperimentSourceData->xAxis ->setVisible (false);
                ui->pltReport_ExperimentSourceData->xAxis2->setVisible (true );

                // график расчёта EoedK
                p_curve_rep_eoedk = new QCPCurve (ui->pltReport_EoedK->xAxis2, ui->pltReport_EoedK->yAxis);
                ui->pltReport_EoedK->addPlottable (p_curve_rep_eoedk);
                p_curve_rep_eoedk->clearData ();
                p_curve_rep_eoedk->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                p_curve_rep_eoedk->setName ("ε - отн. деформ.");

                gr_rep_eoedk = ui->pltReport_EoedK->addGraph (ui->pltReport_EoedK->xAxis2, ui->pltReport_EoedK->yAxis);
                gr_rep_eoedk->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                gr_rep_eoedk->setLineStyle (QCPGraph::lsNone);    // убираем линии
                gr_rep_eoedk->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

                ui->pltReport_EoedK->yAxis ->setRangeReversed (true);
                ui->pltReport_EoedK->xAxis ->setVisible (false);
                ui->pltReport_EoedK->xAxis2->setVisible (true );
            }
            ui->pltEpsylonEoed->replot ();

            p_curve_rep_kporist_sigma = new QCPCurve (ui->pltReport_KPoristSigma->xAxis2, ui->pltReport_KPoristSigma->yAxis);
            ui->pltReport_KPoristSigma->addPlottable (p_curve_rep_kporist_sigma);
            p_curve_rep_kporist_sigma->clearData ();
            p_curve_rep_kporist_sigma->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).KPorist);
            p_curve_rep_kporist_sigma->setName ("e - коэф. порист.");

            p_curve_rep_dh_sigma = new QCPCurve (ui->pltReport_dHSigma->xAxis2, ui->pltReport_dHSigma->yAxis);
            ui->pltReport_dHSigma->addPlottable (p_curve_rep_dh_sigma);
            p_curve_rep_dh_sigma->clearData ();
            p_curve_rep_dh_sigma->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).deltaH);
            p_curve_rep_dh_sigma->setName ("h образца");
/*
            p_curve_rep_experiment_src = new QCPCurve (ui->pltReport_ExperimentSourceData->xAxis2, ui->pltReport_ExperimentSourceData->yAxis);
            ui->pltReport_ExperimentSourceData->addPlottable (p_curve_rep_experiment_src);
            p_curve_rep_experiment_src->clearData ();
            p_curve_rep_experiment_src->setData (gr_scaled_data_sigma1_src, ProcessDataForObrazcy.at(i).Src_Epsylon);
            p_curve_rep_experiment_src->setName ("ε - отн. деформ.");
*/
            QVector <double> e_oed_x;
            QVector <double> e_oed_y;
            int n = ProcessDataForObrazcy.at(i).Pressure.count ();
            if (ProcessDataForObrazcy.at(i).Eoed.count() < n) n = ProcessDataForObrazcy.at(i).Eoed.count ();
            for (int j=1; j<n; j++)
            {
                double x_1 = ProcessDataForObrazcy.at(i).Pressure.at(j-1);
                double x   = ProcessDataForObrazcy.at(i).Pressure.at(j  );
                double y_1 = ProcessDataForObrazcy.at(i).Eoed    .at(j-1);
                double y   = ProcessDataForObrazcy.at(i).Eoed    .at(j  );
                if (x_1 >= x) continue;

                Q_UNUSED (y_1)

                e_oed_x.append (x);
                e_oed_y.append (y);
            }
        }

        // уточнение границ графика диаграммы Напряжение-Деформация
        if (used_flag_all)
        {
            if (ProcessDataForObrazcy.at(i).PressureMax > pressure_k) pressure_k = ProcessDataForObrazcy.at(i).PressureMax;
            if (ProcessDataForObrazcy.at(i).EoedMax     > e_oed_k   ) e_oed_k    = ProcessDataForObrazcy.at(i).EoedMax    ;
            if (ProcessDataForObrazcy.at(i).EpsylonMax  > epsylon_k ) epsylon_k  = ProcessDataForObrazcy.at(i).EpsylonMax ;
            if (ProcessDataForObrazcy.at(i).KPoristMax  > k_porist_k) k_porist_k = ProcessDataForObrazcy.at(i).KPoristMax ;
            if (ProcessDataForObrazcy.at(i).deltaHMax   > delta_h_k ) delta_h_k  = ProcessDataForObrazcy.at(i).deltaHMax  ;
            if (ProcessDataForObrazcy.at(i).Src_PressureMax > src_pressure_k) src_pressure_k = ProcessDataForObrazcy.at(i).Src_PressureMax;
            if (ProcessDataForObrazcy.at(i).Src_EpsylonMax  > src_epsylon_k ) src_epsylon_k  = ProcessDataForObrazcy.at(i).Src_EpsylonMax ;
            if (ProcessDataForObrazcy.at(i).Src_deltaHMax   > src_delta_h_k ) src_delta_h_k  = ProcessDataForObrazcy.at(i).Src_deltaHMax  ;
        }

        // установка цвета графикам текущего эксперимента на диаграммах
        QPen   pen (QBrush(), 2);
        QColor color = ui->tableWidget->item (i, 0)->backgroundColor ();
        pen.setColor (color);
        if (used_flag_all && (gr_p_epsylon               != 0)) gr_p_epsylon              ->setPen (pen);
        if (used_flag_all && (gr_p_epsylon_smooth        != 0)) gr_p_epsylon_smooth       ->setPen (pen);
        if (used_flag_all && (gr_p_e_oed                 != 0)) gr_p_e_oed                ->setPen (pen);
        if (used_flag_all && (gr_rep_p_epsylon           != 0)) gr_rep_p_epsylon          ->setPen (pen);
//      if (used_flag_all && (gr_rep_p_epsylon           != 0)) gr_rep_p_epsylon          ->setPen (pen);
//      if (used_flag_all && (gr_rep_kporist_sigma       != 0)) gr_rep_kporist_sigma      ->setPen (pen);
        if (used_flag_all && (p_curve_rep_p_epsylon      != 0)) p_curve_rep_p_epsylon     ->setPen (pen);
        if (used_flag_all && (p_curve_rep_p_epsylon      != 0)) p_curve_rep_p_epsylon     ->setPen (pen);
        if (used_flag_all && (p_curve_rep_kporist_sigma  != 0)) p_curve_rep_kporist_sigma ->setPen (pen);
        if (used_flag_all && (p_curve_rep_dh_sigma       != 0)) p_curve_rep_dh_sigma      ->setPen (pen);
        if (used_flag_all && (p_curve_rep_experiment_src != 0)) p_curve_rep_experiment_src->setPen (pen);
        if (used_flag_all && (p_curve_rep_eoedk          != 0)) p_curve_rep_eoedk         ->setPen (pen);
        if (used_flag_all && (gr_rep_eoedk               != 0)) gr_rep_eoedk              ->setPen (pen);

        //контрастный цвет для вывода компрессионной кривой поверх графика исходных данных
        if      ((color.blue() + color.red  ()) < color.green()) pen.setColor (Qt::red  );
        else if ((color.blue() + color.green()) < color.red  ()) pen.setColor (Qt::green);
        else if ((color.red () + color.green()) < color.blue ()) pen.setColor (Qt::red  );
        else                                               pen.setColor (Qt::green);
        if (used_flag_all && (p_curve_rep_experiment_src2 != 0)) p_curve_rep_experiment_src2->setPen (pen);

        if (UsingForCalc.count() < (i-1)) UsingForCalc.append (used_flag_all);
        else                              UsingForCalc[i] = used_flag_all;

    } // конец цикла по всем выбранным экспериментам

    ui->pltEpsylonEoed->xAxis ->setRange (pressure_0, (pressure_k*1.5));
    ui->pltEpsylonEoed->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));
    ui->pltEpsylonEoed->yAxis2->setRange (e_oed_0   , (e_oed_k   *1.5));
    ui->pltEpsylonEoed->replot ();

    if (!Report_Plot_Format.EpsylonDirection_Down)
    {
        ui->pltReport_EpsylonEoed->xAxis ->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_EpsylonEoed->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));
        ui->pltReport_EpsylonEoed->yAxis2->setRange (e_oed_0   , (e_oed_k   *1.5));

        ui->pltReport_EpsylonEoed->xAxis ->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonEoed->xAxis2->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonEoed->yAxis ->setLabel (".    Отн. деформация ε    .");


        ui->pltReport_ExperimentSourceData->xAxis ->setRange ((src_pressure_0 * report_pressure_unit_coef), (src_pressure_k * report_pressure_unit_coef*1.1));
        ui->pltReport_ExperimentSourceData->xAxis2->setRange ((src_pressure_0 * report_pressure_unit_coef), (src_pressure_k * report_pressure_unit_coef*1.1));
        ui->pltReport_ExperimentSourceData->yAxis ->setRange (src_epsylon_0 , (src_epsylon_k *1.1));

        ui->pltReport_ExperimentSourceData->xAxis ->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_ExperimentSourceData->xAxis2->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_ExperimentSourceData->yAxis ->setLabel ("    Отн. деформация ε    .");


        ui->pltReport_EoedK->xAxis ->setRange ((src_pressure_0 * report_pressure_unit_coef), (src_pressure_k * report_pressure_unit_coef*1.1));
        ui->pltReport_EoedK->xAxis2->setRange ((src_pressure_0 * report_pressure_unit_coef), (src_pressure_k * report_pressure_unit_coef*1.1));
        ui->pltReport_EoedK->yAxis ->setRange (src_epsylon_0 , (src_epsylon_k *1.1));

        ui->pltReport_EoedK->xAxis ->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EoedK->xAxis2->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EoedK->yAxis ->setLabel ("    Отн. деформация ε    .");
    }
    else
    {
        ui->pltReport_EpsylonEoed->xAxis ->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_EpsylonEoed->xAxis2->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_EpsylonEoed->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));
        ui->pltReport_EpsylonEoed->yAxis2->setRange (e_oed_0   , (e_oed_k   *1.5));

        ui->pltReport_EpsylonEoed->xAxis ->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonEoed->xAxis2->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonEoed->yAxis ->setLabel (".    Отн. деформация ε    .");


        ui->pltReport_ExperimentSourceData->xAxis ->setRange ((src_pressure_0 * report_pressure_unit_coef), (src_pressure_k * report_pressure_unit_coef*1.1));
        ui->pltReport_ExperimentSourceData->xAxis2->setRange ((src_pressure_0 * report_pressure_unit_coef), (src_pressure_k * report_pressure_unit_coef*1.1));
        ui->pltReport_ExperimentSourceData->yAxis ->setRange (src_epsylon_0 , (src_epsylon_k *1.1));

        ui->pltReport_ExperimentSourceData->xAxis ->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_ExperimentSourceData->xAxis2->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_ExperimentSourceData->yAxis ->setLabel ("    Отн. деформация ε    .");


        ui->pltReport_EoedK->xAxis ->setRange ((src_pressure_0 * report_pressure_unit_coef), (src_pressure_k * report_pressure_unit_coef*1.1));
        ui->pltReport_EoedK->xAxis2->setRange ((src_pressure_0 * report_pressure_unit_coef), (src_pressure_k * report_pressure_unit_coef*1.1));
        ui->pltReport_EoedK->yAxis ->setRange (src_epsylon_0 , (src_epsylon_k *1.1));

        ui->pltReport_EoedK->xAxis ->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EoedK->xAxis2->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EoedK->yAxis ->setLabel ("    Отн. деформация ε    .");
    }
    ui->pltReport_EpsylonEoed->replot ();
    ui->pltReport_ExperimentSourceData->replot ();
    ui->pltReport_EoedK->replot ();
/*
    if (ui->pltReport_EpsylonEoed->graphCount () > 0)
    {
        double x_range_min = pressure_0;
        // чтобы график был более наглядным, логарифмическая шкала начинается
        // не с 0, а с первой значимой степени 10-ки
        double p_min = ui->pltReport_EpsylonEoed->graph(0)->data()->firstKey();
        if (p_min >   1.0) x_range_min =   1.0;
        if (p_min >  10.0) x_range_min =  10.0;
        if (p_min > 100.0) x_range_min = 100.0;
        ui->pltReport_KPoristSigma->xAxis2->setRange (x_range_min, (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_KPoristSigma->yAxis ->setRange (k_porist_0 , (k_porist_k *1.5));
//      ui->pltReport_KPoristSigma->yAxis ->setRange (e_oed_0    , (e_oed_k   *1.5));
        ui->pltReport_KPoristSigma->replot ();
    }
*/
    if (gr_scaled_data_sigma1.count() > 0)
    {
        double x_range_min = pressure_0;
        // чтобы график был более наглядным, логарифмическая шкала начинается
        // не с 0, а с первой значимой степени 10-ки
        double p_min = gr_scaled_data_sigma1.at (0);
        for (int j=1; j<gr_scaled_data_sigma1.count(); j++) if (gr_scaled_data_sigma1.at(j) < p_min) p_min = gr_scaled_data_sigma1.at (j);
        if (p_min >   1.0) x_range_min =   1.0;
        if (p_min >  10.0) x_range_min =  10.0;
        if (p_min > 100.0) x_range_min = 100.0;
        ui->pltReport_KPoristSigma->xAxis2->setRange (x_range_min, (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_KPoristSigma->yAxis ->setRange (k_porist_0 , (k_porist_k *1.5));
        ui->pltReport_KPoristSigma->xAxis2->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_KPoristSigma->replot ();
    }

    ui->pltReport_dHSigma->xAxis ->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
    ui->pltReport_dHSigma->xAxis2->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
    ui->pltReport_dHSigma->yAxis ->setRange (delta_h_0 , (delta_h_k *1.5));

    ui->pltReport_dHSigma->xAxis ->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
    ui->pltReport_dHSigma->xAxis2->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
    ui->pltReport_dHSigma->yAxis ->setLabel (".    Высота образца (деформация), мм    .");
    ui->pltReport_dHSigma->replot ();
/*
    ui->pltReport_ExperimentSourceData->xAxis ->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
    ui->pltReport_ExperimentSourceData->xAxis2->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
    ui->pltReport_ExperimentSourceData->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));

    ui->pltReport_ExperimentSourceData->xAxis ->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
    ui->pltReport_ExperimentSourceData->xAxis2->setLabel (QString(". Вертикальное давление P, ") + report_pressure_unit_str + QString(" ."));
    ui->pltReport_ExperimentSourceData->yAxis ->setLabel ("    Отн. деформация ε    .");
    ui->pltReport_ExperimentSourceData->replot ();
*/

    /* отрисовка EoedK и соответствующих построений на диаграмме */
    /* Напряжение - Деформация                                   */
//  if (count_e >= 1)
/*
 * !!!ATT!!! 23.09.2021 г.
 *           Сделать этот фрагмент работоспособным!
 *           Это нужно чтобы на графике отображения
 *           текущей обработки была покеазана
 *           касательная (используемая при расчёте
 *           EoedK)
 *
    {
        {
//          double k_a = -ProcessData.Get_Old_E_E50 () * 1000.0;
            double k_a = ProcessData.Get_EoedK () * 1000.0 * report_pressure_unit_coef;
            double k_b = 0.0;
            if (!FlagCalcEoedKCoefB_IsUnknown) k_b = CalcEoedKCoefB * report_pressure_unit_coef;
            double epsylon_min = ui->pltEpsylonEoed->yAxis->range ().lower;
            double epsylon_max = ui->pltEpsylonEoed->yAxis->range ().upper / 1.5;
            if (Report_Plot_Format.EpsylonDirection_Down)
            {
                epsylon_min = ui->pltEpsylonEoed->yAxis->range ().lower;
                epsylon_max = ui->pltEpsylonEoed->yAxis->range ().upper / 1.5;
            }
            QVector <double> e_tangent_x;
            QVector <double> e_tangent_y;
            int j_max = 20;
            double d_epsylon = (epsylon_max - epsylon_min) / j_max;
            for (int j=0; j<j_max; j++)
            {
                double curr_epsylon1 = epsylon_min + d_epsylon * j;
                double curr_sigma1   = curr_epsylon1 * k_a + k_b;
                e_tangent_x.append (curr_epsylon1);
                e_tangent_y.append (curr_sigma1  );
            }
            if (GraphETangent  ) ui->pltSigmaEpsylon_0->removeGraph (GraphETangent  );
//          GraphETangent   = ui->pltSigmaEpsylon_0->addGraph ();
//          GraphETangent  ->setData (e_tangent_x, e_tangent_y);
            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                GraphETangent   = ui->pltEpsylonEoed->addGraph (ui->pltEpsylonEoed->xAxis, ui->pltEpsylonEoed->yAxis);
                GraphETangent  ->setData (e_tangent_x, e_tangent_y);
            }
            else
            {
                GraphETangent   = ui->pltEpsylonEoed->addGraph (ui->pltEpsylonEoed->xAxis2, ui->pltEpsylonEoed->yAxis);
                GraphETangent  ->setData (e_tangent_y, e_tangent_x);
            }

            GraphETangent  ->setPen (QColor(Qt::darkRed));

            ui->pltEpsylonEoed->replot ();
        }

    }
*/
/*
    e_oed_kas_p1_eps   = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P1_Epsylon);
    e_oed_kas_p2_eps   = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P2_Epsylon);
    e_oed_kas_p1_sigma = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P1_Sigma  );
    e_oed_kas_p2_sigma = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P2_Sigma  );
*/
/*  !!!ATT!!! Отображение касательной к компрессионной кривой на графике
 *            показа текущего расчёта решено не делать. Но в будущем,
 *            возможно, будет решено снова сделать это отображение

    if (
        TVoidValueWork::HasValue (e_oed_kas_p1_eps  ) &&
        TVoidValueWork::HasValue (e_oed_kas_p2_eps  ) &&
        TVoidValueWork::HasValue (e_oed_kas_p1_sigma) &&
        TVoidValueWork::HasValue (e_oed_kas_p2_sigma) &&
        ((e_oed_kas_p2_sigma - e_oed_kas_p1_sigma) > 1.0e-7)
        )
    {
        double k_a = (e_oed_kas_p2_eps   - e_oed_kas_p1_eps  ) /
                     (e_oed_kas_p2_sigma - e_oed_kas_p1_sigma) ;
        double k_b = e_oed_kas_p1_eps;
        double sigma_min   = ui->pltEpsylonEoed->xAxis->range ().lower;
        double sigma_max   = ui->pltEpsylonEoed->xAxis->range ().upper;
        double epsylon_min = ui->pltEpsylonEoed->yAxis->range ().lower;
        double epsylon_max = ui->pltEpsylonEoed->yAxis->range ().upper;
        QVector <double> e_tangent_x;
        QVector <double> e_tangent_y;
        int j_max = 20;
        double d_sigma = (sigma_max - sigma_min) / j_max;
        for (int j=0; j<j_max; j++)
        {
            double curr_sigma   = sigma_min + d_sigma * j;
            double curr_epsylon = curr_sigma * k_a + k_b;
            if (curr_epsylon < epsylon_min) continue;
            if (curr_epsylon > epsylon_max) continue;
            e_tangent_x.append (curr_sigma  );
            e_tangent_y.append (curr_epsylon);
        }
//      GraphEoedK = ui->pltEpsylonEoed->addGraph (ui->pltEpsylonEoed->xAxis, ui->pltEpsylonEoed->yAxis);
//      GraphEoedK->setData (e_tangent_x, e_tangent_y);
        QCPGraph *gr_tangent = ui->pltEpsylonEoed->addGraph (ui->pltEpsylonEoed->xAxis, ui->pltEpsylonEoed->yAxis);
        gr_tangent->setData (e_tangent_x, e_tangent_y);

        ui->pltEpsylonEoed->replot ();
    }
*/
    ShowEoedKAuxLinesInReportPlot ();

    ui->pltEpsylonEoed->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
    // включение/скрытие легенды в зависимости от выбранных настроек отчёта
    if (Report_Plot_Format.Legend)
    {
        // Включаем Легенду графика (вариант без оттаивания)
        ui->pltReport_EpsylonEoed         ->legend->setVisible (true );
        ui->pltReport_KPoristSigma        ->legend->setVisible (true );
        ui->pltReport_dHSigma             ->legend->setVisible (true );
        ui->pltReport_ExperimentSourceData->legend->setVisible (true );
        ui->pltReport_EoedK               ->legend->setVisible (true );

        // Устанавливаем Легенду в нужный угол графика
        Qt::Alignment align;
        switch (Report_Plot_Format.LegendPos)
        {
            case reppltlegendposUpLeft   : align = Qt::AlignLeft |Qt::AlignTop   ;    break;
            case reppltlegendposUpRight  : align = Qt::AlignRight|Qt::AlignTop   ;    break;
            case reppltlegendposDownLeft : align = Qt::AlignLeft |Qt::AlignBottom;    break;
            case reppltlegendposDownRight: align = Qt::AlignRight|Qt::AlignBottom;    break;
            default                      : align = Qt::AlignLeft |Qt::AlignTop   ;    break;
        }
        ui->pltReport_EpsylonEoed         ->axisRect()->insetLayout()->setInsetAlignment(0, align);
        ui->pltReport_KPoristSigma        ->axisRect()->insetLayout()->setInsetAlignment(0, align);
        ui->pltReport_dHSigma             ->axisRect()->insetLayout()->setInsetAlignment(0, align);
        ui->pltReport_ExperimentSourceData->axisRect()->insetLayout()->setInsetAlignment(0, align);
        ui->pltReport_EoedK               ->axisRect()->insetLayout()->setInsetAlignment(0, align);

        ui->pltReport_EpsylonEoed         ->replot ();
        ui->pltReport_KPoristSigma        ->replot ();
        ui->pltReport_dHSigma             ->replot ();
        ui->pltReport_ExperimentSourceData->replot ();
        ui->pltReport_EoedK               ->replot ();
    }
    else
    {
        ui->pltReport_EpsylonEoed         ->legend->setVisible (false);
        ui->pltReport_KPoristSigma        ->legend->setVisible (false);
        ui->pltReport_dHSigma             ->legend->setVisible (false);
        ui->pltReport_ExperimentSourceData->legend->setVisible (false);
        ui->pltReport_EoedK               ->legend->setVisible (false);

        ui->pltReport_EpsylonEoed         ->replot ();
        ui->pltReport_KPoristSigma        ->replot ();
        ui->pltReport_dHSigma             ->replot ();
        ui->pltReport_ExperimentSourceData->replot ();
        ui->pltReport_EoedK               ->replot ();
    }

/* !!!ATT!!! раньше предполагалось, что в списке образцов пользователь может выбирать
             несколько штук, чтобы видеть наглядно их данные на графике и иметь возможность
             сравнивать. Затем уже щёлкая по конкретной криввой на графике он выбирает
             образец, над которым будут производиться расчёты
             Сейчас принят другой порядок - пользователь выбирает в списке только один
             образец и именно над ним и будут вестись расчёты.
             Соответственно, возможность выбора образца для расчёта при щелчке на кривой
             графика больше не требуется
    ui->pltCalc_EpsylonEoed ->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables); */
    ui->pltCalc_EpsylonEoed ->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom                         );
    ui->pltCalc_EpsylonEoedK->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom                         );

    ui->tableWidget->setColumnHidden (1, false);
}
/*------------------------------------------------------------------*/

/// заносит индекс выбранного для расчёта образца в IndexOfSelectedObrazec
/// если ни один не выбран, то будет занесено значение -1
/// если пользователь как-то ухитрился выбрать несколько образцов, то
/// расчёт будет производиться по первому из них
/// Если есть выбранный эксперимент, то в SelectedGraphForCalcAll будет записан 0
/// (то есть, используется первый график из графиков всех выбранных экспериментов)
void DialogProcessCmprs :: StoreIndexOfSelectedObrazec ()
{
    // признаки выделения образцов для расчёта и отображения на графиках
    QList <bool> obrazcy_using;

    // заполняем признаки использования образцов (признаки того, что они
    // выделены в списке)
    for (int i=0; i<Obrazcy.count(); i++) {obrazcy_using.append(false);}
    int count = ui->tableWidget->selectionModel()->selectedIndexes().count();
    for (int i = 0; i < count; i++)
    {
        int row = ui->tableWidget->selectionModel()->selectedIndexes().at(i).row();
        if (row < 0) continue;
        if (row >= Obrazcy.count()) continue;
        obrazcy_using[row] = true;
    }

    // Установка переменной SelectedGraphForCalcAll - номера образца, выбранного
    // для произведения дальнейших расчётов
    IndexOfSelectedObrazec  = -1;
    SelectedGraphForCalcAll = -1;
    // проходим по всем образцам (экспериментам)
    for (int i=0; i<Obrazcy.count(); i++)
    {
        // если образец не выбран для использования, то он пропускается
        if (!obrazcy_using[i]) continue;
        IndexOfSelectedObrazec  = i;
        SelectedGraphForCalcAll = 0;
        break;
    }
}

/*------------------------------------------------------------------*/
/*    реакция на выбор пользователем экспериментов для отрисовки    */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SlotSelectionChanged ()
{
    // определение индекса выбранного образца
    StoreIndexOfSelectedObrazec ();

    // если не оказалось выбранных образцов, то выход
    if (IndexOfSelectedObrazec  < 0              ) return;
    if (IndexOfSelectedObrazec >= Obrazcy.count()) return;

    // сбрасываем новые значения рассчитанных параметров по выбираемому интервалу Pressure и по Pref
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1i_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1i  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Eoed);
    TVoidValueWork :: SetNoValue (NewCalcVal_m0  );
//  TVoidValueWork :: SetNoValue (NewCalcVal_Beta);
    TVoidValueWork :: SetNoValue (NewCalcVal_Ek  );
//  TVoidValueWork :: SetNoValue (NewCalcVal_e0  );
    TVoidValueWork :: SetNoValue (NewCalcVal_ei_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_ei  );
//  TVoidValueWork :: SetNoValue (NewCalcVal_e   );
    TVoidValueWork :: SetNoValue (NewCalcVal_Pref);
    TVoidValueWork :: SetNoValue (NewCalcVal_Eoed_ref);
    TVoidValueWork :: SetNoValue (NewCalcVal_m   );
    TVoidValueWork :: SetNoValue (NewCalcVal_DeltaHi_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_DeltaHi  );
    TVoidValueWork :: SetNoValue (NewCalcVal_EoedK);

    TVoidValueWork :: SetNoValue (CalcEoedKManual_Point1_Epsylon);
    TVoidValueWork :: SetNoValue (CalcEoedKManual_Point1_Sigma  );
    TVoidValueWork :: SetNoValue (CalcEoedKManual_Point2_Epsylon);
    TVoidValueWork :: SetNoValue (CalcEoedKManual_Point2_Sigma  );

    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1A );
    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1ZG);

    NewCalcVal_ApproxType = ProcessData.ExtraPropertiesString.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_ApproxType);



    // нахождение начальных значений Beta и e0
    StoreDefaultValuesToBetaAndE0 ();

    // расчёт значений и отрисовка
    SlotRepaintAndRecalc ();
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: StoreDefaultValuesToBetaAndE0 ()
{

    TVoidValueWork :: SetNoValue (NewCalcVal_Beta);
    TVoidValueWork :: SetNoValue (NewCalcVal_e0  );

    // ## находится величина начального коэффициента пористости e0.
    //    Сначала пробуем взять это значение из данных конкретного
    //    образца, но если их нет, то берём значение из данных всей
    //    пробы целиком
    NewCalcVal_e0 = ProcessDataForObrazcy[IndexOfSelectedObrazec].Obrazec_KPorist_0;
    if (!TVoidValueWork::HasValue (NewCalcVal_e0)) NewCalcVal_e0 = Proba.PORIST_E;
    else if (NewCalcVal_e0 <= 0.0)                 NewCalcVal_e0 = Proba.PORIST_E;
    if (!TVoidValueWork::HasValue (NewCalcVal_e0)) NewCalcVal_e0 = 0.0;
    else if (NewCalcVal_e0 <= 0.0)                 NewCalcVal_e0 = 0.0;

    // ## находится величина коэффициента Beta учитывающего отсутствие поперечного расширения
    //    грунта в компрессионном приборе
    //    Первоначально берётся значение Beta, указанное для образца при импорте данных эксперимента.
    //    Если оно отсутствует, то проверяется наличие для пробы рассчитанного значения коэффициента
    //    Пуассона (по данным трёхосного сжатия). Если такое значение есть, через него рассчитывается
    //    коэффициент Beta.
    //    Иначе используется значение 0, вместо которого пользователь позднее введёт число вручную.

    NewCalcVal_Beta = ProcessDataForObrazcy[IndexOfSelectedObrazec].Obrazec_Beta;  // значение Beta, указанное для образца при импорте данных эксперимента
    double beta_from_puasson = 0.0;
    {
        // нахождение Beta по рассчитанному коэффициенту Пуассона (если такой есть)
        TDBAllProcessOfProba all_process_of_proba;
        pMainObject->DBGetAllProcessOfProba (Proba, all_process_of_proba);
        TDBTableProcess_Prs3 process_with_puasson = all_process_of_proba.GetProcess_PRS3_ByParamName (PARAM_SHORT_NAME_PRS3_PUASSON);
        double puasson = process_with_puasson.Puasson;
        if (TVoidValueWork::HasValue (puasson))
        {
            double divider = 1.0 - puasson;
            if (divider > 1.0e-5) beta_from_puasson = 1 - (2 * puasson * puasson / divider); // формула 5.36 из ГОСТ 12248-2010
        }
    }
    if (!TVoidValueWork::HasValue (NewCalcVal_Beta)) NewCalcVal_Beta = beta_from_puasson;
    else if (NewCalcVal_Beta <= 0.0)                 NewCalcVal_Beta = beta_from_puasson;
    if (!TVoidValueWork::HasValue (NewCalcVal_Beta)) NewCalcVal_Beta = 0.0;
    else if (NewCalcVal_Beta <= 0.0)                 NewCalcVal_Beta = 0.0;

    return;
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: CalcParamsForExperimentPoints ()
{
    // расчёт значений для всех используемых точек эксперимента (границ ступеней нагружения)

    // если не оказалось выбранных образцов, то выход
    if (IndexOfSelectedObrazec  < 0              ) return;
    if (IndexOfSelectedObrazec >= Obrazcy.count()) return;

    TProcessDataForOneObrazec *pObrazec = &ProcessDataForObrazcy[IndexOfSelectedObrazec];
    double max_e_oed    = 0.0;
    double max_k_porist = 0.0;

    pObrazec->KPorist.clear ();
    pObrazec->Eoed   .clear ();
    pObrazec->Ek     .clear ();
    pObrazec->m0     .clear ();

    // цикл расчёта по всем выбранным точкам
    for (int i=0; i<pObrazec->PointIdx.count(); i++)
    {
        // защита от выхода за границы массивов
        if (i >= pObrazec->Pressure.count()) break;
        if (i >= pObrazec->Epsylon .count()) break;

        double curr_val_pressure;
        double curr_val_epsylon ;

        double curr_val_e_oed    = 0.0;
        double curr_val_k_porist = 0.0;
        double curr_val_e_k      = 0.0;
        double curr_val_m0       = 0.0;

        curr_val_pressure = pObrazec->Pressure.at (i);
        curr_val_epsylon  = pObrazec->Epsylon .at (i);

        // расчёт коэффициентов пористости
        curr_val_k_porist  = NewCalcVal_e0 - curr_val_epsylon * (1 + NewCalcVal_e0);    // формула 5.31 из ГОСТ 12248-2010

        // если ещё не было добавлено 2 точки данных, то рассчитать Eoed, Ek и m0 пока невозможно
        if (i < 1)
        {
            curr_val_e_oed = 0.0;
            curr_val_e_k   = 0.0;
            curr_val_m0    = 0.0;
        }
        // если уже более одной точки данных было добавлено, то можно рассчитать Eoed, Ek и m0
        else
        {
            double delta_pressure = pObrazec->Pressure.at(i) - pObrazec->Pressure.at(i-1);
            double delta_epsylon  = pObrazec->Epsylon .at(i) - pObrazec->Epsylon .at(i-1);
            double delta_porist   = curr_val_k_porist - pObrazec->KPorist .at(i-1);
            curr_val_e_oed = (delta_epsylon > 1.0e-7) ? (delta_pressure / delta_epsylon) : 0.0;
            curr_val_e_k   = curr_val_e_oed * NewCalcVal_Beta;
            curr_val_m0    = (delta_pressure > 1.0e-7) ? (- delta_porist / delta_pressure) : 0.0;
        }
        pObrazec->KPorist.append (curr_val_k_porist);
        pObrazec->Eoed   .append (curr_val_e_oed);
        pObrazec->Ek     .append (curr_val_e_k  );
        pObrazec->m0     .append (curr_val_m0   );

        // попутно вычисляются максимальные значения Eoed и e (коэффициента пористости)
        if (curr_val_e_oed    > max_e_oed   ) max_e_oed    = curr_val_e_oed   ;
        if (curr_val_k_porist > max_k_porist) max_k_porist = curr_val_k_porist;
    }

    // присвоение максимальных значений соответствующим переменным
    pObrazec->EoedMax     = max_e_oed   ;
    pObrazec->KPoristMax  = max_k_porist;
}
/*------------------------------------------------------------------*/
/*    метод для перерасчёта значений и отображения построений на    */
/*    графиках расчётов                                             */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SlotRepaintAndRecalc ()
{   /*
VAR: */
    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;

    double pressure_0 = 0.0, pressure_k = 0.0;
    double epsylon_0  = 0.0, epsylon_k  = 0.0;
    double e_oed_0    = 0.0, e_oed_k    = 0.0;
    double e_oed_pr_0 = 0.0, e_oed_pr_k = 0.0;

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

BEGIN:

    Q_UNUSED (e_oed_pr_0)

    // первоначально очищаем графики
    ui->pltCalc_EpsylonEoed->clearGraphs ();
    ui->pltCalc_EpsylonEoed->clearPlottables ();

    ui->pltCalc_EpsylonEoedK->clearGraphs ();
    ui->pltCalc_EpsylonEoedK->clearPlottables ();

    GparhsForCalcAll.clear   ();
    GparhsForCalcAll.squeeze ();

    // если нет выбранного образца, то выход
    if (IndexOfSelectedObrazec  < 0              ) return;
    if (IndexOfSelectedObrazec >= Obrazcy.count()) return;

    TProcessDataForOneObrazec *pObrazec = &ProcessDataForObrazcy[IndexOfSelectedObrazec];

    // отображение текущих используемых значений SigmaZG, e0 и Beta
//  ui->spnSigmaZG  ->setValue (SigmaZGravity_MPa);  в случае, если будет окошко для ручного ввода SigmaZGravity_MPa
//  ui->spnKPorist_0->setValue (NewCalcVal_e0  );    в случае, если будет окошко для ручного ввода e0
    ui->spnBeta     ->setValue (NewCalcVal_Beta);
/*
    // создание графиков выбранного эксперимента для иллюстрации расчётов
    QCPGraph *gr_p_epsylon = ui->pltCalc_EpsylonEoed->addGraph ();
    gr_p_epsylon->setData (pObrazec->Pressure, pObrazec->Epsylon);

    QCPGraph *gr_p_epsylon_k = ui->pltCalc_EpsylonEoedK->addGraph ();
    gr_p_epsylon_k->setData (pObrazec->Pressure, pObrazec->Epsylon);
*/
    // создание графиков выбранного эксперимента для иллюстрации расчётов
    QCPGraph *gr_p_epsylon = ui->pltCalc_EpsylonEoed->addGraph ();
    gr_p_epsylon->setData (pObrazec->Pressure, pObrazec->Epsylon);
    QCPGraph *gr_p_epsylon_smooth = 0;

    QCPGraph *gr_p_epsylon_k = ui->pltCalc_EpsylonEoedK->addGraph ();
    gr_p_epsylon_k->setData (pObrazec->Pressure, pObrazec->Epsylon);
    QCPGraph *gr_p_epsylon_k_smooth = 0;

    if (pSmoothedCalcExperimentData != 0) delete pSmoothedCalcExperimentData;
    pSmoothedCalcExperimentData = 0;
    pSmoothedCalcExperimentData = new TMathMethods;

    {    // предварительная подготовка = формирование набора точек для расчёта сглаживающих кривых
//      int n = (pObrazec->Pressure.count() <= pObrazec->Epsylon.count()) ? pObrazec->Pressure.count() : pObrazec->Epsylon.count();
        int n = pObrazec->IntervalBorderPoints_Original.count ();
        double smooth_pressure [n];
        double smooth_epsylon  [n];
        for (int j=0; j<n; j++)
        {
/*
            smooth_pressure [j] = pObrazec->Pressure [j];
            smooth_epsylon  [j] = pObrazec->Epsylon  [j];
*/
            smooth_pressure [j] = pObrazec->IntervalBorderPoints_Original[j].Pressure;
            smooth_epsylon  [j] = pObrazec->IntervalBorderPoints_Original[j].Epsylon ;
            pSmoothedCalcExperimentData->SetDataPointArray (smooth_pressure, smooth_epsylon , n);
        }
    }

    if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR)
    {
        gr_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
        gr_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
        gr_p_epsylon_smooth = ui->pltCalc_EpsylonEoed->addGraph ();
        gr_p_epsylon_smooth->setData (pObrazec->Pressure, pObrazec->Epsylon);

        gr_p_epsylon_k->setLineStyle (QCPGraph::lsNone);    // убираем линии
        gr_p_epsylon_k->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
        gr_p_epsylon_k_smooth = ui->pltCalc_EpsylonEoedK->addGraph ();
        gr_p_epsylon_k_smooth->setData (pObrazec->Pressure, pObrazec->Epsylon);
    }
    else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA)
    {
        gr_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
        gr_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

        gr_p_epsylon_k->setLineStyle (QCPGraph::lsNone);    // убираем линии
        gr_p_epsylon_k->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

        double x0, xk;
        QVector <double> x, y;
        x0 = 0.0;
        xk = pObrazec->PressureMax;
        for (int i=0; i<100; i++)
        {
            double x_cur, y_cur;
            x_cur = x0 + (xk-x0) / 100.0 * i;
            y_cur = pSmoothedCalcExperimentData->PPA_CalcFunction (x_cur);    // Кусочно-полиномиальная аппроксимация
            x.append (x_cur);
            y.append (y_cur);
        }
        gr_p_epsylon_smooth = ui->pltCalc_EpsylonEoed->addGraph ();
        gr_p_epsylon_smooth->setData (x, y);

        gr_p_epsylon_k_smooth = ui->pltCalc_EpsylonEoedK->addGraph ();
        gr_p_epsylon_k_smooth->setData (x, y);
    }
    else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT)
    {
        gr_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
        gr_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

        gr_p_epsylon_k->setLineStyle (QCPGraph::lsNone);    // убираем линии
        gr_p_epsylon_k->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

        pSmoothedCalcExperimentData->SplInt_Recalc ();

        double x0, xk;
        QVector <double> x, y;
        x0 = 0.0;
        xk = pObrazec->PressureMax;
        for (int i=0; i<100; i++)
        {
            double x_cur, y_cur;
            x_cur = x0 + (xk-x0) / 100.0 * i;
            y_cur = pSmoothedCalcExperimentData->SplInt_CalcFunction (x_cur);    // Кусочно-полиномиальная аппроксимация
            x.append (x_cur);
            y.append (y_cur);
        }
        gr_p_epsylon_smooth = ui->pltCalc_EpsylonEoed->addGraph ();
        gr_p_epsylon_smooth->setData (x, y);

        gr_p_epsylon_k_smooth = ui->pltCalc_EpsylonEoedK->addGraph ();
        gr_p_epsylon_k_smooth->setData (x, y);
    }
    else
    {
        gr_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
        gr_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
        gr_p_epsylon_smooth = ui->pltCalc_EpsylonEoed->addGraph ();
        gr_p_epsylon_smooth->setData (pObrazec->Pressure, pObrazec->Epsylon);

        gr_p_epsylon_k->setLineStyle (QCPGraph::lsNone);    // убираем линии
        gr_p_epsylon_k->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
        gr_p_epsylon_k_smooth = ui->pltCalc_EpsylonEoedK->addGraph ();
        gr_p_epsylon_k_smooth->setData (pObrazec->Pressure, pObrazec->Epsylon);
    }



    // уточнение границ графика выбранного эксперимента
    pressure_k = pObrazec->PressureMax;
    epsylon_k  = pObrazec->EpsylonMax ;
    e_oed_k    = pObrazec->EoedMax    ;
//  e_oed_pr_k = pObrazec->EoedPrefMax;

    // установка цвета графику выбранного эксперимента
    QPen   pen (QBrush(), 2);
    QColor color = ui->tableWidget->item (IndexOfSelectedObrazec, 0)->backgroundColor ();
    pen.setColor (color);
    // цвет подписей тиков по Оси Y
    ui->pltCalc_EpsylonEoed->yAxis->setTickLabelColor(color);
    gr_p_epsylon->setPen (pen);
    gr_p_epsylon_smooth->setPen (pen);
    ui->pltCalc_EpsylonEoedK->yAxis->setTickLabelColor(color);
    gr_p_epsylon_k->setPen (pen);
    gr_p_epsylon_k_smooth->setPen (pen);

    // устанавливаем имя графиков в соответствии с названием образца
    gr_p_epsylon         ->setName (QString("ε(p) ") + ui->tableWidget->item (IndexOfSelectedObrazec, 2)->text());
    gr_p_epsylon_k       ->setName (QString("ε(p) ") + ui->tableWidget->item (IndexOfSelectedObrazec, 2)->text());

    gr_p_epsylon         ->removeFromLegend ();
    gr_p_epsylon_k       ->removeFromLegend ();
    gr_p_epsylon_smooth  ->setName (QString("ε(p) ") /* + ui->tableWidget->item (IndexOfSelectedObrazec, 2)->text() */ );
    gr_p_epsylon_k_smooth->setName (QString("ε(p) ") /* + ui->tableWidget->item (IndexOfSelectedObrazec, 2)->text() */ );

    // сохранение ссылки на график напряжение-деформация, для образца
    // по которому будут рассчитываться параметры
    // !!!ATT!!! возможно, что список графиков для данного окна не нужен -
    //           он был сделан по аналогии с другими окнами, где сначала
    //           выбирается несколько образцов, для каждого рисуется
    //           график, а потом выбором графика определяется, для какого
    //           из них будет проводиться расчёт. Здесь не так - выбирается
    //           один образец, для которого всё и делается.
    TGraphForCalcAll gr_for_calc;
    gr_for_calc.ObrazecIdxInList = IndexOfSelectedObrazec;
    gr_for_calc.pGraph = gr_p_epsylon;
    GparhsForCalcAll.append (gr_for_calc);

    // Включаем Легенду графика
    ui->pltCalc_EpsylonEoed ->legend->setVisible (CalcPlot_LegendShow);
    ui->pltCalc_EpsylonEoedK->legend->setVisible (CalcPlot_LegendShow);
    // Устанавливаем Легенду в левый верхний угол графика
    ui->pltCalc_EpsylonEoed ->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignLeft|Qt::AlignTop);
    ui->pltCalc_EpsylonEoedK->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignLeft|Qt::AlignTop);
/*
    // now we move the legend from the inset layout of the axis rect into the main grid layout.
    // We create a sub layout so we can generate a small gap between the plot layout cell border
    // and the legend border:
    QCPLayoutGrid *subLayout = new QCPLayoutGrid;
    ui->pltCalc_EpsylonEoed->plotLayout()->addElement(1, 0, subLayout);
    subLayout->setMargins(QMargins(5, 0, 5, 5));
    subLayout->addElement(0, 0, ui->pltCalc_EpsylonEoed->legend);
    // change the fill order of the legend, so it's filled left to right in columns:
//  ui->pltCalc_EpsylonEoed->legend->setFillOrder(QCPLegend::foColumnsFirst);
    // set legend's row stretch factor very small so it ends up with minimum height:
    ui->pltCalc_EpsylonEoed->plotLayout()->setRowStretchFactor(1, 0.001);
*/
    ui->pltCalc_EpsylonEoed->xAxis ->setRange (pressure_0 , (pressure_k *1.5));
    ui->pltCalc_EpsylonEoed->yAxis ->setRange (epsylon_0  , (epsylon_k  *1.5));
    ui->pltCalc_EpsylonEoed->yAxis2->setRange (e_oed_0    , (e_oed_k    *1.5));
    ui->pltCalc_EpsylonEoed->replot ();

    ui->pltCalc_EpsylonEoed->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    ui->pltCalc_EpsylonEoedK->xAxis ->setRange (pressure_0 , (pressure_k *1.5));
    ui->pltCalc_EpsylonEoedK->yAxis ->setRange (epsylon_0  , (epsylon_k  *1.5));
    ui->pltCalc_EpsylonEoedK->replot ();

    ui->pltCalc_EpsylonEoedK->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    // нахождение рассчётных значений для всех используемых точек эксперимента (границ ступеней нагружения)
    CalcParamsForExperimentPoints ();

    // Заполнение данными таблицы точек эксперимента (таблицы ступеней, интелвалов)
    // и отрисовка соответствующих линий на расчётном графике
    ShowPointsDataInTableAndPlot ();

    // если ещё не выбран интервал для отчётных значений, то
    // делается попытка найти интервал по умолчанию
    if ((!TVoidValueWork::HasValue(NewCalcVal_Pi_1)) || (!TVoidValueWork::HasValue(NewCalcVal_Pi)))
    {
        SelectDefaultInterval ();
    }

    // если ещё не рассчитано значение EoedK, то
    // делается попытка рассчитать это значение автоматически
    if ((!TVoidValueWork::HasValue(NewCalcVal_EoedK)) )
    {
        CalcEoedK_Auto ();
    }

    // Отрисовка линий расчёта EoedK на расчётном графике EoedK
    ShowEoedKAuxLinesInCalcPlot ();

    // Отображение текущих значений, участвующих в расчёте EoedK
    ShowEoedKCalcValues ();

    // Отображение текущих рассчитанных значений под графиком и таблицей
    ShowCurrentCalcVals ();

}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: ShowCurrentCalcVals ()
{
    // выводим текст со значениями выбранного интервала
    if (TVoidValueWork::HasValue (NewCalcVal_Pi) && TVoidValueWork::HasValue (NewCalcVal_Pi_1))
        ui->lblCalcInterval->setText (QString::number (NewCalcVal_Pi_1) + "..." + QString::number (NewCalcVal_Pi));
    else
        ui->lblCalcInterval->setText (QString ("???") + "..." + QString ("???"));
    ShowValOnLabel (ui->lblCalcEoed, NewCalcVal_Eoed);
    ShowValOnLabel (ui->lblCalcEk  , NewCalcVal_Ek  );
    ShowValOnLabel (ui->lblCalcM0  , NewCalcVal_m0  );
//  ShowValOnLabel (ui->lblCalcKPorist, NewCalcVal_e);    !!!ATT!!! если потребуется выводить k пористости (e) для выбранного интервала внизу блока рассчётных переменных

    ShowValOnLabel (ui->lblCalcPref_2  , NewCalcVal_Pref    );
    ShowValOnLabel (ui->lblCalcEoed_ref, NewCalcVal_Eoed_ref);
    ShowValOnLabel (ui->lblCalcM       , NewCalcVal_m       );

    ShowValOnLabel (ui->lblCalcSigmaZG , SigmaZGravity_MPa * 1000.0);
    ShowValOnLabel (ui->lblCalcEoedK   , NewCalcVal_EoedK   );
}

/*------------------------------------------------------------------*/
/* выбор пользователем интервала давления, для которого будет       */
/* рассчитываться Eoed (и m0). Выбор производится путём выделения   */
/* строчки в таблице интервалов ui->tblCalc                         */
/* При этом запоминается выбранный интервал, соответствующее зна-   */
/* чение Eoed и m0 (если оно рассчитывалось), а также подсвечивает- */
/* ся выбранный интервал на графиках epsylon(p) и Eoed(p)           */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SlotIntervalSelected ()
{   /*
VAR: */
    double p_i_1, p_i;
    double epsylon_i, epsylon_i_1;
    double e_oed, e_k, m0;
//  double k_porist;
    double k_porist_i, k_porist_i_1;
BEGIN:

    // для вспомогательных целей находим индекс обсчитываемого графика
    // (образца) в списке образцов
    int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    if (sel_idx <  0                            ) sel_idx = -1;
    if (sel_idx >= ProcessDataForObrazcy.count()) sel_idx = -1;

    // определяем по выделенной строке таблицы какой интервал выбран
    int row = -1;
    int count = ui->tblCalc->selectionModel()->selectedIndexes().count();
    for (int i = 0; i < count; i++)
    {
        row = ui->tblCalc->selectionModel()->selectedIndexes().at(i).row();
        if ((row >= 0) && (row < ui->tblCalc->rowCount())) break;
        else                                               row = -1;
    }
    if (row < 0) return;

    // первоначально сбрасываем текущий выбранный интервал для Eoed
    // и собственно значение Eoed и m0
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1i_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1i  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Eoed);
    TVoidValueWork :: SetNoValue (NewCalcVal_DeltaHi_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_DeltaHi  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Ek  );
    TVoidValueWork :: SetNoValue (NewCalcVal_m0  );
    TVoidValueWork :: SetNoValue (NewCalcVal_ei_1); // Kporist
    TVoidValueWork :: SetNoValue (NewCalcVal_ei  ); // Kporist
//  TVoidValueWork :: SetNoValue (NewCalcVal_e   ); // Kporist

    p_i_1        = 0.0;
    p_i          = 0.0;
    epsylon_i    = 0.0;
    epsylon_i_1  = 0.0;
    e_oed        = 0.0;
    e_k          = 0.0;
    m0           = 0.0;
//  k_porist     = 0.0;
    k_porist_i_1 = 0.0;
    k_porist_i   = 0.0;

    // находим значения границ интервала, соответствующие Eoed, m0 и др. параметры
    QTableWidgetItem *p_item = 0;
    p_item = ui->tblCalc->item (row, calctablecolPI_1      ); // 1);
    if (p_item) p_i_1        = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, calctablecolPI        ); // 2);
    if (p_item) p_i          = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, calctablecolEPSYLONI_1); // 3);
    if (p_item) epsylon_i_1  = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, calctablecolEPSYLONI  ); // 4);
    if (p_item) epsylon_i    = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, calctablecolKPORISTI_1);
    if (p_item) k_porist_i_1 = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, calctablecolKPORISTI  );
    if (p_item) k_porist_i   = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, calctablecolEOED      ); // 5);
    if (p_item) e_oed        = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, calctablecolEK        ); // 7);
    if (p_item) e_k          = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, calctablecolM0        ); // 8);
    if (p_item) m0           = p_item->text().toDouble ();

    // присвоение рассчитанных значений соответствующим переменным
    NewCalcVal_Pi          = p_i  ;
    NewCalcVal_Pi_1        = p_i_1;
    NewCalcVal_Eoed        = e_oed;
    NewCalcVal_Epsylon1i_1 = epsylon_i_1;
    NewCalcVal_Epsylon1i   = epsylon_i  ;
    NewCalcVal_DeltaHi_1   = epsylon_i_1 * ProcessDataForObrazcy.at(sel_idx).ObrazecHeight * 1000.0;    // перевод из м в мм
    NewCalcVal_DeltaHi     = epsylon_i   * ProcessDataForObrazcy.at(sel_idx).ObrazecHeight * 1000.0;    // перевод из м в мм
    NewCalcVal_Ek          = e_k  ;
    NewCalcVal_m0          = m0   ;
//  NewCalcVal_e           = k_porist;
    NewCalcVal_ei_1        = k_porist_i_1;
    NewCalcVal_ei          = k_porist_i  ;

    QPen   pen (QBrush(), 2);
    QColor eps_color (Qt::blue);
    if (sel_idx >= 0) eps_color = ui->tableWidget->item (sel_idx, 0)->backgroundColor ();

    RedrawAfterChangeInterval ();
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: on_spnCalcIntervalFrom_editingFinished ()
{
    // защита от повторного рекурсивного вызова
    static bool is_running = false;
    if (is_running) return;
    is_running = true ;

    NewCalcVal_Pi_1 = ui->spnCalcIntervalFrom->value ();

    AfterManualChangePInterval ();
    RedrawAfterChangeInterval ();

    // сброс защиты от повторного вызова
    is_running = false;
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs::on_spnCalcIntervalTo_editingFinished()
{
    // защита от повторного рекурсивного вызова
    static bool is_running = false;
    if (is_running) return;
    is_running = true ;

    NewCalcVal_Pi = ui->spnCalcIntervalTo->value ();

    AfterManualChangePInterval ();
    RedrawAfterChangeInterval ();

    // сброс защиты от повторного вызова
    is_running = false;
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: AfterManualChangePInterval ()
{
    // после того как границы интервала по P были заданы вручную
    // (то есть, введены числовые значения NewCalcVal_Pi/NewCalcVal_Pi_1,
    // а не выбран существующий интервал из имеющихся в таблице),
    // сперва делается попытка найти новый интервал среди имеющихся.
    // Если это получилось, то найденная строка в таблице искуственно
    // выделяется, что приведёт к перерасчёту Eoed по интервалу.
    // Если выбранный интервал в таблице отсутствует, то
    // 1 - в таблице убирается выделение, ни одна строка не должна
    //     быть выбрана
    // 2 - производится расчёт значений Eoed с использованием
    //     аппроксимации графика Epsylon1 (P)
    // 3 - отрисовываются рассчитанные значения

    // поиск интервала, имеющего границы NewCalcVal_Pi_1..NewCalcVal_Pi кПа и,
    // если такой есть, то отметка этого интервала
    // в таблице, чтобы был рассчитан Eoed
    if (SelectedGraphForCalcAll <  0                       ) return;
    if (SelectedGraphForCalcAll >= GparhsForCalcAll.count()) return;
    int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
//  if (sel_idx <  0                            ) return false;
//  if (sel_idx >= ProcessDataForObrazcy.count()) return false;
    if (sel_idx <  0                            ) return;
    if (sel_idx >= ProcessDataForObrazcy.count()) return;

    int n = ProcessDataForObrazcy[sel_idx].Epsylon.count ();
    if (ProcessDataForObrazcy[sel_idx].Pressure.count () < n) n = ProcessDataForObrazcy[sel_idx].Pressure.count ();
    if (ProcessDataForObrazcy[sel_idx].Eoed    .count () < n) n = ProcessDataForObrazcy[sel_idx].Eoed    .count ();

    int interval_from_to = -1;
    for (int i=1; i<n; i++)
    {
        double x_1 = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i-1);
        double x   = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i  );
        double delta = 5.0;
        if ((x_1 >= (NewCalcVal_Pi_1 - delta)) && (x_1 <= (NewCalcVal_Pi_1 + delta)) &&    // нижняя  граница - NewCalcVal_Pi_1 кПа и
            (x   >= (NewCalcVal_Pi   - delta)) && (x   <= (NewCalcVal_Pi   + delta))  )    // верхняя граница - NewCalcVal_Pi   кПа
        {
            interval_from_to = i - 1;
            break;
        }
    }
    if ((interval_from_to >= 0) && (interval_from_to < ui->tblCalc->rowCount()))
    {
        // отметка в таблице интервала NewCalcVal_Pi_1-NewCalcVal_Pi кПа, если такой был найден
        ui->tblCalc->selectRow (interval_from_to);
    }
    else
    {
        // Если выбранный интервал в таблице отсутствует
        // 1 - в таблице убирается выделение, ни одна строка не должна
        //     быть выбрана
        ui->tblCalc->clearSelection ();

        // 2 - производится расчёт значений Eoed с использованием
        //     аппроксимации графика Epsylon1 (P)
        bool approx_result = false;
        double epsylon_i  ;
        double epsylon_i_1;

/*
        approx_result = ApproximateEpsylonByPoynomNearPointP (NewCalcVal_Pi_1);
        if (!approx_result) return;
        epsylon_i_1 = Polynom (NewCalcVal_Pi_1);
        approx_result = ApproximateEpsylonByPoynomNearPointP (NewCalcVal_Pi  );
        if (!approx_result) return;
        epsylon_i   = Polynom (NewCalcVal_Pi  );
*/
        // предварительная подготовка = формирование набора точек для расчёта сглаживающих кривых
/*
        TMathMethods math_methods;

        {
            double smooth_pressure [n];
            double smooth_epsylon  [n];
            for (int j=0; j<n; j++)
            {
                smooth_pressure [j] = ProcessDataForObrazcy.at(sel_idx).Pressure [j];
                smooth_epsylon  [j] = ProcessDataForObrazcy.at(sel_idx).Epsylon  [j];
                math_methods.SetDataPointArray (smooth_pressure, smooth_epsylon , n);
            }
        }
*/
        if (pSmoothedCalcExperimentData == 0) return;

        // Способ, которым производится аппроксимация зависит от значения переменной ApproxType:
        //     approxtypeLINEAR = 0,    ///< Линейная интерполяция между точками
        //     approxtypePPA    = 1,    ///< Кусочно-полиномиальная аппроксимация между точками
        //     approxtypeSplInt = 2,    ///< Интерполяция кубическим сплайном
        if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR)
        {
            epsylon_i_1 = pSmoothedCalcExperimentData->LinInt_CalcFunction (NewCalcVal_Pi_1);
            epsylon_i   = pSmoothedCalcExperimentData->LinInt_CalcFunction (NewCalcVal_Pi  );
        }
        else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA)
        {
            epsylon_i_1 = pSmoothedCalcExperimentData->PPA_CalcFunction    (NewCalcVal_Pi_1);
            epsylon_i   = pSmoothedCalcExperimentData->PPA_CalcFunction    (NewCalcVal_Pi  );
        }
        else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT)
        {
            pSmoothedCalcExperimentData->SplInt_Recalc ();
            epsylon_i_1 = pSmoothedCalcExperimentData->SplInt_CalcFunction (NewCalcVal_Pi_1);
            epsylon_i   = pSmoothedCalcExperimentData->SplInt_CalcFunction (NewCalcVal_Pi  );
        }
        else
        {
            epsylon_i_1 = pSmoothedCalcExperimentData->LinInt_CalcFunction (NewCalcVal_Pi_1);
            epsylon_i   = pSmoothedCalcExperimentData->LinInt_CalcFunction (NewCalcVal_Pi  );
        }


        NewCalcVal_Epsylon1i   = epsylon_i  ;
        NewCalcVal_Epsylon1i_1 = epsylon_i_1;
        NewCalcVal_DeltaHi_1   = epsylon_i_1 * ProcessDataForObrazcy.at(sel_idx).ObrazecHeight * 1000.0;    // перевод из м в мм
        NewCalcVal_DeltaHi     = epsylon_i   * ProcessDataForObrazcy.at(sel_idx).ObrazecHeight * 1000.0;    // перевод из м в мм
        NewCalcVal_ei          = NewCalcVal_e0 - NewCalcVal_Epsylon1i   * (1.0 - NewCalcVal_e0);
        NewCalcVal_ei_1        = NewCalcVal_e0 - NewCalcVal_Epsylon1i_1 * (1.0 - NewCalcVal_e0);

        // !!!ATT!!! здесь перерасчёт Eoed, E_k и m0 для выбранного интервала NewCalcVal_Pi_1 ... NewCalcVal_Pi;
        double delta_pressure = NewCalcVal_Pi          - NewCalcVal_Pi_1       ;
        double delta_epsylon  = NewCalcVal_Epsylon1i   - NewCalcVal_Epsylon1i_1;
        double delta_kporist  = NewCalcVal_ei          - NewCalcVal_ei_1       ;

        if (delta_epsylon > 1.0e-7) NewCalcVal_Eoed =  (delta_pressure / delta_epsylon);
        else                        TVoidValueWork :: SetNoValue (NewCalcVal_Eoed);

        if (TVoidValueWork :: HasValue (NewCalcVal_Eoed)) NewCalcVal_Ek = NewCalcVal_Eoed * NewCalcVal_Beta;
        if (TVoidValueWork :: HasValue (NewCalcVal_Eoed)) NewCalcVal_Ek = NewCalcVal_Eoed * NewCalcVal_Beta;

        if (delta_pressure > 1.0e-7) NewCalcVal_m0 =  (- delta_kporist / delta_pressure);
        else                         TVoidValueWork :: SetNoValue (NewCalcVal_m0);

        // 3 - отрисовываются рассчитанные значения
    }

}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: RedrawAfterChangeInterval ()
{
    QVector <double> epsylon_x;
    QVector <double> epsylon_y;
    QVector <double> e_oed_x  ;
    QVector <double> e_oed_y  ;
    QVector <double> vertical1_x ;
    QVector <double> vertical1_y ;
    QVector <double> vertical2_x ;
    QVector <double> vertical2_y ;
    QVector <double> vertical3_x ;
    QVector <double> vertical3_y ;
    QVector <double> vertical4_x ;
    QVector <double> vertical4_y ;
    QVector <double> horizontal_x;
    QVector <double> horizontal_y;

    // также первоначально очищаем графики выделенного интервала для Eoed
    if (GraphCalcSelectedIntervalEpsylon) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcSelectedIntervalEpsylon);
    GraphCalcSelectedIntervalEpsylon = 0;
    if (GraphCalcSelectedIntervalEoed   ) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcSelectedIntervalEoed   );
    GraphCalcSelectedIntervalEoed    = 0;

    if (GraphCalcSelectedIntervalVertical1 ) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcSelectedIntervalVertical1 );
    GraphCalcSelectedIntervalVertical1  = 0;
    if (GraphCalcSelectedIntervalVertical2 ) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcSelectedIntervalVertical2 );
    GraphCalcSelectedIntervalVertical2  = 0;
    if (GraphCalcSelectedIntervalVertical3 ) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcSelectedIntervalVertical3 );
    GraphCalcSelectedIntervalVertical3  = 0;
    if (GraphCalcSelectedIntervalVertical4 ) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcSelectedIntervalVertical4 );
    GraphCalcSelectedIntervalVertical4  = 0;
    if (GraphCalcSelectedIntervalHorizontal) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcSelectedIntervalHorizontal);
    GraphCalcSelectedIntervalHorizontal = 0;

    ui->pltCalc_EpsylonEoed->replot ();

    if ((SelectedGraphForCalcAll < 0) || (SelectedGraphForCalcAll >= GparhsForCalcAll.count()))
    {
        return;
    }


    // отрисовываем подсветку выбранного интервала на графиках
    epsylon_x.append (NewCalcVal_Pi_1);
    epsylon_x.append (NewCalcVal_Pi  );
    epsylon_y.append (NewCalcVal_Epsylon1i_1);
    epsylon_y.append (NewCalcVal_Epsylon1i  );

    e_oed_x.append (NewCalcVal_Pi_1);
    e_oed_x.append (NewCalcVal_Pi  );
    e_oed_y.append (NewCalcVal_Eoed);
    e_oed_y.append (NewCalcVal_Eoed);

    vertical1_x.append (NewCalcVal_Pi_1);
    vertical1_x.append (NewCalcVal_Pi_1);
    vertical1_y.append (0.0  );
    vertical1_y.append (NewCalcVal_Epsylon1i_1);

    vertical2_x.append (NewCalcVal_Pi);
    vertical2_x.append (NewCalcVal_Pi);
    vertical2_y.append (0.0);
    vertical2_y.append (NewCalcVal_Epsylon1i);

    vertical3_x.append (NewCalcVal_Pi_1);
    vertical3_x.append (NewCalcVal_Pi_1);
    vertical3_y.append (0.0  );
    vertical3_y.append (NewCalcVal_Eoed);

    vertical4_x.append (NewCalcVal_Pi);
    vertical4_x.append (NewCalcVal_Pi);
    vertical4_y.append (0.0);
    vertical4_y.append (NewCalcVal_Eoed);

    horizontal_x.append (NewCalcVal_Pi);
    horizontal_x.append (ui->pltCalc_EpsylonEoed->xAxis->range().maxRange);
    horizontal_y.append (NewCalcVal_Eoed);
    horizontal_y.append (NewCalcVal_Eoed);

    QPen   pen (QBrush(), 2);
    QColor eps_color (Qt::blue);
//  if (sel_idx >= 0) eps_color = ui->tableWidget->item (sel_idx, 0)->backgroundColor ();

    GraphCalcSelectedIntervalEpsylon = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis);
    GraphCalcSelectedIntervalEpsylon ->setData (epsylon_x, epsylon_y);
    pen.setWidth (4);
//  pen.setColor (QColor(Qt::blue));
    pen.setColor (eps_color);
    GraphCalcSelectedIntervalEpsylon->setPen (pen);
    GraphCalcSelectedIntervalEpsylon->removeFromLegend ();

    GraphCalcSelectedIntervalEoed = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis2);
    GraphCalcSelectedIntervalEoed ->setData (e_oed_x, e_oed_y);
    pen.setWidth (4);
    pen.setColor (QColor(Qt::red));
    GraphCalcSelectedIntervalEoed->setPen (pen);
    GraphCalcSelectedIntervalEoed->removeFromLegend ();

    GraphCalcSelectedIntervalVertical1 = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis);
    GraphCalcSelectedIntervalVertical1 ->setData (vertical1_x, vertical1_y);
    pen.setWidth (1);
//  pen.setColor (QColor(Qt::blue));
    pen.setColor (eps_color);
    GraphCalcSelectedIntervalVertical1->setPen (pen);
    GraphCalcSelectedIntervalVertical1->removeFromLegend ();

    GraphCalcSelectedIntervalVertical2 = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis);
    GraphCalcSelectedIntervalVertical2 ->setData (vertical2_x, vertical2_y);
    pen.setWidth (1);
//  pen.setColor (QColor(Qt::blue));
    pen.setColor (eps_color);
    GraphCalcSelectedIntervalVertical2->setPen (pen);
    GraphCalcSelectedIntervalVertical2->removeFromLegend ();

    GraphCalcSelectedIntervalVertical3 = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis2);
    GraphCalcSelectedIntervalVertical3 ->setData (vertical3_x, vertical3_y);
    pen.setWidth (1);
    pen.setColor (QColor(Qt::red));
    GraphCalcSelectedIntervalVertical3->setPen (pen);
    GraphCalcSelectedIntervalVertical3->removeFromLegend ();

    GraphCalcSelectedIntervalVertical4 = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis2);
    GraphCalcSelectedIntervalVertical4 ->setData (vertical4_x, vertical4_y);
    pen.setWidth (1);
    pen.setColor (QColor(Qt::red));
    GraphCalcSelectedIntervalVertical4->setPen (pen);
    GraphCalcSelectedIntervalVertical4->removeFromLegend ();

    GraphCalcSelectedIntervalHorizontal = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis2);
    GraphCalcSelectedIntervalHorizontal ->setData (horizontal_x, horizontal_y);
    pen.setWidth (1);
    pen.setColor (QColor(Qt::red));
    GraphCalcSelectedIntervalHorizontal->setPen (pen);
//  GraphCalcSelectedIntervalHorizontal->removeFromLegend ();
    GraphCalcSelectedIntervalHorizontal->setName (QString("Eoed (P=") + QString::number(NewCalcVal_Pi_1) + QString("..") + QString::number(NewCalcVal_Pi) + QString("кПа)"));

    ui->pltCalc_EpsylonEoed->replot ();

    // отображение выбранного интервала в полях ручного ввода интервала
    ui->spnCalcIntervalFrom->setValue (NewCalcVal_Pi_1);
    ui->spnCalcIntervalTo  ->setValue (NewCalcVal_Pi  );

    ShowCurrentCalcVals ();
}

/*------------------------------------------------------------------*/
void DialogProcessCmprs::on_spnBeta_editingFinished()
{
    // защита от повторного рекурсивного вызова
    static bool is_running = false;
    if (is_running) return;
    is_running = true ;

    NewCalcVal_Beta = ui->spnBeta->value ();
    SlotRepaintAndRecalc ();

    AfterManualChangePInterval ();
    RedrawAfterChangeInterval ();

    // сброс защиты от повторного вызова
    is_running = false;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SetModeNew ()
{
    MainMode = mainmodeNew ;
    ui->lblMainTitle->setText ("Обработка данных экспериментов компрессионного сжатия");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SetModeEdit ()
{
    MainMode = mainmodeEdit;
    ui->lblMainTitle->setText ("Обработка данных экспериментов компрессионного сжатия");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SetModeView ()
{
    MainMode = mainmodeView;
    ui->lblMainTitle->setText ("Просмотр результатов обработки данных экспериментов компрессионного сжатия");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: MainButtonsShow ()
{
    bool editable = ((MainMode == mainmodeNew) || (MainMode == mainmodeEdit));

    ui->btnOk    ->setVisible ( editable);
    ui->btnCancel->setVisible ( editable);
    ui->btnClose ->setVisible (!editable);

//  ui->btnReportCreate ->setVisible (!editable);

    // !!!ATT!!!
    // Панель работы с отчётами скрыта, все её функции теперь
    // перенесены из этого диалога обработки данных в главноe
    // окно, в контекстноe меню.
    // Следующим шагом будет полное удаление панели из этого
    // диалога, а также всего, что на неё ссылается
//  ui->grpReport->setVisible (true );
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: MainButtonsHide ()
{
    ui->btnOk    ->setVisible (false);
    ui->btnCancel->setVisible (false);
    ui->btnClose ->setVisible (false);

//  ui->btnReportCreate ->setVisible (false);

    // !!!ATT!!!
    // Панель работы с отчётами скрыта, все её функции теперь
    // перенесены из этого диалога обработки данных в главноe
    // окно, в контекстноe меню.
    // Следующим шагом будет полное удаление панели из этого
    // диалога, а также всего, что на неё ссылается
//  ui->grpReport->setVisible (false);
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SlotApply ()
{
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SetCalcModeNone ()
{
    // выход из режима расчёта

    CalcMode = calcmodeNone;

    // открываем столбцы с галочками
    ui->tableWidget->setColumnHidden (1, false);
//  ui->tableWidget->setColumnHidden (2, false);

    // Устанавливаем запрет на выделение ячеек таблицы
    ui->tableWidget->setSelectionMode (QAbstractItemView::NoSelection);
    // открываем панель с графиками просмотра произведённого расчёта
    ui->stkDiagramms->setCurrentIndex (4);
    // показываем кнопки перехода к расчётам Fi, C и E
    CalcButtonsSetVisible ();
    // показываем кнопки отчёта и выхода
    MainButtonsShow ();

    // сброс выделения образцов в таблице
    for (int i=0; i<Obrazcy.count(); i++)
    {
//      QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
        QTableWidgetItem *p_item = ui->tableWidget->item (i, 2);
        ui->tableWidget->setItemSelected (p_item, false);
    }
}
void DialogProcessCmprs :: SetCalcModeE ()
{
#ifdef __DELETED_FRAGMENT__
    // вход в режим расчёта E

    CalcMode = calcmodeE;

    // скрываем столбцы с галочками
//  ui->tableWidget->setColumnHidden (1, true );
//  ui->tableWidget->setColumnHidden (2, true );
    ui->tableWidget->setColumnHidden (1, true );

    // Устанавливаем режим выделения нескольких строк в таблице
    ui->tableWidget->setSelectionMode (QAbstractItemView::MultiSelection);
    // открываем панель с графиками расчёта E
    ui->stkDiagramms->setCurrentIndex (2);

    // показываем кнопки перехода к расчётам Fi, C и E
    CalcButtonsSetVisible ();
    // скрываем кнопки отчёта и выхода
    MainButtonsHide ();

    // проходим по всем образцам и выделяем строчки тех,
    // которые сейчас используются для расчёта E
    /* проходим по всем выделенным образцам (экспериментам) */
    for (int i=0; i<Obrazcy.count(); i++)
    {
/*
        QWidget *fic_item = ui->tableWidget->cellWidget (i, 2);
        if (!fic_item) continue;
        QCheckBox *fic_checkbox = qobject_cast <QCheckBox*> (fic_item->layout()->itemAt(0)->widget());
        if (!fic_checkbox) continue;

        QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
        ui->tableWidget->setItemSelected (p_item, fic_checkbox->isChecked ());
*/
        bool use_flag = false;
        if (i <= UsingForE.count()) use_flag = UsingForE[i];
//      QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
        QTableWidgetItem *p_item = ui->tableWidget->item (i, 2);
        ui->tableWidget->setItemSelected (p_item, use_flag);
    }
    ui->tableWidget->setFocus ();
#endif /*__DELETED_FRAGMENT__*/
    SetCalcModeALL ();
}
void DialogProcessCmprs :: SetCalcModeFIC ()
{
#ifdef __DELETED_FRAGMENT__
    // вход в режим расчёта Fi, C

    CalcMode = calcmodeFIC;

    // скрываем столбцы с галочками
//  ui->tableWidget->setColumnHidden (1, true );
//  ui->tableWidget->setColumnHidden (2, true );
    ui->tableWidget->setColumnHidden (1, true );

    // Устанавливаем режим выделения нескольких строк в таблице
    ui->tableWidget->setSelectionMode (QAbstractItemView::MultiSelection);
    // открываем панель с графиками расчёта Fi, C
    ui->stkDiagramms->setCurrentIndex (3);

    // показываем кнопки перехода к расчётам Fi, C и E
    CalcButtonsSetVisible ();
    // скрываем кнопки отчёта и выхода
    MainButtonsHide ();

    // проходим по всем образцам и выделяем строчки тех,
    // которые сейчас используются для расчёта Fi, C
    /* проходим по всем выделенным образцам (экспериментам) */
    for (int i=0; i<Obrazcy.count(); i++)
    {
/*
        QWidget *fic_item = ui->tableWidget->cellWidget (i, 1);
        if (!fic_item) continue;
        QCheckBox *fic_checkbox = qobject_cast <QCheckBox*> (fic_item->layout()->itemAt(0)->widget());
        if (!fic_checkbox) continue;

        QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
        ui->tableWidget->setItemSelected (p_item, fic_checkbox->isChecked ());
*/
        bool use_flag = false;
        Q_UNUSED (use_flag)
        if (i <= UsingForFiC.count()) use_flag = UsingForFiC[i];
        QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
        ui->tableWidget->setItemSelected (p_item, UsingForFiC[i]);
    }
    ui->tableWidget->setFocus ();
#endif /*__DELETED_FRAGMENT__*/
}
void DialogProcessCmprs :: SetCalcModeALL ()
{
    // вход в режим расчёта всех параметров компрессионного сжатия

    CalcMode = calcmodeALL;

    // скрываем столбцы с галочками
    ui->tableWidget->setColumnHidden (1, true );

    // Устанавливаем режим выделения нескольких строк в таблице
//  ui->tableWidget->setSelectionMode (QAbstractItemView::MultiSelection);
    // Устанавливаем режим выделения только одной строки в таблице
    ui->tableWidget->setSelectionMode (QAbstractItemView::SingleSelection);
    // открываем панель с графиками расчёта E
    ui->stkDiagramms->setCurrentIndex (2);

    // показываем кнопки перехода к расчётам Fi, C и E
    CalcButtonsSetVisible ();
    // скрываем кнопки отчёта и выхода
    MainButtonsHide ();

    // проходим по всем образцам и выделяем строчки тех,
    // которые сейчас используются для расчёта E
    /* проходим по всем выделенным образцам (экспериментам) */
    for (int i=0; i<Obrazcy.count(); i++)
    {
        bool use_flag = false;
        if (i <= UsingForCalc.count()) use_flag = UsingForCalc[i];
        QTableWidgetItem *p_item = ui->tableWidget->item (i, 2);
        ui->tableWidget->setItemSelected (p_item, use_flag);
    }
    ui->tableWidget->setFocus ();
}

void DialogProcessCmprs :: CalcButtonsSetVisible ()
{
    bool main_editable = ((MainMode == mainmodeNew) || (MainMode == mainmodeEdit));

    // скрываем неиспользуемые кнопки
    ui->btnDiagramm0 ->setVisible (false);
    ui->btnDiagramm1 ->setVisible (false);
#ifdef __DELETED_FRAGMENT__
    ui->btnDiagramm2 ->setVisible (false);
    ui->label_9      ->setVisible (false);
#endif /*__DELETED_FRAGMENT__*/
    ui->label_10     ->setVisible (false);

    if (false);

    else if (CalcMode == calcmodeNone)
    {
        // скрываем кнопки применения и отмены результатов расчётов
#ifdef __DELETED_FRAGMENT__
        ui->btnCalcFicOk     ->setVisible (false);
        ui->btnCalcFicCancel ->setVisible (false);
        ui->btnCalcFicClose  ->setVisible (false);
        ui->btnCalcEOk       ->setVisible (false);
        ui->btnCalcECancel   ->setVisible (false);
        ui->btnCalcEClose    ->setVisible (false);
#endif /*__DELETED_FRAGMENT__*/
        ui->btnCalcAllOk       ->setVisible (false);
        ui->btnCalcAllCancel   ->setVisible (false);
        ui->btnCalcAllClose    ->setVisible (false);
        // показываем кнопки перехода к расчётам Fi, C и E
//      ui->btnDiagramm3 ->setVisible (main_editable);
//      ui->btnDiagramm4 ->setVisible (main_editable);
        ui->btnDiagramm3 ->setVisible (true );
#ifdef __DELETED_FRAGMENT__
        ui->btnDiagramm4 ->setVisible (true );
#endif /*__DELETED_FRAGMENT__*/
        ui->btnIntervals       ->setVisible (false);
    }
    else if (CalcMode == calcmodeE)
    {
        // скрываем кнопки применения и отмены результатов расчётов
#ifdef __DELETED_FRAGMENT__
        ui->btnCalcFicOk     ->setVisible (false);
        ui->btnCalcFicCancel ->setVisible (false);
        ui->btnCalcFicClose  ->setVisible (false);
        ui->btnCalcEOk       ->setVisible ( main_editable);
        ui->btnCalcECancel   ->setVisible ( main_editable);
        ui->btnCalcEClose    ->setVisible (!main_editable);
#endif /*__DELETED_FRAGMENT__*/
        ui->btnCalcAllOk       ->setVisible ( main_editable);
        ui->btnCalcAllCancel   ->setVisible ( main_editable);
        ui->btnCalcAllClose    ->setVisible (!main_editable);
        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
#ifdef __DELETED_FRAGMENT__
        ui->btnDiagramm4 ->setVisible (false);
#endif /*__DELETED_FRAGMENT__*/
        ui->btnIntervals       ->setVisible ( main_editable);
    }
    else if (CalcMode == calcmodeFIC)
    {
        // скрываем кнопки применения и отмены результатов расчётов
#ifdef __DELETED_FRAGMENT__
        ui->btnCalcFicOk     ->setVisible ( main_editable);
        ui->btnCalcFicCancel ->setVisible ( main_editable);
        ui->btnCalcFicClose  ->setVisible (!main_editable);
        ui->btnCalcEOk       ->setVisible (false);
        ui->btnCalcECancel   ->setVisible (false);
        ui->btnCalcEClose    ->setVisible (false);
#endif /*__DELETED_FRAGMENT__*/
        ui->btnCalcAllOk       ->setVisible (false);
        ui->btnCalcAllCancel   ->setVisible (false);
        ui->btnCalcAllClose    ->setVisible (false);
        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
#ifdef __DELETED_FRAGMENT__
        ui->btnDiagramm4 ->setVisible (false);
#endif /*__DELETED_FRAGMENT__*/
        ui->btnIntervals       ->setVisible (false);
    }
    else if (CalcMode == calcmodeALL)
    {
        // скрываем кнопки применения и отмены результатов расчётов
#ifdef __DELETED_FRAGMENT__
        ui->btnCalcFicOk     ->setVisible (false);
        ui->btnCalcFicCancel ->setVisible (false);
        ui->btnCalcFicClose  ->setVisible (false);
        ui->btnCalcEOk       ->setVisible ( main_editable);
        ui->btnCalcECancel   ->setVisible ( main_editable);
        ui->btnCalcEClose    ->setVisible (!main_editable);
#endif /*__DELETED_FRAGMENT__*/
        ui->btnCalcAllOk       ->setVisible ( main_editable);
        ui->btnCalcAllCancel   ->setVisible ( main_editable);
        ui->btnCalcAllClose    ->setVisible (!main_editable);
        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
#ifdef __DELETED_FRAGMENT__
        ui->btnDiagramm4 ->setVisible (false);
#endif /*__DELETED_FRAGMENT__*/
        ui->btnIntervals       ->setVisible ( main_editable);
    }
}
/*------------------------------------------------------------------*/

void DialogProcessCmprs :: on_btnDiagramm1_clicked ()
{
    CalcMode = calcmodeNone;
    ui->stkDiagramms->setCurrentIndex (0);
}

void DialogProcessCmprs :: on_btnDiagramm2_clicked ()
{
    CalcMode = calcmodeNone;
    ui->stkDiagramms->setCurrentIndex (1);
}

void DialogProcessCmprs :: on_btnDiagramm3_clicked ()
{
    SetCalcModeE ();
}

void DialogProcessCmprs :: on_btnDiagramm4_clicked ()
{
    SetCalcModeFIC ();
}

void DialogProcessCmprs :: on_btnDiagramm0_clicked()
{
    SetCalcModeNone ();
}

/*------------------------------------------------------------------*/
void DialogProcessCmprs :: on_btnCalcFicOk_clicked ()
{
    // переход в режим отображения рассчитанных значений
    // и перерисовка
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

void DialogProcessCmprs :: on_btnCalcEOk_clicked ()
{
    // переход в режим отображения рассчитанных значений
    // и перерисовка
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

void DialogProcessCmprs :: on_btnCalcFicCancel_clicked ()
{
    SetCalcModeNone ();
}

void DialogProcessCmprs :: on_btnCalcECancel_clicked ()
{
    SetCalcModeNone ();
}
void DialogProcessCmprs :: on_btnCalcFicClose_clicked ()
{
    SetCalcModeNone ();
}
void DialogProcessCmprs :: on_btnCalcEClose_clicked ()
{
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/* http://www.cyberforum.ru/cpp-builder/thread1379987.html          */
/*------------------------------------------------------------------*/
QColor DialogProcessCmprs :: ContrastTextColor (const QColor &BackgroundColor)
{
    QColor result;
    double r, g, b;

    r = 0.3  * (double) BackgroundColor.red   ();
    g = 0.59 * (double) BackgroundColor.green ();
    b = 0.11 * (double) BackgroundColor.blue  ();

    result = (r+g+b+1.0) < 128.0 ? Qt::white : Qt::black;

    return result;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
QColor DialogProcessCmprs :: DifferentCurveColor (const QColor &aSrcColor)
{
    QColor result;

    int res_r = 0;
    int res_g = 0;
    int res_b = 0;


    int src_r = aSrcColor.red   ();
    int src_g = aSrcColor.green ();
    int src_b = aSrcColor.blue  ();
    char src_max_name = 'r';    int src_max_val = src_r;
    char src_min_name = 'r';    int src_min_val = src_r;

    if (src_g > src_max_val) {src_max_val = src_g; src_max_name = 'g';}
    if (src_g < src_min_val) {src_min_val = src_g; src_min_name = 'g';}
    if (src_b > src_max_val) {src_max_val = src_b; src_max_name = 'b';}
    if (src_b < src_min_val) {src_min_val = src_b; src_min_name = 'b';}

    int src_delta = src_max_val - src_min_val;
    if (src_delta > 25) // если есть заметная разница между цветами r, g, b
    {
        // то просто разворачиваем цвета по кругу
        res_r = src_b;
        res_g = src_r;
        res_b = src_g;
    }
    else // иначе (некий ч/б вариант)
    {
        // то просто делаем красный
        res_r = 255;
        res_g = 0;
        res_b = 0;
    }

    result = QColor (res_r, res_g, res_b);

    return result;
}
/*------------------------------------------------------------------*/
/* http://www.cyberforum.ru/qt/thread1323681.html                   */
/*------------------------------------------------------------------*/
QColor DialogProcessCmprs :: AutoColorForTrend ()
{
    QColor result;

//  static int last_idx = -1;

    int hue;
    int hue_max = 359;
    int step = hue_max / 7;

//  for (int i = 0; i <= maxH; i += step)
//      qDebug() << QColor::fromHsl(i, 255, 127).name();

//  last_idx ++ ;
//  hue = last_idx * step;
    ColorSelectCounter ++ ;
    hue = ColorSelectCounter * step;

//  if (hue > hue_max) {hue = 0; last_idx = -1;}
    if (hue > hue_max) {hue = 0; ColorSelectCounter = -1;}

    result = QColor :: fromHsl (hue, 200, 127);

    return result;
//  return Qt::blue;
}

/*------------------------------------------------------------------*/
/*    считывание из БД данных эксперимента, относящихся к образцу   */
/*------------------------------------------------------------------*/
bool DialogProcessCmprs :: GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec)
{
    // В данном методе считываются те данные образца и проведённого над ним эксперимента,
    // которые непосредственно содержатся в базе (и файловом архиве)
    // Кроме того, здесь же рассчитываются те параметры, для рассчёта которых не требуется
    // никаких дополнительных данных

    if (pMainObject == 0) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Cmprs metadata;
    metadata.CDATA.OBRAZEC_DATA = Obrazcy[obrazcy_list_idx];
    bool db_result = false;
    db_result = pMainObject->DBGetRecExperimentMetaDataByObrazec_Cmprs (&metadata);
    if (!db_result)
    {
//      pMainObject->ShowErr ("Ошибка при считывании данных!\nКод ошибки E2R61");
        return false;
    }
    // попутно заносим в структуру значение ID образца
//  pObrazec->ObrazecID =  Obrazcy[obrazcy_list_idx].ID;
    // также в описателе эксперимента есть информация о некоторых дополнительных параметрах, которые могут понадобиться, например, для отчёта
    pObrazec->GruntState       = metadata.CDATA.GRUNT_STATE;
    pObrazec->Equipment        = metadata.CDATA.EQUIPMENT  ;
//  pObrazec->ExperimentSchema = metadata.NN_KN_KD;
    pObrazec->DrenType         = metadata.DREN_TYPE;
    pObrazec->PressType        = metadata.PRESS_TYPE;
    pObrazec->ExperimentMode   = metadata.CDATA.DESCRIPTION;
    pObrazec->ObrazecDiameter  = metadata.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;
    pObrazec->ObrazecHeight    = metadata.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
    pObrazec->DATE             = metadata.CDATA.DATE;

    pObrazec->Obrazec_KPorist_0 = Obrazcy[obrazcy_list_idx].PORIST_E;    // значение e0 - начального коэффициента пористости, указанное в данных образца
    pObrazec->Obrazec_Beta      = metadata.BETA                     ;    // значение коэффициента Beta, указанное для образца при импорте данных эксперимента

    // считывание данных эксперимента из файла архива

    pObrazec->Src_Pressure.clear ();
    pObrazec->Src_Epsylon .clear ();
    pObrazec->Src_deltaH  .clear ();
    pObrazec->Src_PressureMax = 0.0;
    pObrazec->Src_EpsylonMax  = 0.0;
    pObrazec->Src_deltaHMax   = 0.0;

    pObrazec->Pressure.clear ();
    pObrazec->Epsylon .clear ();
    pObrazec->deltaH  .clear ();
    pObrazec->PressureMax = 0.0;
    pObrazec->EpsylonMax  = 0.0;
    pObrazec->deltaHMax   = 0.0;

    pObrazec->Eoed    .clear ();
//  pObrazec->EoedPref.clear ();
    pObrazec->KPorist .clear ();
    pObrazec->Ek      .clear ();
    pObrazec->m0      .clear ();
    pObrazec->EoedMax     = 0.0;
//  pObrazec->EoedPrefMax = 0.0;
    pObrazec->KPoristMax  = 0.0;

    QString filename_in_db = metadata.CDATA.DATASOURCE_SETTINGS01;
    pExperimentData->ReadFromArchiveFile (filename_in_db);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }
    QVector <DataPoint_OedometricCompression> *p_data = pExperimentData->GetData ();

//  pObrazec->FirstCTCPoint = -1;
/*
    pObrazec->PointIdx.append (-1 );
    pObrazec->Pressure.append (0.0);
    pObrazec->Epsylon .append (0.0);
    pObrazec->deltaH  .append (0.0);
*/
    TOneIntervalBorderPoint interval_border_point;

    interval_border_point.PointIdx = -1 ;
    interval_border_point.Pressure = 0.0;
    interval_border_point.Epsylon  = 0.0;
    interval_border_point.deltaH   = 0.0;
    pObrazec->IntervalBorderPoints_Original.append (interval_border_point);

    int step_curr = 0;
    int step_next = 0;

    // проход по всем точкам эксперимента и внесение в данные для обработки
    for (int i=0; i<p_data->count(); i++)
    {
        // сохранение всех точек исходных данных (например, для представления в отчёте)
        pObrazec->Src_Pressure.append (p_data->at(i).VerticalPress_kPa);
        pObrazec->Src_Epsylon .append (p_data->at(i).Epsylon1         );
//      pObrazec->Src_deltaH  .append (p_data->at(i).VerticalDeformation_mm);    // !!!ATT!!! в исходных данных поля VerticalDeformation_mm могут оказаться незаполненными
        pObrazec->Src_deltaH  .append (p_data->at(i).Epsylon1 * pObrazec->ObrazecHeight * 1000.0); // расчёт абс. деформации в мм через отн. деформацию и начальную высоту в м

        // для обработки нужны не все точки данных эксперимента, а
        // только точки на границах ступеней нагружения (шагов).
        // Ну и ещё начало и завершение эксперимента
        bool store_point = false;
        if (i >= (p_data->count()-1)) store_point = true ;
//      else if (i == 0)              store_point = true ;
        else
        {
            step_curr = p_data->at(i  ).StepNo;
            step_next = p_data->at(i+1).StepNo;
            if (step_next != step_curr) store_point = true ;
        }
        if (!store_point) continue;

        // собственно запись данных для обработки
/*
        pObrazec->PointIdx.append (i);
        pObrazec->Pressure.append (p_data->at(i).VerticalPress_kPa);
        pObrazec->Epsylon .append (p_data->at(i).Epsylon1         );
//      pObrazec->deltaH  .append (p_data->at(i).VerticalDeformation_mm);    // !!!ATT!!! в исходных данных поля VerticalDeformation_mm могут оказаться незаполненными
        pObrazec->deltaH  .append (p_data->at(i).Epsylon1 * pObrazec->ObrazecHeight * 1000.0); // расчёт абс. деформации в мм через отн. деформацию и начальную высоту в м
*/
        interval_border_point.PointIdx = i;
        interval_border_point.Pressure = p_data->at(i).VerticalPress_kPa;
        interval_border_point.Epsylon  = p_data->at(i).Epsylon1         ;
        interval_border_point.deltaH   = p_data->at(i).Epsylon1 * pObrazec->ObrazecHeight * 1000.0; // расчёт абс. деформации в мм через отн. деформацию и начальную высоту в м
        pObrazec->IntervalBorderPoints_Original.append (interval_border_point);
    }


    // копирование данных по границам интервалов из оригинального набора в текущий используемый
    if (pObrazec->IntervalBorderPoints_Current.count() <= 0)
    {
        // копирование данных по границам интервалов из оригинального набора в текущий используемый
        for (int i=0; i<pObrazec->IntervalBorderPoints_Original.count(); i++)
        {
            pObrazec->IntervalBorderPoints_Current.append (pObrazec->IntervalBorderPoints_Original.at(i));
        }
    }
    CopyCurrentIntervalBorderPointsToArrays (pObrazec);

    // нахождение максимальных значений Pressure и Epsylon
    for (int j=0; j<pObrazec->Pressure.size(); j++) if (pObrazec->Pressure.at(j) > pObrazec->PressureMax) pObrazec->PressureMax = pObrazec->Pressure.at(j);
    for (int j=0; j<pObrazec->Epsylon .size(); j++) if (pObrazec->Epsylon .at(j) > pObrazec->EpsylonMax ) pObrazec->EpsylonMax  = pObrazec->Epsylon .at(j);
    for (int j=0; j<pObrazec->deltaH  .size(); j++) if (pObrazec->deltaH  .at(j) > pObrazec->deltaHMax  ) pObrazec->deltaHMax   = pObrazec->deltaH  .at(j);
    for (int j=0; j<pObrazec->Src_Pressure.size(); j++) if (pObrazec->Src_Pressure.at(j) > pObrazec->Src_PressureMax) pObrazec->Src_PressureMax = pObrazec->Src_Pressure.at(j);
    for (int j=0; j<pObrazec->Src_Epsylon .size(); j++) if (pObrazec->Src_Epsylon .at(j) > pObrazec->Src_EpsylonMax ) pObrazec->Src_EpsylonMax  = pObrazec->Src_Epsylon .at(j);
    for (int j=0; j<pObrazec->Src_deltaH  .size(); j++) if (pObrazec->Src_deltaH  .at(j) > pObrazec->Src_deltaHMax  ) pObrazec->Src_deltaHMax   = pObrazec->Src_deltaH  .at(j);

    return true ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SlotOnTableClicked (int Row, int Column)
{
//  qDebug () << "----- 1 ----- : row=" << Row << ", Column=" << Column;

    // если клик был произведён на столбце с выбором цвета для состояния 0,
    // то производим выбор цвета
    if (Column == 0)
    {
        QColor curr_color = ui->tableWidget->item(Row, Column)->backgroundColor();
        QColor new_color  = QColorDialog::getColor (curr_color,this);

        if (new_color.isValid ())
        {
            ui->tableWidget->item(Row, Column)->setBackgroundColor (new_color);

            QColor text_color = ContrastTextColor (new_color);
            ui->tableWidget->item(Row, Column)->setForeground (QBrush(text_color));

            int  obrazec_idx = Obrazcy.at(Row).ID;

            // Считывание цвета отображения данных образца на графике
            if (obrazec_idx == ProcessData.USED_EXP.ExpID) ProcessData.USED_EXP.TrendColor = new_color;
        }

        SlotShowProcessedData ();
        SlotSelectionChanged ();
    }
}
/*------------------------------------------------------------------*/
/* Вызов ф-ции пересчёта Eoed ref при изменении Pref                */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SlotPrefChanged ()
{
    // защита от повторного рекурсивного вызова
    static bool is_running = false;
    if (is_running) return;
    is_running = true ;

//  ui->btnCalcPref->setText (QString::number (ui->spnCalcPref->value()));   убрать - использовалось только для отладки
    CalcParamsRef ();
    ShowCurrentCalcVals ();

    // сброс защиты от повторного вызова
    is_running = false;
}

/*------------------------------------------------------------------*/
/* Заполнение данными таблицы точек эксперимента (таблицы           */
/* ступеней, интелвалов) и отрисовка соответствующих линий на       */
/* расчётном графике                                                */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: ShowPointsDataInTableAndPlot ()
{
    // подготовительные действия: первоначальное удаление уже имеющегося графика
    if (GraphCalcEoed) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcEoed);
    GraphCalcEoed = 0;
    ui->pltCalc_EpsylonEoed->replot ();

    // подготовительные действия: проверка наличия выбранного эксперимента (образца)
    if ((SelectedGraphForCalcAll < 0) || (SelectedGraphForCalcAll >= GparhsForCalcAll.count()))
    {
        return;
    }

    // подготовительные действия: проверяем индекс выбранного эксперимента (образца)
//  int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    int sel_idx = IndexOfSelectedObrazec;
    if (sel_idx <  0                            ) return;
    if (sel_idx >= ProcessDataForObrazcy.count()) return;

    // подготовительные действия: проверяем общее число интервалов
    int n = ProcessDataForObrazcy[sel_idx].Epsylon.count ();
    if (ProcessDataForObrazcy[sel_idx].Pressure.count () < n) n = ProcessDataForObrazcy[sel_idx].Pressure.count ();
    if (ProcessDataForObrazcy[sel_idx].Eoed    .count () < n) n = ProcessDataForObrazcy[sel_idx].Eoed    .count ();

    // защита от повторного рекурсивного вызова
    static bool is_running = false;
    if (is_running) return;
    is_running = true ;

    // Заполнение таблицы данных по интервалам
//  ui->tblCalc->setSelectionMode (QAbstractItemView::NoSelection);
    ui->tblCalc->setSelectionMode (QAbstractItemView::SingleSelection);
    ui->tblCalc->resizeColumnsToContents ();
    ui->tblCalc->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tblCalc->horizontalHeader()->setStretchLastSection (true);
    // создание столбцов в таблице данных
    ui->tblCalc->setColumnCount (calctablecolCOUNT);
    // формирование заголовков таблицы данных
    QTableWidgetItem *newItem0 = new QTableWidgetItem(QString("№"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolNo        , newItem0);
    QTableWidgetItem *newItem1 = new QTableWidgetItem(QString("P i-1 (кПа)"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolPI_1      , newItem1);
    QTableWidgetItem *newItem2 = new QTableWidgetItem(QString("P i (кПа)"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolPI        , newItem2);
    QTableWidgetItem *newItem3 = new QTableWidgetItem(QString("ε i-1 (д.е.)"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolEPSYLONI_1, newItem3);
    QTableWidgetItem *newItem4 = new QTableWidgetItem(QString("ε i (д.е.)"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolEPSYLONI  , newItem4);
    QTableWidgetItem *newItem5 = new QTableWidgetItem(QString("e i-1 (д.е.)"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolKPORISTI_1, newItem5);
    QTableWidgetItem *newItem6 = new QTableWidgetItem(QString("e i (д.е.)"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolKPORISTI  , newItem6);
    QTableWidgetItem *newItem7 = new QTableWidgetItem(QString("Eoed (кПа)"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolEOED      , newItem7);
    QTableWidgetItem *newItem8 = new QTableWidgetItem(QString("Ek (кПа)"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolEK        , newItem8);
    QTableWidgetItem *newItem9 = new QTableWidgetItem(QString("m0 (кПа-1)"));
    ui->tblCalc->setHorizontalHeaderItem (calctablecolM0        , newItem9);
//  QTableWidgetItem *newItem6 = new QTableWidgetItem(QString("e (порист.) (д.е.)"));
//  ui->tblCalc->setHorizontalHeaderItem (6, newItem6);

    // скрываем вертикальный заголовок
    ui->tblCalc->verticalHeader()->setHidden (true);
    // делаем первые три столбца минимальной ширины
    ui->tblCalc->horizontalHeader()->resizeSection (0, 40);
//  ui->tblCalc->horizontalHeader()->resizeSection (1, 40);
//  ui->tblCalc->horizontalHeader()->resizeSection (2, 40);
    // первоначально очищаем таблицу данных
//  ui->tableWidget->clear ();
    ui->tblCalc->setRowCount (0);

    // заполнение таблицы данными по образцам
    for (int i=1; i<n; i++)
    {
        QString val;
        QTableWidgetItem *p_item[20];
        int col;

        // добавление новой строки в таблицу
        ui->tblCalc->insertRow (i-1);
        col = 0;

        for (col=0; col<calctablecolCOUNT; col++)
        {
            if (false); // просто для удобства форматирования

            // столбец 0 - порядковый номер строки в таблице и индикатор цвета,
            //             которым будет выводиться график соответствующего образца
            else if (col == calctablecolNo)
            {
                val = QString::number (i);
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 1 - P i-1
            else if (col == calctablecolPI_1)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Pressure.at(i-1));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 2 - P i
            else if (col == calctablecolPI)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Pressure.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 3 - Epsylon i-1
            else if (col == calctablecolEPSYLONI_1)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Epsylon.at(i-1));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 4 - Epsylon i
            else if (col == calctablecolEPSYLONI)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Epsylon.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 5 - Eoed
            else if (col == calctablecolEOED)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Eoed.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }
/*
            // столбец 6 - e (коэффициент пористости)
            else if (col == 6)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).KPorist.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }
*/
            // столбец e i-1 (коэффициент пористости)
            else if (col == calctablecolKPORISTI_1)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).KPorist.at(i-1));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
            }

            // столбец e i (коэффициент пористости)
            else if (col == calctablecolKPORISTI)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).KPorist.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
            }


            // столбец 7 - Ek (компрессионный модуль деформации)
            else if (col == calctablecolEK)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Ek.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 8 - m0 (коэффициент сжимаемости)
            else if (col == calctablecolM0)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).m0.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            else break;

        } // end for col

    } // end for row


    // создание графиков диаграмм
    QVector <double> e_oed_x;
    QVector <double> e_oed_y;
    for (int i=1; i<n; i++)
    {
        double x_1 = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i-1);
        double x   = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i  );
        double y_1 = ProcessDataForObrazcy.at(sel_idx).Eoed    .at(i-1);
        double y   = ProcessDataForObrazcy.at(sel_idx).Eoed    .at(i  );

        Q_UNUSED (y_1)

        if (x_1 >= x) continue;

        if (i == 1)
        {
            e_oed_x.append (x_1);
            e_oed_y.append (y  );
        }

        e_oed_x.append (x);
        e_oed_y.append (y);
    }

    GraphCalcEoed = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis2);
    GraphCalcEoed ->setData (e_oed_x, e_oed_y);
    GraphCalcEoed->setPen (QColor(Qt::darkGray));
    GraphCalcEoed->setLineStyle (QCPGraph::lsStepRight);
    GraphCalcEoed->setName ("Eoed(p)");
    ui->pltCalc_EpsylonEoed->yAxis2->setRange (0.0, (ProcessDataForObrazcy.at(sel_idx).EoedMax * 1.5));

    // move bars above graphs and grid below bars:
    ui->pltCalc_EpsylonEoed->addLayer("abovemain", ui->pltCalc_EpsylonEoed->layer("main"), QCustomPlot::limAbove);
    ui->pltCalc_EpsylonEoed->addLayer("belowmain", ui->pltCalc_EpsylonEoed->layer("main"), QCustomPlot::limBelow);
    GraphCalcEoed->setLayer("abovemain");
    ui->pltCalc_EpsylonEoed->xAxis->grid()->setLayer("belowmain");
    ui->pltCalc_EpsylonEoed->yAxis->grid()->setLayer("belowmain");

    // сброс защиты от повторного вызова
    is_running = false;

    return;
}
/*------------------------------------------------------------------*/
/* Выбор в таблице интервалов того, для которого по умолчанию       */
/* берутся в отчёт значения Eoed, Ek, m0 и др.                      */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SelectDefaultInterval ()
{
    // поиск интервала, имеющего границы по умолчанию (100..200 кПа)
    // и,
    // если такой есть, то отметка этого интервала
    // в таблице, чтобы был рассчитан Eoed
    int default_interval_idx = 0;

    // подготовительные действия: проверяем индекс выбранного эксперимента (образца)
//  int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    int sel_idx = IndexOfSelectedObrazec;
    if (sel_idx <  0                            ) return;
    if (sel_idx >= ProcessDataForObrazcy.count()) return;

    // подготовительные действия: находим общее число интервалов
    int n = ProcessDataForObrazcy[sel_idx].Pressure.count ();

    for (int i=1; i<n; i++)
    {
        double x_1 = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i-1);
        double x   = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i  );
        double delta = 5.0;
        if ((x_1 >= (DEFAULT_INTERVAL_P_BEGIN_KPA - delta)) && (x_1 <= (DEFAULT_INTERVAL_P_BEGIN_KPA + delta)) &&    // нижняя  граница - 100 кПа и
            (x   >= (DEFAULT_INTERVAL_P_END_KPA   - delta)) && (x   <= (DEFAULT_INTERVAL_P_END_KPA   + delta))  )    // верхняя граница - 200 кПа
        {
            default_interval_idx = i - 1;
            break;
        }
    }
    // отметка в таблице интервала по умолчанию (100-200 кПа), если такой был найден
    if ((default_interval_idx >= 0) && (default_interval_idx < ui->tblCalc->rowCount()))
    {
        ui->tblCalc->selectRow (default_interval_idx);
    }

    return;
}

/*------------------------------------------------------------------*/
/* Расчёт значения EoedK автоматически (по умолчанию)               */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: CalcEoedK_Auto ()
{
//  TMathMethods math_methods;

    // подготовительные действия: проверяем индекс выбранного эксперимента (образца)
//  int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    int sel_idx = IndexOfSelectedObrazec;
    if (sel_idx <  0                            ) return;
    if (sel_idx >= ProcessDataForObrazcy.count()) return;

    // сброс результата перед началом расчёта
    NewCalcVal_EoedK      = TVoidValueWork::GetValue ();
    NewCalcVal_Epsylon1ZG = TVoidValueWork::GetValue ();
    NewCalcVal_Epsylon1A  = TVoidValueWork::GetValue ();

    // определение точки, соответствующей бытовому давлению
    double sigma_zg = SigmaZGravity_MPa * 1000.0;    // МПа переводится в КПа
    double epsylon_zg;
    int zg_idx = -1;

    double deriv_curr = 0.0;
/*
    int n = ProcessDataForObrazcy[sel_idx].Epsylon.count ();
    if (ProcessDataForObrazcy[sel_idx].Pressure.count () < n) n = ProcessDataForObrazcy[sel_idx].Pressure.count ();

    double epsylon [n];
    double sigma   [n];
    int j = 0;
    for (int i=0; i<n; i++)
    {
        epsylon [j] = ProcessDataForObrazcy[sel_idx].Epsylon  [i];
        sigma   [j] = ProcessDataForObrazcy[sel_idx].Pressure [i];
        j ++ ;
    }
    int calc_points_count = j;

    math_methods.SetDataPointArray (sigma, epsylon, calc_points_count);

//  epsylon_zg = math_methods.PPA_CalcFunction (sigma_zg);    // Кусочно-полиномиальная аппроксимация
    math_methods.SplInt_Recalc ();
    epsylon_zg = math_methods.SplInt_CalcFunction (sigma_zg);    // Сплайн-интерполяция
*/
    if (pSmoothedCalcExperimentData == 0) return;

    // Способ, которым производится аппроксимация зависит от значения переменной ApproxType:
    //     approxtypeLINEAR = 0,    ///< Линейная интерполяция между точками
    //     approxtypePPA    = 1,    ///< Кусочно-полиномиальная аппроксимация между точками
    //     approxtypeSplInt = 2,    ///< Интерполяция кубическим сплайном
    if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR)
    {
        epsylon_zg  = pSmoothedCalcExperimentData->LinInt_CalcFunction   (sigma_zg);
        deriv_curr  = pSmoothedCalcExperimentData->LinInt_CalcDerivation (sigma_zg);
    }
    else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA)
    {
        epsylon_zg  = pSmoothedCalcExperimentData->PPA_CalcFunction    (sigma_zg);
        deriv_curr  = pSmoothedCalcExperimentData->PPA_CalcDerivation  (sigma_zg);
    }
    else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT)
    {
        pSmoothedCalcExperimentData->SplInt_Recalc ();
        epsylon_zg  = pSmoothedCalcExperimentData->SplInt_CalcFunction   (sigma_zg);
        deriv_curr  = pSmoothedCalcExperimentData->SplInt_CalcDerivation (sigma_zg);
    }
    else
    {
        epsylon_zg  = pSmoothedCalcExperimentData->LinInt_CalcFunction   (sigma_zg);
        deriv_curr  = pSmoothedCalcExperimentData->LinInt_CalcDerivation (sigma_zg);
    }





    NewCalcVal_Epsylon1ZG = epsylon_zg;

    CalcEoedKManual_Point2_Sigma   = sigma_zg  ;
    CalcEoedKManual_Point2_Epsylon = epsylon_zg;

/*
    { // DEBUG Тестовый вывод графика аппроксимированного значения epsylon (P)
      // Это делается для проверки правильности работы алгоритма аппроксимации
    double x0, xk;
    QVector <double> x, y;
    x0 = 0.0;
    xk = ProcessDataForObrazcy[sel_idx].PressureMax;
    for (int i=0; i<100; i++)
    {
        double x_cur, y_cur;
        x_cur = x0 + (xk-x0) / 100.0 * i;
        y_cur = math_methods.PPA_CalcFunction (x_cur);    // Кусочно-полиномиальная аппроксимация
        x.append (x_cur);
        y.append (y_cur);
    }
    QCPGraph *debug_graph_approx1 = ui->pltCalc_EpsylonEoedK->addGraph ();
    debug_graph_approx1->setData (x, y);
    QPen pen (QBrush(), 2);
    pen.setColor (Qt::yellow);
    debug_graph_approx1->setPen (pen);
    ui->pltCalc_EpsylonEoedK->replot ();
    }
*/
/*
    { // DEBUG Тестовый вывод графика аппроксимированного значения epsylon (P)
      // Это делается для проверки правильности работы алгоритма аппроксимации
    math_methods.SplInt_Recalc ();
    double x0, xk;
    QVector <double> x, y;
    x0 = 0.0;
    xk = ProcessDataForObrazcy[sel_idx].PressureMax;
    for (int i=0; i<100; i++)
    {
        double x_cur, y_cur;
        x_cur = x0 + (xk-x0) / 100.0 * i;
        y_cur = math_methods.SplInt_CalcFunction (x_cur);    // Сплайн-интерполяция
        x.append (x_cur);
        y.append (y_cur);
    }
    QCPGraph *debug_graph_approx2 = ui->pltCalc_EpsylonEoedK->addGraph ();
    debug_graph_approx2->setData (x, y);
    QPen pen (QBrush(), 2);
    pen.setColor (Qt::green);
    debug_graph_approx2->setPen (pen);
    ui->pltCalc_EpsylonEoedK->replot ();
    }
*/
/*
    { // DEBUG Тестовая отрисовка линий к точке бытового давления
    QVector <double> x_h, y_h;
    QVector <double> x_v, y_v;
    QPen pen (QBrush(), 2);
    x_v.append (SigmaZGravity_MPa * 1000.0);    y_v.append (0.0                  );
    x_v.append (SigmaZGravity_MPa * 1000.0);    y_v.append (NewCalcVal_Epsylon1ZG);
    QCPGraph *debug_sigmazg_vertical = ui->pltCalc_EpsylonEoedK->addGraph ();
    debug_sigmazg_vertical->setData (x_v, y_v);
    pen.setColor (Qt::blue);
    debug_sigmazg_vertical->setPen (pen);
    x_h.append (0.0                       ); y_h.append (NewCalcVal_Epsylon1ZG);
    x_h.append (SigmaZGravity_MPa * 1000.0); y_h.append (NewCalcVal_Epsylon1ZG);
    QCPGraph *debug_sigmazg_horizontal = ui->pltCalc_EpsylonEoedK->addGraph ();
    debug_sigmazg_horizontal->setData (x_h, y_h);
    pen.setColor (Qt::blue);
    debug_sigmazg_horizontal->setPen (pen);

    debug_sigmazg_vertical  ->removeFromLegend ();
    debug_sigmazg_horizontal->removeFromLegend ();

    ui->pltCalc_EpsylonEoedK->replot ();
    }
*/
/*
    // нахождение параметров касательной к компрессионной
    // кривой в точке, соответствующей бытовому давлению
//  double deriv_curr = math_methods.PPA_CalcDerivation (CalcEoedKManual_Point2_Sigma);
    double deriv_curr = math_methods.SplInt_CalcDerivation (CalcEoedKManual_Point2_Sigma);
*/
    // расчёт значения EoedK и
    // нахождение пересечения касательной с осю Epsylon
    // Из формулы 6 (п 10.5) ГОСТ 12248.4-2020 следует, что
    // EoedK и будет являться величиной производной компрессионной
    // кривой в точке, соответствующей SigmaZG.
    // Однако, точку A пересечения касательной с осью Epsylon
    // всё равно находим и запоминаем для того, чтобы проще было
    // воиспроизводить касательную на графике и чтобы проще было
    // переходить к ручному заданию касательной.
    double epsylon_a = epsylon_zg - sigma_zg * deriv_curr;
    NewCalcVal_Epsylon1A = epsylon_a;
    CalcEoedKManual_Point1_Sigma   = 0.0;
    CalcEoedKManual_Point1_Epsylon = epsylon_a;

    double d_epsylon = CalcEoedKManual_Point2_Epsylon - CalcEoedKManual_Point1_Epsylon;
    if (d_epsylon < 1.0e-7) TVoidValueWork::SetNoValue (NewCalcVal_EoedK);
//  else                    NewCalcVal_EoedK = (CalcEoedKManual_Point2_Epsylon - CalcEoedKManual_Point1_Sigma) / d_epsylon;
    else                    NewCalcVal_EoedK = (CalcEoedKManual_Point2_Sigma   - CalcEoedKManual_Point1_Sigma) / d_epsylon;

    return;
}

/*------------------------------------------------------------------*/
/* Отрисовка линий расчёта EoedK на расчётном графике EoedK         */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: ShowEoedKAuxLinesInCalcPlot ()
{
    double e_oed_kas_p1_eps   = CalcEoedKManual_Point1_Epsylon;
    double e_oed_kas_p2_eps   = CalcEoedKManual_Point2_Epsylon;
    double e_oed_kas_p1_sigma = CalcEoedKManual_Point1_Sigma  ;
    double e_oed_kas_p2_sigma = CalcEoedKManual_Point2_Sigma  ;

    if (
        TVoidValueWork::HasValue (e_oed_kas_p1_eps  ) &&
        TVoidValueWork::HasValue (e_oed_kas_p2_eps  ) &&
        TVoidValueWork::HasValue (e_oed_kas_p1_sigma) &&
        TVoidValueWork::HasValue (e_oed_kas_p2_sigma) &&
        ((e_oed_kas_p2_sigma - e_oed_kas_p1_sigma) > 1.0e-7)
        )
    {
        double k_a = (e_oed_kas_p2_eps   - e_oed_kas_p1_eps  ) /
                     (e_oed_kas_p2_sigma - e_oed_kas_p1_sigma) ;
        double k_b = e_oed_kas_p1_eps;
        double sigma_min   = ui->pltCalc_EpsylonEoedK->xAxis->range ().lower;
        double sigma_max   = ui->pltCalc_EpsylonEoedK->xAxis->range ().upper;
        double epsylon_min = ui->pltCalc_EpsylonEoedK->yAxis->range ().lower;
        double epsylon_max = ui->pltCalc_EpsylonEoedK->yAxis->range ().upper;
        QVector <double> e_tangent_x;
        QVector <double> e_tangent_y;
        int j_max = 100;
        double d_sigma = (sigma_max - sigma_min) / j_max;
        for (int j=0; j<j_max; j++)
        {
            double curr_sigma   = sigma_min + d_sigma * j;
            double curr_epsylon = curr_sigma * k_a + k_b;
            if (curr_epsylon < epsylon_min) continue;
            if (curr_epsylon > epsylon_max) continue;
            e_tangent_x.append (curr_sigma  );
            e_tangent_y.append (curr_epsylon);
        }
        QCPGraph *gr_tangent = ui->pltCalc_EpsylonEoedK->addGraph (ui->pltCalc_EpsylonEoedK->xAxis, ui->pltCalc_EpsylonEoedK->yAxis);
        gr_tangent->setData (e_tangent_x, e_tangent_y);
        gr_tangent->setName ("Касат. в σ = σzg");

        // установка цвета графику выбранного эксперимента
//      QPen   pen (QBrush(), 2);
        QPen   pen = gr_tangent->pen ();
        QColor eoed_curve_color = ui->tableWidget->item (IndexOfSelectedObrazec, 0)->backgroundColor ();
        pen.setColor (DifferentCurveColor (eoed_curve_color));
        gr_tangent->setPen (pen);

        { // отрисовка точки, соответствующей бытовому давлению
        QVector <double> x_zg, y_zg;

        QPen pen (QBrush(), 2);
        pen.setColor (Qt::blue);

        x_zg.append (SigmaZGravity_MPa * 1000.0);    // МПа переводится в КПа
        y_zg.append (NewCalcVal_Epsylon1ZG);
        QCPGraph *p_gr_zg_point = ui->pltCalc_EpsylonEoedK->addGraph ();
        p_gr_zg_point->setData (x_zg, y_zg);
//      p_gr_zg_point->setName ("σ zg");
        p_gr_zg_point->removeFromLegend ();
        p_gr_zg_point->setLineStyle (QCPGraph::lsNone);    // убираем линии
        p_gr_zg_point->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
        p_gr_zg_point->setPen (pen);

        QVector <double> x_h, y_h;
        QVector <double> x_v, y_v;
        x_v.append (SigmaZGravity_MPa * 1000.0);    y_v.append (0.0                  );
        x_v.append (SigmaZGravity_MPa * 1000.0);    y_v.append (NewCalcVal_Epsylon1ZG);
        QCPGraph *debug_sigmazg_vertical = ui->pltCalc_EpsylonEoedK->addGraph ();
        debug_sigmazg_vertical->setData (x_v, y_v);
        debug_sigmazg_vertical->setPen (pen);
        x_h.append (0.0                       ); y_h.append (NewCalcVal_Epsylon1ZG);
        x_h.append (SigmaZGravity_MPa * 1000.0); y_h.append (NewCalcVal_Epsylon1ZG);
        QCPGraph *debug_sigmazg_horizontal = ui->pltCalc_EpsylonEoedK->addGraph ();
        debug_sigmazg_horizontal->setData (x_h, y_h);
        debug_sigmazg_horizontal->setPen (pen);

//      debug_sigmazg_vertical  ->removeFromLegend ();
        debug_sigmazg_vertical  ->setName ("σ zg");
        debug_sigmazg_horizontal->removeFromLegend ();

        }


        ui->pltCalc_EpsylonEoedK->replot ();
    }
}

// Отображение текущих значений, участвующих в расчёте EoedK
void DialogProcessCmprs :: ShowEoedKCalcValues ()
{
    ui->lblEoedKCalcVal_SigmaZG  ->setText (QString :: number (SigmaZGravity_MPa * 1000.0));    // МПа переводится в КПа
    ui->lblEoedKCalcVal_EpsylonA ->setText (QString :: number (NewCalcVal_Epsylon1A ));
    ui->lblEoedKCalcVal_EpsylonZG->setText (QString :: number (NewCalcVal_Epsylon1ZG));
    ui->lblEoedKCalcVal_EoedK    ->setText (QString :: number (NewCalcVal_EoedK     ));
}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/*   нахождение значений расчётных параметров, то есть, собственно  */
/*  обработка, а также подсчёт различных координат для отображения  */
/*  результатов на графиках                                         */
/*------------------------------------------------------------------*/
bool DialogProcessCmprs :: CalcParams ()
{
    bool result = false;

//  NewCalcVal_Eoed = -1.0;
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_Eoed);

    if (GraphCalcEoed) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcEoed);
    GraphCalcEoed = 0;
    ui->pltCalc_EpsylonEoed->replot ();

    if ((SelectedGraphForCalcAll < 0) || (SelectedGraphForCalcAll >= GparhsForCalcAll.count()))
    {
        return false;
    }

    int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    if (sel_idx <  0                            ) return false;
    if (sel_idx >= ProcessDataForObrazcy.count()) return false;

    int n = ProcessDataForObrazcy[sel_idx].Epsylon.count ();
    if (ProcessDataForObrazcy[sel_idx].Pressure.count () < n) n = ProcessDataForObrazcy[sel_idx].Pressure.count ();
    if (ProcessDataForObrazcy[sel_idx].Eoed    .count () < n) n = ProcessDataForObrazcy[sel_idx].Eoed    .count ();
/*
    ESecLine_X1 = 0.0;
    ESecLine_Y1 = 0.0;
*/
    // Заполнение таблицы данных по интервалам
//  ui->tblCalc->setSelectionMode (QAbstractItemView::NoSelection);
    ui->tblCalc->setSelectionMode (QAbstractItemView::SingleSelection);
    ui->tblCalc->resizeColumnsToContents ();
    ui->tblCalc->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tblCalc->horizontalHeader()->setStretchLastSection (true);
    // создание столбцов в таблице данных
    ui->tblCalc->setColumnCount (10);
    // формирование заголовков таблицы данных
    QTableWidgetItem *newItem0 = new QTableWidgetItem(QString("№"));
    ui->tblCalc->setHorizontalHeaderItem (0, newItem0);
    QTableWidgetItem *newItem1 = new QTableWidgetItem(QString("P i-1 (кПа)"));
    ui->tblCalc->setHorizontalHeaderItem (1, newItem1);
    QTableWidgetItem *newItem2 = new QTableWidgetItem(QString("P i (кПа)"));
    ui->tblCalc->setHorizontalHeaderItem (2, newItem2);
    QTableWidgetItem *newItem3 = new QTableWidgetItem(QString("ε i-1 (д.е.)"));
    ui->tblCalc->setHorizontalHeaderItem (3, newItem3);
    QTableWidgetItem *newItem4 = new QTableWidgetItem(QString("ε i (д.е.)"));
    ui->tblCalc->setHorizontalHeaderItem (4, newItem4);
    QTableWidgetItem *newItem5 = new QTableWidgetItem(QString("Eoed (кПа)"));
    ui->tblCalc->setHorizontalHeaderItem (5, newItem5);
    QTableWidgetItem *newItem6 = new QTableWidgetItem(QString("e (порист.) (д.е.)"));
    ui->tblCalc->setHorizontalHeaderItem (6, newItem6);
    QTableWidgetItem *newItem7 = new QTableWidgetItem(QString("Ek (кПа)"));
    ui->tblCalc->setHorizontalHeaderItem (7, newItem7);
    QTableWidgetItem *newItem8 = new QTableWidgetItem(QString("m0 (кПа-1)"));
    ui->tblCalc->setHorizontalHeaderItem (8, newItem8);
    // скрываем вертикальный заголовок
    ui->tblCalc->verticalHeader()->setHidden (true);
    // делаем первые три столбца минимальной ширины
    ui->tblCalc->horizontalHeader()->resizeSection (0, 40);
//  ui->tblCalc->horizontalHeader()->resizeSection (1, 40);
//  ui->tblCalc->horizontalHeader()->resizeSection (2, 40);
    // первоначально очищаем таблицу данных
//  ui->tableWidget->clear ();
    ui->tblCalc->setRowCount (0);

    // заполнение таблицы данными по образцам
    for (int i=1; i<n; i++)
    {
        QString val;
        QTableWidgetItem *p_item[20];
        int col;

        // добавление новой строки в таблицу
        ui->tblCalc->insertRow (i-1);
        col = 0;

        for (col=0; col<20; col++)
        {
            if (false); // просто для удобства форматирования

            // столбец 0 - порядковый номер строки в таблице и индикатор цвета,
            //             которым будет выводиться график соответствующего образца
            else if (col == 0)
            {
                val = QString::number (i);
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 1 - P i-1
            else if (col == 1)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Pressure.at(i-1));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 2 - P i
            else if (col == 2)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Pressure.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 3 - Epsylon i-1
            else if (col == 3)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Epsylon.at(i-1));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 4 - Epsylon i
            else if (col == 4)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Epsylon.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 5 - Eoed
            else if (col == 5)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Eoed.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 6 - e (коэффициент пористости)
            else if (col == 6)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).KPorist.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 7 - Ek (компрессионный модуль деформации)
            else if (col == 7)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Ek.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 8 - m0 (коэффициент сжимаемости)
            else if (col == 8)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).m0.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            else break;

        } // end for col

    } // end for row




    // создание графиков диаграмм
    QVector <double> e_oed_x;
    QVector <double> e_oed_y;
    for (int i=1; i<n; i++)
    {
        double x_1 = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i-1);
        double x   = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i  );
        double y_1 = ProcessDataForObrazcy.at(sel_idx).Eoed    .at(i-1);
        double y   = ProcessDataForObrazcy.at(sel_idx).Eoed    .at(i  );

        Q_UNUSED (y_1)
/*
        e_oed_x.append (x_1 + (x - x_1) * 0.001);
        e_oed_y.append (y   - (y - y_1) * 0.001);

        e_oed_x.append (x);
        e_oed_y.append (y);
*/
/*
        e_oed_x.append (x_1);
        e_oed_y.append (0.0);

        e_oed_x.append (x_1 + (x - x_1) * 0.001);
        e_oed_y.append (y  );

        e_oed_x.append (x   - (x - x_1) * 0.001);
        e_oed_y.append (y);

        e_oed_x.append (x  );
        e_oed_y.append (0.0);
*/
        if (x_1 >= x) continue;

        if (i == 1)
        {
            e_oed_x.append (x_1);
            e_oed_y.append (y  );
        }

        e_oed_x.append (x);
        e_oed_y.append (y);
    }

    GraphCalcEoed = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis2);
//  GraphCalcEoed ->setData (ProcessDataForObrazcy.at(sel_idx).Pressure, ProcessDataForObrazcy.at(sel_idx).Eoed);
    GraphCalcEoed ->setData (e_oed_x, e_oed_y);
    GraphCalcEoed->setPen (QColor(Qt::darkGray));
//  GraphCalcEoed->setLineStyle (QCPGraph::lsStepLeft);
    GraphCalcEoed->setLineStyle (QCPGraph::lsStepRight);
//  GraphCalcEoed->setLineStyle (QCPGraph::lsImpulse);
    GraphCalcEoed->setName ("Eoed(p)");
    ui->pltCalc_EpsylonEoed->yAxis2->setRange (0.0, (ProcessDataForObrazcy.at(sel_idx).EoedMax * 1.5));

    // move bars above graphs and grid below bars:
    ui->pltCalc_EpsylonEoed->addLayer("abovemain", ui->pltCalc_EpsylonEoed->layer("main"), QCustomPlot::limAbove);
    ui->pltCalc_EpsylonEoed->addLayer("belowmain", ui->pltCalc_EpsylonEoed->layer("main"), QCustomPlot::limBelow);
    GraphCalcEoed->setLayer("abovemain");
    ui->pltCalc_EpsylonEoed->xAxis->grid()->setLayer("belowmain");
    ui->pltCalc_EpsylonEoed->yAxis->grid()->setLayer("belowmain");


    // поиск интервала, имеющего границы 100..200 кПа и,
    // если такой есть, то отметка этого интервала
    // в таблице, чтобы был рассчитан Eoed
    int interval_100_200 = 0;
    for (int i=1; i<n; i++)
    {
        double x_1 = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i-1);
        double x   = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i  );
        double delta = 5.0;
        if ((x_1 >= (100.0 - delta)) && (x_1 <= (100.0 + delta)) &&    // нижняя  граница - 100 кПа и
            (x   >= (200.0 - delta)) && (x   <= (200.0 + delta))  )    // верхняя граница - 200 кПа
        {
            interval_100_200 = i - 1;
            break;
        }
    }
    // отметка в таблице интервала 100-200 кПа, если такой был найден
    if ((interval_100_200 >= 0) && (interval_100_200 < ui->tblCalc->rowCount()))
    {
        ui->tblCalc->selectRow (interval_100_200);
    }

    return result;
}

#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* Обсчёт параметров, зависящих от Pref при изменении его значения  */
/*------------------------------------------------------------------*/
bool DialogProcessCmprs :: CalcParamsRef ()
{
    bool result = false;

    TVoidValueWork :: SetNoValue (NewCalcVal_Pref    );
    TVoidValueWork :: SetNoValue (NewCalcVal_Eoed_ref);
    TVoidValueWork :: SetNoValue (NewCalcVal_m       );

    NewCalcVal_Pref = ui->spnCalcPref->value ();
    if (GraphCalcPref        ) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcPref        );
    GraphCalcPref    = 0;
    if (GraphCalcEoedRef     ) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcEoedRef     );
    GraphCalcEoedRef = 0;
    if (GraphCalcEoedPowerFun) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcEoedPowerFun);
    GraphCalcEoedPowerFun = 0;
//  if (GraphPrefPolynom) ui->pltCalc_EpsylonEoed->removeGraph (GraphPrefPolynom);
//  GraphPrefPolynom = 0;
    ui->pltCalc_EpsylonEoed->replot ();

    if ((SelectedGraphForCalcAll < 0) || (SelectedGraphForCalcAll >= GparhsForCalcAll.count()))
    {
        return false;
    }

    QPen   pen (QBrush(), 2);

    QVector <double> p_ref_line_x;
    QVector <double> p_ref_line_y;

    p_ref_line_x.append (NewCalcVal_Pref);
    p_ref_line_x.append (NewCalcVal_Pref);
    p_ref_line_y.append (0.0);
    p_ref_line_y.append (ui->pltCalc_EpsylonEoed->yAxis2->range().upper);

    GraphCalcPref = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis2);
    GraphCalcPref ->setData (p_ref_line_x, p_ref_line_y);
    pen.setWidth (2);
    pen.setColor (QColor(Qt::green));
    GraphCalcPref->setPen (pen);
//  GraphCalcPref->removeFromLegend ();
    GraphCalcPref->setName (QString("Pref"));

    ui->pltCalc_EpsylonEoed->replot ();


    // аппроксимация графика epsylon (p)

    bool approx_result = ApproximateEpsylonByPoynomNearPointP (NewCalcVal_Pref);
    if (!approx_result) return false;

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    // Расчёт Eoed по Pref с использованием найденного аппроксимирующего полинома
    double deriv = PolynomDeriv (NewCalcVal_Pref);
    if      (deriv < 1.0e-10) TVoidValueWork::SetNoValue (NewCalcVal_Eoed_ref);
    else if (deriv > 1.0e+10) TVoidValueWork::SetNoValue (NewCalcVal_Eoed_ref);
    else                      NewCalcVal_Eoed_ref = 1.0 / deriv;
//  ui->lblCalcEoed_ref->setText (QString::number (NewCalcVal_Eoed_ref));
//  ShowValOnLabel (ui->lblCalcEoed_ref, NewCalcVal_Eoed_ref);

    // Расчёт параметра m - показателя степенной функции, аппроксимирующей
    // график Eoed при выбранном Pref и соответствующем Eoed_ref
    // Аппроксимирующая функция Eoed имеет вид Eoed(p) = Eoed_ref * (p/Pref) ^ m;

    // заполняем данные для расчёта показателя аппроксимирующей
    // функции степенной функции для Eoed
    TMathMethods MathMethods;
    int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    if (sel_idx <  0                            ) return false;
    if (sel_idx >= ProcessDataForObrazcy.count()) return false;

//  int n = (TimeMinSQRT.size() <= Epsylon.size()) ? TimeMinSQRT.size() : Epsylon.size();
    int n = (ProcessDataForObrazcy.at(sel_idx).Pressure.size() <= ProcessDataForObrazcy.at(sel_idx).Epsylon.size()) ? ProcessDataForObrazcy.at(sel_idx).Pressure.size() : ProcessDataForObrazcy.at(sel_idx).Epsylon.size();

    DataForEoedPowerFunApprox.ClearAll ();
    DataForEoedPowerFunApprox.Eoed_ref = NewCalcVal_Eoed_ref;
    DataForEoedPowerFunApprox.Pref     = NewCalcVal_Pref    ;
    for (int i=1; i<n; i++)
    {
        double p_i_1 = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i-1);
        double p_i   = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i  );
        double e_oed = ProcessDataForObrazcy.at(sel_idx).Eoed    .at(i  );
        if (p_i <= p_i_1) continue;

        TDataForEoedPowerFunApprox::TOneIntervalData interval;
        interval.P_prev = p_i_1;
        interval.P_curr = p_i  ;
        interval.E_oed  = e_oed;
        DataForEoedPowerFunApprox.Intervals.append (interval);
    }
    MathMethods.SetRangeX (1.0e-7, 1.0); // границы диапазона, в котором ищется величина m
    // установка функции, которая будет максимизироваться
//  MathMethods.SetFuncY (EoedPowerFunDeviation);
    MathMethods.SetFuncY (EoedPowerFunDeviationV2);
    // вызов метода поиска оптимального значения m
    double s;
    MathMethods.MaxYByX (NewCalcVal_m, s);
//  ui->lblCalcM->setText (QString::number (NewCalcVal_m));
    // отображение графика
    SlotShowEoedApproxPowerFun ();

    // отображение на графике вычисленного значения Eoed_ref
    QVector <double> e_oed_ref_line_x;
    QVector <double> e_oed_ref_line_y;

    e_oed_ref_line_x.append (NewCalcVal_Pref);
    e_oed_ref_line_x.append (ui->pltCalc_EpsylonEoed->xAxis->range().upper);
    e_oed_ref_line_y.append (NewCalcVal_Eoed_ref);
    e_oed_ref_line_y.append (NewCalcVal_Eoed_ref);

    GraphCalcEoedRef = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis2);
    GraphCalcEoedRef ->setData (e_oed_ref_line_x, e_oed_ref_line_y);
    pen.setWidth (2);
    pen.setColor (QColor(255, 0, 0, 127));
    GraphCalcEoedRef->setPen (pen);
//  GraphCalcEoedRef->removeFromLegend ();
    GraphCalcEoedRef->setName (QString("Eoed ref"));

    ui->pltCalc_EpsylonEoed->replot ();

    // отображение получившегося аппроксимирующего полинома графике
    SlotShowEpsylonApproxPref ();

    return result;
}

/*------------------------------------------------------------------*/
bool DialogProcessCmprs :: ApproximateEpsylonByPoynomNearPointP (double PVal)
{
    // аппроксимация графика epsylon (p)

    int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    if (sel_idx <  0                            ) return false;
    if (sel_idx >= ProcessDataForObrazcy.count()) return false;

//  qDebug () << "ApproximateEpsylonByPoynomNearPointP: " << "-1- " << "sel_idx = " << sel_idx;


//  int n = (TimeMinSQRT.size() <= Epsylon.size()) ? TimeMinSQRT.size() : Epsylon.size();
    int n = (ProcessDataForObrazcy.at(sel_idx).Pressure.size() <= ProcessDataForObrazcy.at(sel_idx).Epsylon.size()) ? ProcessDataForObrazcy.at(sel_idx).Pressure.size() : ProcessDataForObrazcy.at(sel_idx).Epsylon.size();

//  qDebug () << "ApproximateEpsylonByPoynomNearPointP: " << "-2- " << "n = " << n;

    double x_used [n];
    double y_used [n];
    double x_min = 0.0;
    double x_max = 0.0;

    // аппроксимируем данные текущего отрезка полиномом, для чего:

    /*const*/ int PolynomPower = 3; //2;

    int polynom_cnt = 0;
    int polynom_cnt_max = PolynomPower + 2;  // достаточное для аппроксимации количество точек
/*
    if (n < polynom_cnt_max) return false;
*/
    if      (n < 3              ) return false;
    else if (n < polynom_cnt_max) {PolynomPower = 2; polynom_cnt_max = n;}

//  qDebug () << "ApproximateEpsylonByPoynomNearPointP: " << "-3- " << "n = " << n;

    // находим интервал, к которому относится PVal и устанавливаем конец
    // этого интервала в качестве стартовой точки для заполнения массива
    // точек аппроксимации
    int i_left  = -1;    double p_left  = 0.0;
    int i_right = -1;    double p_right = 0.0;
    for (int i=1; i<n; i++)
    {
        double p   = ProcessDataForObrazcy.at(sel_idx).Pressure [i  ];
        double p_1 = ProcessDataForObrazcy.at(sel_idx).Pressure [i-1];
        if ((PVal >= p_1) && (PVal <= p))
        {
            i_left  = i;    p_left  = p;
            i_right = i;    p_right = p;
            break;
        }
    }

//  qDebug () << "ApproximateEpsylonByPoynomNearPointP: " << "-4- " << "left: " << "i = " << i_left << ", p=" << p_left << ", right: " << "i = " << i_right << ", p=" << p_right;

    // если не удалось найти интервал, к которому принадлежит PVal, то,
    // если это возможно, используем точки, находящиеся на крае, ближнем к PVal
    if ((i_left < 0) || (i_right < 0))
    {
        double pk = ProcessDataForObrazcy.at(sel_idx).Pressure [n-1];
        double p0 = ProcessDataForObrazcy.at(sel_idx).Pressure [0  ];

        if (PVal < p0)
        {
            i_left  = 0;    p_left  = p0;
            i_right = 0;    p_right = p0;
        }
        else if (PVal > pk)
        {
            i_left  = n-1;    p_left  = pk;
            i_right = n-1;    p_right = pk;
        }
    }

//  qDebug () << "ApproximateEpsylonByPoynomNearPointP: " << "-5- " << "left: " << "i = " << i_left << ", p=" << p_left << ", right: " << "i = " << i_right << ", p=" << p_right;

    // заполнение массивов точек, участвующих в аппроксимации Epsylon (P)
    // точки будут добавляться поочерёдно справа и слева от стартовой пока не наберётся
    // достаточное количество

    bool exit_flag = false;
    char curr_dir = 'R'; // начнётся поиск справа от PVal
    bool dir_enabled_left  = true;
    bool dir_enabled_right = true;

    while (!exit_flag)
    {
        if (curr_dir == 'R') // поиск точек справа от PVal
        {
            int i = i_right + 1;
            do
            {
                if (i >= n) {dir_enabled_right = false; break;} // запрещаем справа если дошли до правого края
                double p     = ProcessDataForObrazcy.at(sel_idx).Pressure [i  ];
                double eps   = ProcessDataForObrazcy.at(sel_idx).Epsylon  [i  ];
                double p_1   = ProcessDataForObrazcy.at(sel_idx).Pressure [i-1];
                double eps_1 = ProcessDataForObrazcy.at(sel_idx).Epsylon  [i-1];
                // если точка справа участвует в нормальном интервале (без выбросов), то записываем её
                if ((p_1 >= p_right) && (p > p_1))
                {
                    if (p_1 > p_right) // если и начало интервала ещё не было занесено, записываем и его
                    {
                        x_used [polynom_cnt] = p_1  ;
                        y_used [polynom_cnt] = eps_1;
                        polynom_cnt ++ ;
                        p_right = p_1;
                        i_right = i - 1;
                    }
                    x_used [polynom_cnt] = p  ;
                    y_used [polynom_cnt] = eps;
                    polynom_cnt ++ ;
                    p_right = p;
                    i_right = i;

                    break;
                }
                i++;
            } while (true);

        } // end if Right

        else if (curr_dir == 'L') // поиск точек слева от PVal
        {
            int i = i_left; // - 1;
            do
            {
                if (i <= 0) {dir_enabled_left = false; break;} // запрещаем слева если дошли до левого края
                double p     = ProcessDataForObrazcy.at(sel_idx).Pressure [i  ];
                double eps   = ProcessDataForObrazcy.at(sel_idx).Epsylon  [i  ];
                double p_1   = ProcessDataForObrazcy.at(sel_idx).Pressure [i-1];
                double eps_1 = ProcessDataForObrazcy.at(sel_idx).Epsylon  [i-1];
                // если точка слева участвует в нормальном интервале (без выбросов), то записываем её
                if ((p <= p_left) && (p > p_1))
                {
                    if (p_1 < p_left) // если и конец интервала ещё не был занесен, записываем и его
                    {
                        x_used [polynom_cnt] = p  ;
                        y_used [polynom_cnt] = eps;
                        polynom_cnt ++ ;
                        p_left = p;
                        i_left = i;
                    }
                    x_used [polynom_cnt] = p_1  ;
                    y_used [polynom_cnt] = eps_1;
                    polynom_cnt ++ ;
                    p_left = p_1;
                    i_left = i - 1;

                    break;
                }
                i--;
            } while (true);

        } // end if Right

        // если уже набрано достаточное количество точек для
        // аппроксимации, то прекращаем поиск
        if (polynom_cnt >= polynom_cnt_max) {break; exit_flag = true;} // exit_flag - на всякий случай

        // выбор следующего направления поиска
        if (curr_dir == 'L')
        {
            if      (dir_enabled_right) curr_dir = 'R';
            else if (dir_enabled_left ) curr_dir = 'L';
            // если некуда дальше искать ни влево ни вправо, то прекращаем поиск точек для аппроксимации
            else                        {break; exit_flag = true;} // exit_flag - на всякий случай
        }
        if (curr_dir == 'R')
        {
            if      (dir_enabled_left ) curr_dir = 'L';
            else if (dir_enabled_right) curr_dir = 'R';
            // если некуда дальше искать ни влево ни вправо, то прекращаем поиск точек для аппроксимации
            else                        {break; exit_flag = true;} // exit_flag - на всякий случай
        }

    }

//  qDebug () << "ApproximateEpsylonByPoynomNearPointP: " << "-6- " << "polynom_cnt = " << polynom_cnt;

    for (int i=0; i<polynom_cnt; i++)
    {
        double p = x_used [i];
        if (p > x_max) x_max = p;
        if (p < x_min) x_min = p;

        EpsApproxPmin = x_min;
        EpsApproxPmax = x_max;
    }

//  qDebug () << "ApproximateEpsylonByPoynomNearPointP: " << "-7- " << "EpsApproxPmin = " << EpsApproxPmin << ", EpsApproxPmax = " << EpsApproxPmax;

    // построение полинома заданной степени
    TMathMethods MathMethods;
    double coef   [PolynomPower+1];

    MathMethods.PolynomApproximation (polynom_cnt, (double *)x_used, (double *)y_used, PolynomPower, (double *)coef);

//  qDebug () << "ApproximateEpsylonByPoynomNearPointP: " << "-8- ";

    PolynomCoef.clear ();
    for (int j=0; j<=PolynomPower; j++) PolynomCoef.append (coef[j]); // когда глобальный вектор PolynomCoef задан, можно использовать функцию Polynom

//  qDebug () << "ApproximateEpsylonByPoynomNearPointP: " << "-9-";

    return true ;
}

/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SlotShowEpsylonApproxPref ()
{
    if (GraphCalcPrefPolynom) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcPrefPolynom);
    GraphCalcPrefPolynom = 0;
    ui->pltCalc_EpsylonEoed->replot ();

    if (!ui->chkShowEpsylonApproxPref->isChecked ()) return;

    // для того, чтобы в окне диалога можно было отобразить аппроксимирующий полином,
    // формируем точки его графика на рассматриваемом участке
    QVector <double> polynom_x;
    QVector <double> polynom_y;

    polynom_x.clear ();
    polynom_y.clear ();
    for (int i=0; i<100; i++)
    {
        double x, y;
        double x_min = EpsApproxPmin;
        double x_max = EpsApproxPmax;
        x = ((x_max - x_min) / 100.0) * i + x_min;

        y = Polynom (x);
        polynom_x.append (x);
        polynom_y.append (y);
    }

    GraphCalcPrefPolynom = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis);
    GraphCalcPrefPolynom ->setData (polynom_x, polynom_y);
    QPen   pen (QBrush(), 2);
    pen.setWidth (2);
    pen.setColor (QColor(Qt::gray));
    GraphCalcPrefPolynom->setPen (pen);
//  GraphPrefPolynom->removeFromLegend ();
    GraphCalcPrefPolynom->setName (QString("ε аппрокс. (при Pref=") + QString::number(NewCalcVal_Pref) + QString(" кПа)"));

    ui->pltCalc_EpsylonEoed->replot ();
}

/*------------------------------------------------------------------*/
void DialogProcessCmprs :: SlotShowEoedApproxPowerFun ()
{
    if (GraphCalcEoedPowerFun) ui->pltCalc_EpsylonEoed->removeGraph (GraphCalcEoedPowerFun);
    GraphCalcEoedPowerFun = 0;
    ui->pltCalc_EpsylonEoed->replot ();

//  if (!ui->chkShowEpsylonApproxPref->isChecked ()) return;

    // для того, чтобы в окне диалога можно было отобразить аппроксимирующий полином,
    // формируем точки его графика на рассматриваемом участке
    QVector <double> x_data;
    QVector <double> y_data;

    x_data.clear ();
    y_data.clear ();
    for (int i=0; i<100; i++)
    {
        double x, y;
        double x_min = ui->pltCalc_EpsylonEoed->xAxis->range().lower;
        double x_max = ui->pltCalc_EpsylonEoed->xAxis->range().upper;
        x = ((x_max - x_min) / 100.0) * i + x_min;

        y = NewCalcVal_Eoed_ref * pow ((x / NewCalcVal_Pref), NewCalcVal_m);
        x_data.append (x);
        y_data.append (y);
    }

    GraphCalcEoedPowerFun = ui->pltCalc_EpsylonEoed->addGraph (ui->pltCalc_EpsylonEoed->xAxis, ui->pltCalc_EpsylonEoed->yAxis2);
    GraphCalcEoedPowerFun ->setData (x_data, y_data);
    QPen   pen (QBrush(), 2);
    pen.setWidth (2);
    pen.setColor (QColor(Qt::yellow));
    GraphCalcEoedPowerFun->setPen (pen);
//  GraphCalcEoedPowerFun->removeFromLegend ();
    GraphCalcEoedPowerFun->setName (QString("Eoed аппрокс. (при Pref=") + QString::number(NewCalcVal_Pref) + QString(" кПа)"));

    ui->pltCalc_EpsylonEoed->replot ();
}

/*------------------------------------------------------------------*/
void DialogProcessCmprs :: ShowReportPanel ()
{
    bool is_report = false;

    if ((!ProcessData.ReportFileName.isEmpty()) && (ProcessData.ReportFileName != "")) is_report = true ;

    ui->lbNolReportMsg        ->setVisible (!is_report);
    ui->btnReportCreate       ->setVisible (!is_report);

    ui->lblTitleReportFileName->setVisible ( is_report);
    ui->lblReportFileName     ->setVisible ( is_report);
    ui->btnReportView         ->setVisible ( is_report);
    ui->btnReportDelete       ->setVisible ( is_report);
    ui->btnReportNew          ->setVisible ( is_report);

    ui->lblReportFileName->setText (ProcessData.ReportFileName);
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsCmprs &argReportCmprs)
{
//  argReportCmprs.ClearData ();

    if (ProcessDataForObrazcy.count() < 1) return;
    if (!ProcessData.IsProcessed_Eoed () ) return;    // если ещё не рассчитаны параметры, то возврат

    int obrazec_idx_for_common_data = 0; // образец, из данных которого будут взяты некоторые общие данные для отчёта

    // Заполнение общих данных

    // выбираем образец, из данных которого будут взяты некоторые общие данные для отчёта
    // находим первый образец, используемый в вычислениях
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagAll) {obrazec_idx_for_common_data = i; break;}
    }
/*
    argReportCmprs.ExperimentMode   = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
    argReportCmprs.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
    argReportCmprs.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
    argReportCmprs.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
*/
    argReportCmprs.ExperimentCommonParams.Mode             = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
    argReportCmprs.ExperimentCommonParams.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
    argReportCmprs.ExperimentCommonParams.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
    argReportCmprs.ExperimentCommonParams.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
    argReportCmprs.ExperimentCommonParams.DATE             = ProcessDataForObrazcy[obrazec_idx_for_common_data].DATE;
    argReportCmprs.ExperimentCommonParams.SoilState        = ProcessDataForObrazcy[obrazec_idx_for_common_data].GruntState;

    // Заполнение данных текущей обработки

    // чтобы в отчёт передать изображение графика для отчёта (который в окне расчётов обычно не виден)
    // сначала делаем его видимым, потом копируем, потом снова скрываем
    {
        // чтобы учесть настройкм вывода графиков в отчётах, устанавливаем настройки и вывзываем перерисовку всего
        Report_Plot_Format.EpsylonDirection_Down = (argReportCmprs.AxisDir_Plot_Epsylon == reppltaxisdirDown);
        Report_Plot_Format.Pressure_Unit_MPa     = ((argReportCmprs.Format_Plot_Pressure.UnitName.toUpper() == "MPA") ||
                                                    (argReportCmprs.Format_Plot_Pressure.UnitName.toUpper() == "МПА")  );
        Report_Plot_Format.Legend                = argReportCmprs.Legend_Plot;
        Report_Plot_Format.LegendPos             = argReportCmprs.LegendPos_Plot;
        SlotShowProcessedData ();

        int cur_opened_page_index = ui->stkDiagramms->currentIndex();

        ui->stkDiagramms->setCurrentIndex (5);
        argReportCmprs.PlotEpsylonEoed = ui->pltReport_EpsylonEoed->toPixmap (ui->pltReport_EpsylonEoed->viewport().width(), ui->pltReport_EpsylonEoed->viewport().height(), 2.0);
        ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);

        ui->stkDiagramms->setCurrentIndex (0);
        argReportCmprs.PlotKPoristSigma = ui->pltReport_KPoristSigma->toPixmap (ui->pltReport_KPoristSigma->viewport().width(), ui->pltReport_KPoristSigma->viewport().height(), 2.0);

        ui->stkDiagramms->setCurrentIndex (1);
        argReportCmprs.PlottdeltaHSigma = ui->pltReport_dHSigma->toPixmap (ui->pltReport_dHSigma->viewport().width(), ui->pltReport_dHSigma->viewport().height(), 2.0);

        ui->stkDiagramms->setCurrentIndex (3);
        argReportCmprs.PlotExperimentSourceData = ui->pltReport_ExperimentSourceData->toPixmap (ui->pltReport_ExperimentSourceData->viewport().width(), ui->pltReport_ExperimentSourceData->viewport().height(), 2.0);
        argReportCmprs.PlotEoedK                = ui->pltReport_EoedK               ->toPixmap (ui->pltReport_EoedK               ->viewport().width(), ui->pltReport_EoedK               ->viewport().height(), 2.0);

        ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);
    }

    // Занесение конкретных данных по расчёту в отчётную структуру по компрессионному сжатию

    int sel_idx = -1;
    for (int i=0; i<UsingForCalc.count(); i++) { if (UsingForCalc[i]) {sel_idx = i; break;} }
    if (sel_idx <  0                            ) return;
    if (sel_idx >= ProcessDataForObrazcy.count()) return;

    TProcessDataForOneObrazec pr_data = ProcessDataForObrazcy.at (sel_idx);
    int n = pr_data.Pressure.count();
    if (n > pr_data.Epsylon .count()) n = pr_data.Epsylon .count();
    if (n > pr_data.KPorist .count()) n = pr_data.KPorist .count();
    if (n > pr_data.Eoed    .count()) n = pr_data.Eoed    .count();
    if (n > pr_data.m0      .count()) n = pr_data.m0      .count();
    argReportCmprs.Pressure.clear ();
    argReportCmprs.Epsylon .clear ();
    argReportCmprs.e_porist.clear ();
    argReportCmprs.DeltaH  .clear ();
    argReportCmprs.Eoed    .clear ();
    argReportCmprs.m0      .clear ();
    for (int i=0; i<n; i++)
    {
        argReportCmprs.Pressure.append (pr_data.Pressure.at(i));
        argReportCmprs.Epsylon .append (pr_data.Epsylon .at(i));
        argReportCmprs.DeltaH  .append (pr_data.Epsylon .at(i) * argReportCmprs.ExperimentCommonParams.ObrazecHeight);
        argReportCmprs.e_porist.append (pr_data.KPorist .at(i));
        argReportCmprs.Eoed    .append (pr_data.Eoed    .at(i));
        argReportCmprs.m0      .append (pr_data.m0      .at(i));
    }

    // сохранение исходных данных эксперимента в параметрах отчёта
    n = pr_data.Src_Pressure.count();
    if (n > pr_data.Src_Epsylon .count()) n = pr_data.Src_Epsylon .count();
    if (n > pr_data.Src_deltaH  .count()) n = pr_data.Src_deltaH  .count();
    argReportCmprs.Src_Pressure.clear ();
    argReportCmprs.Src_Epsylon .clear ();
    argReportCmprs.Src_DeltaH  .clear ();
    for (int i=0; i<n; i++)
    {
        argReportCmprs.Src_Pressure.append (pr_data.Src_Pressure.at(i));
        argReportCmprs.Src_Epsylon .append (pr_data.Src_Epsylon .at(i));
        argReportCmprs.Src_DeltaH  .append (pr_data.Src_deltaH  .at(i));
    }

    argReportCmprs.e_porist_0   = ProcessData.Porist_e0;
    argReportCmprs.Beta         = ProcessData.beta     ;

    argReportCmprs.Pressure_i_1 = ProcessData.Pi_1;
    argReportCmprs.Pressure_i   = ProcessData.Pi  ;
    argReportCmprs.Epsylon_i_1  = ProcessData.Epsyloni_1;
    argReportCmprs.Epsylon_i    = ProcessData.Epsyloni;
    argReportCmprs.DeltaH_i_1   = ProcessData.DeltaHi_1;
    argReportCmprs.DeltaH_i     = ProcessData.DeltaHi;
    argReportCmprs.e_porist_i_1 = ProcessData.Porist_ei_1;
    argReportCmprs.e_porist_i   = ProcessData.Porist_ei  ;

    argReportCmprs.Eoed_i       = ProcessData.Eoed;
    argReportCmprs.Ek_i         = ProcessData.Ek  ;
    argReportCmprs.m0_i         = ProcessData.m0  ;

    argReportCmprs.Pref         = ProcessData.Pref;
    argReportCmprs.Eoed_ref     = ProcessData.Eoed_ref;
    argReportCmprs.m            = ProcessData.m   ;

    argReportCmprs.SigmaZG      = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_SigmaZG);
    argReportCmprs.EpsylonZG    = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_EpsylonZG);
    argReportCmprs.EpsylonA     = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK_EpsylonA);
    argReportCmprs.EoedK        = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs :: EXTRA_PROPERTY_EoedK);

}
void DialogProcessCmprs :: on_btnReportCreate_clicked ()
{
    if (ProcessDataForObrazcy.count() < 1) return;

    pMainObject->MakeWithDialogReportOfProcess_Cmprs (pProbaDataModel, ProcessData);
    ShowReportPanel ();

#ifdef __DELETED_FRAGMENT__
    int obrazec_idx_for_common_data = 0; // образец, из данных которого будут взяты некоторые общие данные для отчёта

    // выбираем образец, из данных которого будут взяты некоторые общие данные для отчёта
    // находим первый образец, используемый в вычислениях
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagAll) {obrazec_idx_for_common_data = i; break;}
    }

//  if ((FCE_FC_E_Mode == fce_fc_eMODE_FCE) || (FCE_FC_E_Mode == fce_fc_eMODE_FC) || (FCE_FC_E_Mode == fce_fc_eMODE_E))
    {
#ifdef __DELETED_FRAGMENT__
/*
        TDataManager :: ReportParamsCommon.LaborNo       = Proba.PROBA_NAME;
        TDataManager :: ReportParamsCommon.Zakazchik     = Proba.SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION; // !!!ATT!!! временно вместо названия Заказчика по умолчанию используется описание объекта
//      TDataManager :: ReportParamsCommon.ObjectName    = Proba.SKVAZHINA_DATA.OBJECT_DATA.NAME;
//      TDataManager :: ReportParamsCommon.SkvazhinaName = Proba.SKVAZHINA_DATA.NAME;
        TDataManager :: ReportParamsCommon.ObjectName    = Proba.SKVAZHINA_DATA.OBJECT_DATA.NAME + "    " + Proba.SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION;
        TDataManager :: ReportParamsCommon.SkvazhinaName = Proba.SKVAZHINA_DATA.NAME             + "    " + Proba.SKVAZHINA_DATA.DESCRIPTION;
        TDataManager :: ReportParamsCommon.Deep          = Proba.DEEP;
        TDataManager :: ReportParamsCommon.GruntName     = Soil::nameByTypeID (Proba.GRUNT_TYPE);
        TDataManager :: ReportParamsCommon.GruntState    = ProcessDataForObrazcy[0].GruntState;
        TDataManager :: ReportParamsCommon.IGE           = QString::number (Proba.IGE_NO);
*/
        TDataManager :: ReportParamsCommon.ExperimentMode   = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        TDataManager :: ReportParamsCommon.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        TDataManager :: ReportParamsCommon.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
//      TDataManager :: ReportParamsCommon.ConsPressMpa  = 0.0;
        TDataManager :: ReportParamsCommon.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
/*
        TDataManager :: ReportParamsCommon.GruntParam[0].Value    = QString::number (Proba.RO_S);    // Ro_s
        TDataManager :: ReportParamsCommon.GruntParam[1].Value    = QString::number (Proba.RO  );    // Ro
        TDataManager :: ReportParamsCommon.GruntParam[2].Value    = QString::number (Proba.RO_D);    // Ro_d
        TDataManager :: ReportParamsCommon.GruntParam[3].Value    = QString::number (Proba.PORIST_N);    // n
        TDataManager :: ReportParamsCommon.GruntParam[4].Value    = QString::number (Proba.PORIST_E);    // e
        TDataManager :: ReportParamsCommon.GruntParam[5].Value    = QString::number (Proba.WLAZHN_W);    // W
//      TDataManager :: ReportParamsCommon.GruntParam[6].Value    = "";    // S_r
        TDataManager :: ReportParamsCommon.GruntParam[6].Value    = QString::number (Proba.GetS_r());    // S_r
        TDataManager :: ReportParamsCommon.GruntParam[7].Value    = QString::number (Proba.PLAST_IP);    // I_r
        TDataManager :: ReportParamsCommon.GruntParam[8].Value    = QString::number (Proba.PLAST_IL);    // I_L
        TDataManager :: ReportParamsCommon.GruntParam[9].Value    = "";    // I_om
*/
/*
        TDataManager :: ReportParamsCommon.RO   = QString::number (Proba.RO  );    // Ro
        TDataManager :: ReportParamsCommon.RO_D = QString::number (Proba.RO_D);    // Ro_d
        TDataManager :: ReportParamsCommon.RO_S = QString::number (Proba.RO_S);    // Ro_s

        TDataManager :: ReportParamsCommon.PORIST_N = QString::number (Proba.PORIST_N);    // PORIST_N
        TDataManager :: ReportParamsCommon.PORIST_E = QString::number (Proba.PORIST_E);    // PORIST_E

        TDataManager :: ReportParamsCommon.WLAZHN_NATUR  = QString::number (0.0); // QString::number (Proba.WLAZHN_G);    ///< Влажность (%) природная
        TDataManager :: ReportParamsCommon.WLAZHN_TEKUCH = QString::number (0.0); // QString::number (Proba.WLAZHN_W);    ///< Влажность (%) на границе текучести
        TDataManager :: ReportParamsCommon.WLAZHN_RASKAT = QString::number (0.0); // QString::number (Proba.WLAZHN_W);    ///< Влажность (%) на границе раскатывания

        TDataManager :: ReportParamsCommon.PLAST_IP = QString::number (Proba.PLAST_IP);    // число пластичности Ip
        TDataManager :: ReportParamsCommon.PLAST_IP = QString::number (Proba.PLAST_IL);    // показатель текучести IL

        TDataManager :: ReportParamsCommon.SKALN_SIGMA_SZH  = QString::number (Proba.SKALN_SIGMA_SZH );    // предел прочности скального грунта, сжатие
        TDataManager :: ReportParamsCommon.SKALN_SIGMA_RAST = QString::number (Proba.SKALN_SIGMA_RAST);    // предел прочности скального грунта, растяжение

        TDataManager :: ReportParamsCommon.AfterExperiment_W_NATUR  = QString::number (0.0);    // после эксперимента: влажность природная
        TDataManager :: ReportParamsCommon.AfterExperiment_W_WATER  = QString::number (0.0);    // после эксперимента: влажность водонасыщ.
        TDataManager :: ReportParamsCommon.AfterExperiment_RO_NATUR = QString::number (0.0);    // после эксперимента: влажность природная
        TDataManager :: ReportParamsCommon.AfterExperiment_RO_WATER = QString::number (0.0);    // после эксперимента: влажность водонасыщ.

        TDataManager :: ReportParamsCommon.GRAN_P10      = QString::number (Proba.GRAN_P10     );    // Гранулометрический состав (в %): > 10 мм
        TDataManager :: ReportParamsCommon.GRAN_10_5     = QString::number (Proba.GRAN_10_5    );    // Гранулометрический состав (в %): 10 - 5 мм
        TDataManager :: ReportParamsCommon.GRAN_5_2      = QString::number (Proba.GRAN_5_2     );    // Гранулометрический состав (в %): 5 - 2 мм
        TDataManager :: ReportParamsCommon.GRAN_2_1      = QString::number (Proba.GRAN_2_1     );    // Гранулометрический состав (в %): 2 - 1 мм
        TDataManager :: ReportParamsCommon.GRAN_1_05     = QString::number (Proba.GRAN_1_05    );    // Гранулометрический состав (в %): 1 - 0,5 мм
        TDataManager :: ReportParamsCommon.GRAN_05_025   = QString::number (Proba.GRAN_05_025  );    // Гранулометрический состав (в %): 0,5 - 0,25 мм
        TDataManager :: ReportParamsCommon.GRAN_025_01   = QString::number (Proba.GRAN_025_01  );    // Гранулометрический состав (в %): 0,25 - 0,10 мм
        TDataManager :: ReportParamsCommon.GRAN_01_005   = QString::number (Proba.GRAN_01_005  );    // Гранулометрический состав (в %): 0,10 - 0,05 мм
        TDataManager :: ReportParamsCommon.GRAN_005_001  = QString::number (Proba.GRAN_005_001 );    // Гранулометрический состав (в %): 0,05 - 0,01 мм
        TDataManager :: ReportParamsCommon.GRAN_001_0005 = QString::number (Proba.GRAN_001_0005);    // Гранулометрический состав (в %): 0,01-0,005 мм
        TDataManager :: ReportParamsCommon.GRAN_m0005    = QString::number (Proba.GRAN_m0005   );    // Гранулометрический состав (в %): < 0,005 мм
*/

        // чтобы в отчёт передать изображение графика для отчёта (который в окне расчётов обычно не виден)
        // сначала делаем его видимым, потом копируем, потом снова скрываем
        {
        int cur_opened_page_index = ui->stkDiagramms->currentIndex();

        ui->stkDiagramms->setCurrentIndex (5);
        TDataManager :: ReportParamsCmprs.PlotEpsylonEoed = ui->pltReport_EpsylonEoed->toPixmap (ui->pltReport_EpsylonEoed->viewport().width(), ui->pltReport_EpsylonEoed->viewport().height(), 2.0);
        ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);

        ui->stkDiagramms->setCurrentIndex (0);
        TDataManager :: ReportParamsCmprs.PlotKPoristSigma = ui->pltReport_KPoristSigma->toPixmap (ui->pltReport_KPoristSigma->viewport().width(), ui->pltReport_KPoristSigma->viewport().height(), 2.0);

        ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);
        }

        // Занесение конкретных данных по расчёту в отчётную структуру по компрессионному сжатию

        ClearReportParamsCmprs (&(TDataManager :: ReportParamsCmprs));    // первоначальная очистка отчётной структуры

        int sel_idx = -1;
        for (int i=0; i<UsingForCalc.count(); i++) { if (UsingForCalc[i]) {sel_idx = i; break;} }
        if (sel_idx <  0                            ) return;
        if (sel_idx >= ProcessDataForObrazcy.count()) return;

        TProcessDataForOneObrazec pr_data = ProcessDataForObrazcy.at (sel_idx);
        int n = pr_data.Pressure.count();
        if (n > pr_data.Epsylon .count()) n = pr_data.Epsylon .count();
        if (n > pr_data.Eoed    .count()) n = pr_data.Eoed    .count();
        for (int i=0; i<n; i++)
        {
            TDataManager::ReportParamsCmprs.Pressure.append (pr_data.Pressure.at(i));
            TDataManager::ReportParamsCmprs.Epsylon .append (pr_data.Epsylon .at(i));
            TDataManager::ReportParamsCmprs.Eoed    .append (pr_data.Eoed    .at(i));
        }

        TDataManager::ReportParamsCmprs.Pressure_i_1 = ProcessData.Pi_1;
        TDataManager::ReportParamsCmprs.Pressure_i   = ProcessData.Pi  ;
        TDataManager::ReportParamsCmprs.Eoed_i       = ProcessData.Eoed;
        TDataManager::ReportParamsCmprs.Pref         = ProcessData.Pref;
        TDataManager::ReportParamsCmprs.Eoed_ref     = ProcessData.Eoed_ref;
        TDataManager::ReportParamsCmprs.m            = ProcessData.m   ;

//      pMainObject->ReportDialog ();

        ReportParamsDialog_v2 p_dlg (0);
        p_dlg.SetReportDir (pMainObject->GetReportsDir());
        int dlg_result;
        dlg_result = p_dlg.exec ();
        if (dlg_result != QDialog::Accepted)
        {
//          ReportFileName = "";
            return;
        }
//      ReportFileName = p_dlg.GetReportFileName ();
        ProcessData.ReportFileName = p_dlg.GetReportFileName ();
        pMainObject->DBUpdReportFileName_Cmprs (&ProcessData);

        // здесь производится сохранение пути к каталогу отчётов.
        // SetLastReportDirPath занесёт путь в TDataManager::ReportParams.DefaultReportDir,
        // то есть, получится сохранение значения самого в себя. Но кроме этого метод также
        // сохранит значение в базе данных, благодаря чему путь восстановится при следующих
        // открытиях базы данных
//      pMainObject->SetLastReportDirPath (TDataManager::ReportParams.DefaultReportDir);
#endif /*__DELETED_FRAGMENT__*/

        ShowReportPanel ();
    }
#endif /*__DELETED_FRAGMENT__*/
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs::on_btnReportView_clicked()
{
//  QString reports_dir = TDataManager::ReportParams_OLD.ReportsDir.absolutePath ();
    QString reports_dir = pMainObject->GetReportsDirPath ();
    if (reports_dir.isEmpty())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", "Не удалось считать файл отчёта\nКод ошибки: 2200:0001");
        return;
    }
    if      (reports_dir.right(1) == "/" ) reports_dir = reports_dir.left(reports_dir.size()-1);
    else if (reports_dir.right(1) == "\\") reports_dir = reports_dir.left(reports_dir.size()-1);

    QFileInfo file_info (ProcessData.ReportFileName);
    QString rep_file_name     = file_info.fileName();
    QString rep_file_fullname = reports_dir + "/" + rep_file_name;

    QDesktopServices :: openUrl (QUrl(QString("file:///") + rep_file_fullname, QUrl::TolerantMode));
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs::on_btnReportDelete_clicked()
{
    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта?";
//  question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return;

    ProcessData.ReportFileName = "";
    pMainObject->DBDelReportFileName_Cmprs (&ProcessData);

    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: on_btnReportNew_clicked ()
{
    on_btnReportCreate_clicked ();
}
/*------------------------------------------------------------------*/
bool DialogProcessCmprs :: WasReportMade (QString &argReportFileName)
{
    if ((ProcessData.ReportFileName == "") || (ProcessData.ReportFileName.isEmpty()) || (ProcessData.ReportFileName == QString()))
    {
        argReportFileName = "";
        return false;
    }
    else
    {
        argReportFileName = ProcessData.ReportFileName;
        return true ;
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
double TRound :: y (double x)
{
    double result;
    double radius = Diameter / 2.0;
    double center = BeginPoint + radius;

    double d = x - center;
    if      (d >=  radius) result = 0.0;
    else if (d <= -radius) result = 0.0;
    else                   result = sqrt ((radius*radius) - (d*d));

    return result;
}
#endif /*__DELETED_FRAGMENT__*/
/*------------------------------------------------------------------*/


void DialogProcessCmprs::on_btnTest1_clicked()
{
    if (ui->stkDiagramms->currentIndex() != 5) ui->stkDiagramms->setCurrentIndex (5);
    else                                       ui->stkDiagramms->setCurrentIndex (4);
}
/*------------------------------------------------------------------*/



void DialogProcessCmprs::on_pushButton_clicked()
{
    //
}



/*------------------------------------------------------------------*/
/* функция и вспомогательные данные, используемые для расчёта       */
/* координаты времени, соответствующей заданному значению деформа-  */
/* ции. Поиск производится не по исходной выборке, а по аппроксими- */
/* рующему её полиному. Данная функция используются при аппроксима- */
/* ции линейных участков кривых                                     */
/*------------------------------------------------------------------*/
//static QVector <double> PolynomCoef;

//static double Polynom (double x)
double DialogProcessCmprs :: Polynom (double x)
{
    int n = PolynomCoef.size () - 1;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int i=0; i<=n; i++)
    {
        a     = PolynomCoef [i];
        y     = y + a * x_pow;
        x_pow = x_pow * x;
    }

    return y;
}

/* Функция, вычисляющая производную полинома */
//static double PolynomDeriv (double x)
double DialogProcessCmprs :: PolynomDeriv (double x)
{
    int n = PolynomCoef.size () - 1;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int i=1; i<=n; i++)
    {
        a     = PolynomCoef [i];
        y     = y + a * i * x_pow;
        x_pow = x_pow * x;
    }

    return y;
}

/*------------------------------------------------------------------*/

void DialogProcessCmprs :: on_btnCalcAllOk_clicked ()
{
    // первоначальный сброс в структуре расчёта всех данных
    TVoidValueWork :: SetNoValue (ProcessData.Pi_1);
    TVoidValueWork :: SetNoValue (ProcessData.Pi  );
    TVoidValueWork :: SetNoValue (ProcessData.Eoed);
    TVoidValueWork :: SetNoValue (ProcessData.m0  );
    TVoidValueWork :: SetNoValue (ProcessData.Porist_e0);
    TVoidValueWork :: SetNoValue (ProcessData.Ek  );
    TVoidValueWork :: SetNoValue (ProcessData.beta);
    TVoidValueWork :: SetNoValue (ProcessData.Pref);
    TVoidValueWork :: SetNoValue (ProcessData.Eoed_ref);
    TVoidValueWork :: SetNoValue (ProcessData.m   );
    TVoidValueWork :: SetNoValue (ProcessData.Epsyloni_1);
    TVoidValueWork :: SetNoValue (ProcessData.Epsyloni  );
    TVoidValueWork :: SetNoValue (ProcessData.DeltaHi_1 );
    TVoidValueWork :: SetNoValue (ProcessData.DeltaHi   );

    ProcessData.ExtraPropertiesString.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_ApproxType, NewCalcVal_ApproxType, true);

//  ProcessData.ExtraPropertiesDouble.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK, TVoidValueWork::GetValue());
    ProcessData.ExtraPropertiesDouble.Clear ();
//  ProcessData.USED_EXP_ID = -1;
    ProcessData.USED_EXP.ClearData ();

    // внесение значений в структуру расчёта
    ProcessData.Porist_e0   = NewCalcVal_e0         ;
    ProcessData.beta        = NewCalcVal_Beta       ;

    ProcessData.Pi_1        = NewCalcVal_Pi_1       ;
    ProcessData.Pi          = NewCalcVal_Pi         ;
    ProcessData.Epsyloni_1  = NewCalcVal_Epsylon1i_1;
    ProcessData.Epsyloni    = NewCalcVal_Epsylon1i  ;
    ProcessData.DeltaHi_1   = NewCalcVal_DeltaHi_1  ;
    ProcessData.DeltaHi     = NewCalcVal_DeltaHi    ;
    ProcessData.Porist_ei_1 = NewCalcVal_ei_1       ;
    ProcessData.Porist_ei   = NewCalcVal_ei         ;

    ProcessData.Eoed        = NewCalcVal_Eoed       ;
    ProcessData.m0          = NewCalcVal_m0         ;
    ProcessData.Ek          = NewCalcVal_Ek         ;
    ProcessData.Pref        = NewCalcVal_Pref       ;
    ProcessData.Eoed_ref    = NewCalcVal_Eoed_ref   ;
    ProcessData.m           = NewCalcVal_m          ;

    ProcessData.ExtraPropertiesDouble.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK           , NewCalcVal_EoedK);
    ProcessData.ExtraPropertiesDouble.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P1_Epsylon, CalcEoedKManual_Point1_Epsylon);
    ProcessData.ExtraPropertiesDouble.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P1_Sigma  , CalcEoedKManual_Point1_Sigma  );
    ProcessData.ExtraPropertiesDouble.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P2_Epsylon, CalcEoedKManual_Point2_Epsylon);
    ProcessData.ExtraPropertiesDouble.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P2_Sigma  , CalcEoedKManual_Point2_Sigma  );
    ProcessData.ExtraPropertiesDouble.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_SigmaZG   , SigmaZGravity_MPa * 1000.0);
    ProcessData.ExtraPropertiesDouble.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_EpsylonZG , NewCalcVal_Epsylon1ZG);
    ProcessData.ExtraPropertiesDouble.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_EpsylonA  , NewCalcVal_Epsylon1A );

    // сохранение массива точек для расчёта
    {
        // - проверяем, были ли раньше данные по точкам, если какие-то уже были, то
        //   запись делать нужно чтобы в любом случае там хранились актуальные значения
        // - иначе будем сохранять данные по точкам только если они отличаются от тех,
        //   что берутся из данных эксперимента
        bool need_to_save = false;
        bool already_was = false;
        bool has_changes = false;

        // подготовительные действия: проверяем индекс выбранного эксперимента (образца)
        int sel_idx = IndexOfSelectedObrazec;
        if (sel_idx <  0                            ) return;
        if (sel_idx >= ProcessDataForObrazcy.count()) return;

        // проверка: были ли раньше сохранены данные по точкам
        already_was = ProcessData.ExtraPropertiesString.HasVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_ManuallySetIntervalPoints);

        // проверка: отличаются ли текущие данные по точкам от данных, берущихся из эксперимента
        int n = ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current.count ();
        if (ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Original.count () != n)
        {
            has_changes = true ;
        }
        else
        {
            for (int i=0; i<n; i++)
            {
                double current  = ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current .at (i).Pressure;
                double original = ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Original.at (i).Pressure;
                if (current != original) {has_changes = true ;    break;}
            }
        }

        if (already_was || has_changes) need_to_save = true ;

        if (need_to_save)
        {
            QString s = "";
            for (int i=0; i<n; i++)
            {
                s = s + QString::number (ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current .at (i).Pressure);
                if (i<(n-1)) {s = s + " ";}
            }
            ProcessData.ExtraPropertiesString.SetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_ManuallySetIntervalPoints, s, true);
        }
    }

    // проход по всем образцам и по тому из них, который
    // выделен и выбран на графике, внесение данных в структуру расчёта
    if ((SelectedGraphForCalcAll >= 0) && (SelectedGraphForCalcAll < GparhsForCalcAll.count()))
    {
        int i = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
        if ((i >= 0) && (i < Obrazcy.count()))
        {
            int obr_idx = Obrazcy[i].ID;
            ProcessData.USED_EXP.ExpID = obr_idx;
            ProcessData.USED_EXP.TrendColor = ui->tableWidget->item(i, 0)->backgroundColor();
        }
    }

    // сброс выделения образцов в таблице
    for (int i=0; i<Obrazcy.count(); i++)
    {
//      QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
        QTableWidgetItem *p_item = ui->tableWidget->item (i, 2);
        ui->tableWidget->setItemSelected (p_item, false);
    }

    // переход в режим отображения рассчитанных значений
    // и перерисовка
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

void DialogProcessCmprs :: on_btnCalcAllCancel_clicked ()
{
    SetCalcModeNone ();
}

void DialogProcessCmprs :: on_btnCalcAllClose_clicked ()
{
    SetCalcModeNone ();
}

void DialogProcessCmprs :: ShowValOnLabel (QLabel *pLabel, double Val)
{
    if (TVoidValueWork :: HasValue (Val)) pLabel->setText (QString::number (Val));
    else                                  pLabel->setText ("???");
}

void DialogProcessCmprs :: contextMenuRequest (QMouseEvent *ev)
{
    if (ev->button() != Qt::RightButton) return;

    QMenu *menu = new QMenu(this);
    menu->setAttribute (Qt::WA_DeleteOnClose);

    bool is_calc = (ui->stkDiagramms->currentIndex() == 2);

    if (is_calc)
    {
        if (ui->pltCalc_EpsylonEoed->legend->visible()) menu->addAction("Скрыть легенду" , this, SLOT(hideLegend()));
        else                                            menu->addAction("Открыть легенду", this, SLOT(showLegend()));
        menu->popup(ui->pltCalc_EpsylonEoed->mapToGlobal(ev->pos()));
    }
}

void DialogProcessCmprs::hideLegend()
{
    CalcPlot_LegendShow = false;
    QSettings settings(QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));
    settings.setValue (PROGRAMM_OPTION_PROCESS_CMPRS_CALC_PLOT_LeGeND_SHOW, 0);

    ui->pltCalc_EpsylonEoed->legend->setVisible (false);
    ui->pltCalc_EpsylonEoed->replot ();

    ui->pltCalc_EpsylonEoedK->legend->setVisible (false);
    ui->pltCalc_EpsylonEoedK->replot ();
}
void DialogProcessCmprs::showLegend()
{
    CalcPlot_LegendShow = true;
    QSettings settings(QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));
    settings.setValue (PROGRAMM_OPTION_PROCESS_CMPRS_CALC_PLOT_LeGeND_SHOW, 1);

    ui->pltCalc_EpsylonEoed->legend->setVisible (true );
    ui->pltCalc_EpsylonEoed->replot ();

    ui->pltCalc_EpsylonEoedK->legend->setVisible (true );
    ui->pltCalc_EpsylonEoedK->replot ();
}

void DialogProcessCmprs::on_btnHelp_clicked()
{
    // !!!ATT!!! исходный текст взят из http://www.prog.org.ru/topic_16354_0.html

    QDialog* widget = new QDialog/*(0, Qt::FramelessWindowHint)*/;

    widget->setMinimumSize(700, 500);

    QTextBrowser* text = new QTextBrowser;
    QPushButton* buttonForward = new QPushButton(">>");
    QPushButton* buttonBack = new QPushButton("<<");
    QPushButton* buttonHome = new QPushButton("В начало");
    QHBoxLayout* layoutH = new QHBoxLayout;
    QVBoxLayout* layoutV = new QVBoxLayout;

    layoutH->addWidget(buttonBack);
    layoutH->addWidget(buttonHome);
    layoutH->addWidget(buttonForward);
    layoutH->addStretch();

    layoutV->addWidget(text);
    layoutV->addLayout(layoutH);

    widget->setLayout(layoutV);
    widget->setWindowTitle(tr("Описание работы программы"));
    widget->setWindowIcon(QIcon( ":/PICS/progressgeo.ico" ));

    text->setStyleSheet( "background: silver" );

//  QDir appDir (qApp->applicationDirPath());
    QDir plugin_doc_dir = pMainObject->GetPluginDocDirectory ();
    if (plugin_doc_dir == QDir ()) return;

    QString help_file_url = "file:///" + plugin_doc_dir.absoluteFilePath("USERS_MANUAL/HTML/ProcessCmprs/ProcessCmprs.html");
    text->setSource (QUrl(help_file_url));

    connect (buttonBack   , SIGNAL(clicked()), text, SLOT(backward()));
    connect (buttonForward, SIGNAL(clicked()), text, SLOT(forward ()));
    connect (buttonHome   , SIGNAL(clicked()), text, SLOT(home    ()));

    connect (text, SIGNAL(backwardAvailable(bool)), buttonBack   , SLOT(setEnabled(bool)));
    connect (text, SIGNAL(forwardAvailable (bool)), buttonForward, SLOT(setEnabled(bool)));

    connect (text, SIGNAL(sourceChanged(QUrl)), widget, SLOT(update()));

    widget->exec ();
}

/*------------------------------------------------------------------*/
void DialogProcessCmprs :: ShowCalcParamsEoedK ()
{
    ui->grpCalcParamsE->setVisible (true );
    ui->btnCalcParamEoedK->setText ("Скрыть параметры");

    CalcParamsEIsVisible = true ;
}
void DialogProcessCmprs :: HideCalcParamsEoedK ()
{
    ui->grpCalcParamsE->setVisible (false);
    ui->btnCalcParamEoedK->setText ("Показать параметры");

    CalcParamsEIsVisible = false;
}
/*------------------------------------------------------------------*/


void DialogProcessCmprs::on_btnCalcParamE_clicked()
{
    if (CalcParamsEIsVisible) HideCalcParamsEoedK ();
    else                      ShowCalcParamsEoedK ();
}

void DialogProcessCmprs::on_btnProcessConfig_clicked()
{
    TDialogCfgProcessCmprs *p_dlg = new TDialogCfgProcessCmprs (this);
    int dlg_result;

    p_dlg->SetParamValue_ApproxType (NewCalcVal_ApproxType);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog::Accepted)
    {
        QString approx_type_str = p_dlg->ReadParamValue_ApproxType ();
        NewCalcVal_ApproxType = approx_type_str;

        SlotShowProcessedData ();
        CalcEoedK_Auto ();
        SlotRepaintAndRecalc ();
        RedrawAfterChangeInterval ();
    }
}

/*------------------------------------------------------------------*/
/* Отрисовка линий расчёта EoedK на графике EoedK для отчёта        */
/*------------------------------------------------------------------*/
void DialogProcessCmprs :: ShowEoedKAuxLinesInReportPlot ()
{
    double e_oed_kas_p1_eps   = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P1_Epsylon);
    double e_oed_kas_p2_eps   = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P2_Epsylon);
    double e_oed_kas_p1_sigma = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P1_Sigma  );
    double e_oed_kas_p2_sigma = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_P2_Sigma  );

    double sigma_zg           = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_SigmaZG   );
    double epsylon_zg         = ProcessData.ExtraPropertiesDouble.GetVal (TDBTableProcess_Cmprs::EXTRA_PROPERTY_EoedK_EpsylonZG );

    if (
        TVoidValueWork::HasValue (e_oed_kas_p1_eps  ) &&
        TVoidValueWork::HasValue (e_oed_kas_p2_eps  ) &&
        TVoidValueWork::HasValue (e_oed_kas_p1_sigma) &&
        TVoidValueWork::HasValue (e_oed_kas_p2_sigma) &&
        ((e_oed_kas_p2_sigma - e_oed_kas_p1_sigma) > 1.0e-7)
        )
    {
        double k_a = (e_oed_kas_p2_eps   - e_oed_kas_p1_eps  ) /
                     (e_oed_kas_p2_sigma - e_oed_kas_p1_sigma) ;
        double k_b = e_oed_kas_p1_eps;
        if (Report_Plot_Format.Pressure_Unit_MPa)
        {
            k_a = k_a * 1000.0;
        }
        double sigma_min   = ui->pltReport_EoedK->xAxis->range ().lower;
        double sigma_max   = ui->pltReport_EoedK->xAxis->range ().upper;
        double epsylon_min = ui->pltReport_EoedK->yAxis->range ().lower;
        double epsylon_max = ui->pltReport_EoedK->yAxis->range ().upper;
        QVector <double> e_tangent_x;
        QVector <double> e_tangent_y;
        int j_max = 100;
        double d_sigma = (sigma_max - sigma_min) / j_max;
        for (int j=0; j<j_max; j++)
        {
            double curr_sigma   = sigma_min + d_sigma * j;
            double curr_epsylon = curr_sigma * k_a + k_b;
            if (curr_epsylon < epsylon_min) continue;
            if (curr_epsylon > epsylon_max) continue;
            e_tangent_x.append (curr_sigma  );
            e_tangent_y.append (curr_epsylon);
        }
        QCPGraph *gr_tangent = ui->pltReport_EoedK->addGraph (ui->pltReport_EoedK->xAxis, ui->pltReport_EoedK->yAxis);
        gr_tangent->setData (e_tangent_x, e_tangent_y);
        gr_tangent->setName ("Касат. в σ = σzg");

        // установка цвета графику выбранного эксперимента
        QPen   pen = gr_tangent->pen ();
        QColor eoed_curve_color = ProcessData.USED_EXP.TrendColor; //ui->tableWidget->item (IndexOfSelectedObrazec, 0)->backgroundColor ();
        pen.setColor (DifferentCurveColor (eoed_curve_color));
        gr_tangent->setPen (pen);

        { // отрисовка точки, соответствующей бытовому давлению
        QVector <double> x_zg, y_zg;

        QPen pen (QBrush(), 2);
        pen.setColor (Qt::blue);

//      x_zg.append (SigmaZGravity_MPa * 1000.0);    // МПа переводится в КПа
        x_zg.append (sigma_zg  );
        y_zg.append (epsylon_zg);
        QCPGraph *p_gr_zg_point = ui->pltReport_EoedK->addGraph ();
        p_gr_zg_point->setData (x_zg, y_zg);
//      p_gr_zg_point->setName ("σ zg");
        p_gr_zg_point->removeFromLegend ();
        p_gr_zg_point->setLineStyle (QCPGraph::lsNone);    // убираем линии
        p_gr_zg_point->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек
        p_gr_zg_point->setPen (pen);

        QVector <double> x_h, y_h;
        QVector <double> x_v, y_v;
        x_v.append (sigma_zg  );    y_v.append (0.0       );
        x_v.append (sigma_zg  );    y_v.append (epsylon_zg);
        QCPGraph *debug_sigmazg_vertical = ui->pltReport_EoedK->addGraph ();
        debug_sigmazg_vertical->setData (x_v, y_v);
        debug_sigmazg_vertical->setPen (pen);
        x_h.append (0.0       );    y_h.append (epsylon_zg);
        x_h.append (sigma_zg  );    y_h.append (epsylon_zg);
        QCPGraph *debug_sigmazg_horizontal = ui->pltReport_EoedK->addGraph ();
        debug_sigmazg_horizontal->setData (x_h, y_h);
        debug_sigmazg_horizontal->setPen (pen);

//      debug_sigmazg_vertical  ->removeFromLegend ();
        debug_sigmazg_vertical  ->setName ("σ zg");
        debug_sigmazg_horizontal->removeFromLegend ();

        }


        ui->pltReport_EoedK->replot ();
    }
}
/*------------------------------------------------------------------*/

void DialogProcessCmprs::on_btnIntervals_clicked()
{
    // подготовительные действия: проверяем индекс выбранного эксперимента (образца)
//  int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    int sel_idx = IndexOfSelectedObrazec;
    if (sel_idx <  0                            ) return;
    if (sel_idx >= ProcessDataForObrazcy.count()) return;

    // подготовительные действия: проверяем общее число интервалов
    int n = ProcessDataForObrazcy[sel_idx].Pressure.count ();

    // защита от повторного рекурсивного вызова
    static bool is_running = false;
    if (is_running) return;
    is_running = true ;

    QList <double> ends_of_intervals;
    ends_of_intervals.clear ();
    for (int i=1; i<n; i++)
    {
        ends_of_intervals.append (ProcessDataForObrazcy[sel_idx].Pressure.at(i));
    }

    DialogProcessCmprsIntervals *p_dlg = new DialogProcessCmprsIntervals (this);
    int dlg_result;

    p_dlg->SetPoints (ends_of_intervals);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog::Accepted)
    {
        p_dlg->GetPoints (ends_of_intervals);

        // занесение введённого набора граничных точек в
        // текущий используемый набор
        ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current.clear ();

        TOneIntervalBorderPoint point;
        point.PointIdx = -1;
        point.Pressure = 0.0;
        ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current.append (point);
        for (int i=0; i<ends_of_intervals.count(); i++)
        {
            if (ends_of_intervals.at(i) < 1.0e-5) continue; // нулевые значения (если вдруг они окажутся) пропускаем
            point.Pressure = ends_of_intervals.at(i);
            ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current.append (point);
        }

        // Пересчёт значений в новых точках компрессионной кривой
        {
            TMathMethods *p_interpolation_epsylon;
            TMathMethods *p_interpolation_delta_h;
            p_interpolation_epsylon = new TMathMethods;
            p_interpolation_delta_h = new TMathMethods;
            // предварительная подготовка = формирование набора точек для расчёта сглаживающих кривых
            int k = ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Original.count ();
            double interpolation_pressure [k];
            double interpolation_epsylon  [k];
            double interpolation_delta_h  [k];
            for (int j=0; j<k; j++)
            {
                interpolation_pressure [j] = ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Original[j].Pressure;
                interpolation_epsylon  [j] = ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Original[j].Epsylon ;
                interpolation_delta_h  [j] = ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Original[j].deltaH  ;
            }
            p_interpolation_epsylon->SetDataPointArray (interpolation_pressure, interpolation_epsylon, k);
            p_interpolation_delta_h->SetDataPointArray (interpolation_pressure, interpolation_delta_h, k);

            // собственно пересчёт epsylon и delta_h
            int l = ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current.count ();
            for (int j=0; j<l; j++)
            {
                double pressure = ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current.at(j).Pressure;
                double epsylon;
                double delta_h;

                if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_LINEAR)
                {
                    epsylon = p_interpolation_epsylon->LinInt_CalcFunction (pressure);
                    delta_h = p_interpolation_delta_h->LinInt_CalcFunction (pressure);
                }
                else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_PPA)
                {
                    epsylon = p_interpolation_epsylon->PPA_CalcFunction (pressure);
                    delta_h = p_interpolation_delta_h->PPA_CalcFunction (pressure);
                }
                else if (NewCalcVal_ApproxType == PROCESS_CMPRS_PARAM_APPROX_TYPE_SPLINT)
                {
                    p_interpolation_epsylon->SplInt_Recalc ();
                    p_interpolation_delta_h->SplInt_Recalc ();
                    epsylon = p_interpolation_epsylon->SplInt_CalcFunction (pressure);
                    delta_h = p_interpolation_delta_h->SplInt_CalcFunction (pressure);
                }
                else
                {
                    epsylon = p_interpolation_epsylon->LinInt_CalcFunction (pressure);
                    delta_h = p_interpolation_delta_h->LinInt_CalcFunction (pressure);
                }

                ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current[j].Epsylon = epsylon;
                ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current[j].deltaH  = delta_h;
                ProcessDataForObrazcy[sel_idx].IntervalBorderPoints_Current[j].Epsylon = epsylon;
            }

        }


        CopyCurrentIntervalBorderPointsToArrays (&(ProcessDataForObrazcy[sel_idx]));

        // пересчёт и переотрисовка с новыми границами интервалов
        SlotSelectionChanged ();
    }

    // сброс защиты от повторного вызова
    is_running = false;
}
/*------------------------------------------------------------------*/
