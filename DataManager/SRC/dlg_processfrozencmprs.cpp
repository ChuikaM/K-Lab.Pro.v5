#include "dlg_processfrozencmprs.h"
#include "ui_dlg_processfrozencmprs.h"

#include "math_methods.h"
#include "reportparamsdialog_v3.h"

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL

#define ROUND_INTERVALS 100; // число отрезков, из которых строится круг на графике

/*==================================================================*/
/*             вспомогательные классы, данные и функции             */
/*==================================================================*/

/*------------------------------------------------------------------*/
/* функция и необходимые для неё данные, требуемые для расчёта      */
/* показателя аппроксимирующей функции степенной функции для Eoed   */
/*------------------------------------------------------------------*/
static TDataForFrozenEoedPowerFunApprox DataForEoedPowerFunApprox;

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

static QVector <double> ThawedApproxPoints_X;
static QVector <double> ThawedApproxPoints_Y;

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


/*==================================================================*/
/*              методы класса DialogProcessFrozenCmprs              */
/*==================================================================*/


/*------------------------------------------------------------------*/
/*                           конструктор                            */
/*------------------------------------------------------------------*/
DialogProcessFrozenCmprs :: DialogProcessFrozenCmprs (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogProcessFrozenCmprs)
{
    ui->setupUi(this);


    setWindowTitle ("Обработка данных эксперимента3");

    pMainObject = 0;
    pProbaDataModel = 0;
    Obrazcy.clear ();
    ProcessDataForObrazcy.clear ();
    pExperimentData = 0;
    ColorSelectCounter = -1;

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

    GraphCalcAthMth = 0;

    MainMode = mainmodeView;
    CalcMode = calcmodeNone;

    UsingForCalc.clear ();

    QObject :: connect (ui->btnOk, SIGNAL(clicked()), this, SLOT(SlotApply()));

    ui->pltEpsylonMfP->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltEpsylonMfP->yAxis ->setLabel ("Отн. деформация ε    .");

    ui->pltEpsylonThP->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltEpsylonThP->yAxis ->setLabel ("Отн. стаб. деформация ε th    .");

    ui->pltReport_EpsylonMfP->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltReport_EpsylonMfP->yAxis ->setLabel ("Отн. деформация ε    .");

    ui->pltReport_EpsylonThP->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltReport_EpsylonThP->yAxis ->setLabel ("Отн. стаб. деформация ε th    .");

    ui->pltReport_KPoristSigma->xAxis2->setLabel ("Вертикальное давление, кПа    .");
    ui->pltReport_KPoristSigma->xAxis2->setVisible (true );
    ui->pltReport_KPoristSigma->xAxis ->setVisible (false);
    ui->pltReport_KPoristSigma->yAxis ->setLabel ("Коффициент пористости    .");
    ui->pltReport_KPoristSigma->xAxis2->setScaleType (QCPAxis::stLogarithmic);
//  ui->pltReport_KPoristSigma->yAxis ->setRangeReversed (true );
    ui->pltReport_KPoristSigma->xAxis2->grid()->setVisible (true);
    ui->pltReport_KPoristSigma->xAxis2->grid()->setSubGridVisible (true);

    ui->pltCalc_EpsylonMfP->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltCalc_EpsylonMfP->yAxis ->setLabel ("Отн. деформация εf    .");
    ui->pltCalc_EpsylonMfP->yAxis2->setLabel ("Коэф-т сжимаемости mf, кПа-1  .");
    ui->pltCalc_EpsylonMfP->yAxis2->setVisible (true );

    ui->pltCalc_EpsylonThP->xAxis ->setLabel ("Давление P, кПа    ."  );
    ui->pltCalc_EpsylonThP->yAxis ->setLabel ("Отн. стаб. деформация εth   .");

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
//  QObject :: connect (ui->spnCalcPref, SIGNAL(editingFinished   ()), this, SLOT(SlotPrefChanged()));
//  QObject :: connect (ui->chkShowEpsylonApproxPref, SIGNAL(stateChanged(int)), this, SLOT(SlotShowEpsylonApproxPref()));

    connect(ui->pltCalc_EpsylonMfP, SIGNAL(mouseRelease(QMouseEvent *)), this, SLOT(contextMenuRequest(QMouseEvent *)));
    connect(ui->pltCalc_EpsylonThP, SIGNAL(mouseRelease(QMouseEvent *)), this, SLOT(contextMenuRequest(QMouseEvent *)));

    // скрытие неиспользуемых элементов интерфейса

    ui->label_6 ->setVisible (false);
    ui->btnTest1->setVisible (false);
/*
    ui->lblTitleMth     ->setVisible (false);
    ui->lblValMth       ->setVisible (false); // ui->     spnM0      ->setVisible (false);
    ui->lblUnitsMth     ->setVisible (false);
    ui->lblTitleAth     ->setVisible (false);
    ui->lblValAth       ->setVisible (false); // ui->     spnM0      ->setVisible (false);
    ui->lblUnitsAth     ->setVisible (false);
*/
/*
    ui->btnCalcPref     ->setVisible (false);

    ui->lblTitleCalcM0 ->setVisible (false);
    ui->lblCalcM0      ->setVisible (false);
    ui->lblTitleCalcEk ->setVisible (false);
    ui->lblCalcEk      ->setVisible (false);
*/
    ui->lblE50_2->setVisible (false);

    ui->lblTitleKporist ->setVisible (false);
    ui->lblValKporist   ->setVisible (false);
    ui->lblUnitsKporist ->setVisible (false);
    ui->lblTitlePoristE0->setVisible (false);
    ui->lblValPoristE0  ->setVisible (false);
    ui->lblUnitsPoristE0->setVisible (false);


    PolynomCoef.clear ();

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);

    // настройка вывода графиков для отчёта
    Report_Plot_Format.Pressure_Unit_MPa     = false;
    Report_Plot_Format.Pressure_Precision    = 0;
    Report_Plot_Format.EpsylonDirection_Down = false;
    Report_Plot_Format.Legend                = false;
    Report_Plot_Format.LegendPos             = reppltlegendposUpLeft;

    // !!!ATT!!!
    // Панель работы с отчётами скрыта, все её функции теперь
    // перенесены из этого диалога обработки данных в главноe
    // окно, в контекстноe меню.
    // Следующим шагом будет полное удаление панели из этого
    // диалога, а также всего, что на неё ссылается
    ui->grpReport->setVisible (false);

    ui->stkDiagramms->setCurrentIndex (1);    // pageCommonView
}

/*------------------------------------------------------------------*/
/*                            деструктор                            */
/*------------------------------------------------------------------*/
DialogProcessFrozenCmprs::~DialogProcessFrozenCmprs()
{
    delete ui;
}
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SetMainObject (TDataManager *argpMainObject)
{
    // инициализируется ссылка на DataManager (она пригодится много раз)
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    // инициализируется элемент, предназначенный для считывания данных экспериментов из хранилища
    pExperimentData = new TExperimentData_Universal (0);

//  pExperimentData->SetDBDirName (pMainObject->GetDBDirPath());
    pExperimentData->SetFileArchieveDirName (pMainObject->GetFileArchieveDirPath());
}
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SetProbaDataModel (QAbstractItemModel *pModel)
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

//      UsingForFiC .append (false);
//      UsingForE   .append (false);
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

            // столбец 2 - краткое обозначение образца
            else if (col == 2)
            {
                val = QString::number (Obrazcy.at(i).OBRAZEC_NO) + ": " +
//                    "Ϭ3 = " + QString::number (ProcessDataForObrazcy.at(i).Sigma3) +
                      "    " + Obrazcy.at(i).DESCRIPTION;
                p_item[col] = new QTableWidgetItem (val);
                TDBTableRecordObrazec obr = Obrazcy.at(i);
                bool is_experiment_data = obr.FROZENCMPRS_IS_EXPERIMENT_DATA ();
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
}
/*------------------------------------------------------------------*/
//void DialogProcessPrs3FCE :: GetProbaDataModel (QAbstractItemModel *pModel)
QAbstractItemModel * DialogProcessFrozenCmprs :: GetProbaDataModel ()
{
    return pProbaDataModel;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SetData (TDBTableProcess_FrozenCmprs &argProcessData)
{
    ProcessData = argProcessData;
//  if (ProcessData == 0) return;

    SlotShowProcessedData ();

    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: GetData (TDBTableProcess_FrozenCmprs &argProcessData)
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
void DialogProcessFrozenCmprs :: SlotShowProcessedData ()
{   /*
VAR: */
    // данные для заполнения графиков диаграмм Кулона-Мора
    QVector <double> sigma;
    QVector <double> tau  ;

    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;
    double pressure_0 = 0.0, pressure_k = 0.0;
    double epsylon_0  = 0.0, epsylon_k  = 0.0;
    double e_oed_0    = 0.0, e_oed_k    = 0.0;
    double k_porist_0 = 0.0, k_porist_k = 0.0;
    double e_f_0      = 0.0, e_f_k      = 0.0;
    double m_f_0      = 0.0, m_f_k      = 0.0;


    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

    bool used_flag_all;

    QCPGraph *gr_p_epsylon = 0;

    QCPCurve *p_curve_p_epsylon = 0;
    QCPCurve *p_curve_rep_p_epsylon = 0;
    QCPCurve *p_curve_rep_kporist_sigma = 0;

    QCPCurve *p_curve_p_epsylon_th = 0;
    QCPCurve *p_curve_rep_p_epsylon_th = 0;

    QCPGraph *gr_approx_line_th = 0;
    QCPGraph *gr_p_epsylon_th_1 = 0;

    QVector <double> gr_scaled_data_sigma1  ;

    double for_gr_all_p_min = 0;
    double for_gr_rep_all_p_min = 0;
    double for_gr_all_p_max = 0;
    double for_gr_rep_all_p_max = 0;

    double  report_pressure_unit_coef = 1.0;
    QString report_pressure_unit_str  = "кПа";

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

    ShowValOnLabel (ui->lblValPi_1    , ProcessData.Pi_1     ); // ui->spnPi_1    ->setValue (ProcessData.Pi_1     );
    ShowValOnLabel (ui->lblValPi      , ProcessData.Pi       ); // ui->spnPi      ->setValue (ProcessData.Pi       );
    ShowValOnLabel (ui->lblValEf      , ProcessData.Ef       ); // ui->spnEoed    ->setValue (ProcessData.Eoed     );
    ShowValOnLabel (ui->lblValMf      , ProcessData.mf       ); // ui->spnM0      ->setValue (ProcessData.m0       );
    ShowValOnLabel (ui->lblValPoristE0, ProcessData.Porist_e0); // ui->spnPoristE0->setValue (ProcessData.Porist_e0);
    ShowValOnLabel (ui->lblValKporist , ProcessData.Kporist  ); // ui->spnEk      ->setValue (ProcessData.Ek       );
    ShowValOnLabel (ui->lblValBeta    , ProcessData.beta     ); // ui->spnBeta    ->setValue (ProcessData.beta     );
    ShowValOnLabel (ui->lblValAth     , ProcessData.Ath      ); //
    ShowValOnLabel (ui->lblValMth     , ProcessData.mth      ); //

    // первоначально очищаем графики
    ui->pltEpsylonMfP         ->clearGraphs ();
    ui->pltEpsylonThP         ->clearGraphs ();
    ui->pltReport_EpsylonMfP  ->clearGraphs ();
    ui->pltReport_EpsylonThP  ->clearGraphs ();
    ui->pltReport_KPoristSigma->clearGraphs ();

    ui->pltEpsylonMfP         ->clearPlottables ();
    ui->pltEpsylonThP         ->clearPlottables ();
    ui->pltReport_EpsylonMfP  ->clearPlottables ();
    ui->pltReport_EpsylonThP  ->clearPlottables ();
    ui->pltReport_KPoristSigma->clearPlottables ();

    for (int i=0; (i<Obrazcy.count()) && (i<UsingForCalc.count()); i++) {UsingForCalc[i] = false;}

    // проход по всем образцам (экспериментам)
    for (int i=0; i<Obrazcy.count(); i++)
    {
        QColor trend_color = QColor ();

        // простановка образцам галочек "использован при расчёте всех параметров"
        used_flag_all = false;

        int  obrazec_idx = Obrazcy.at(i).ID;

        // проверка, используется ли данный образец при расчёте всех параметров
        if      (obrazec_idx == ProcessData.USED_EXP.ExpID) used_flag_all = true;
        // Считывание цвета отображения данных образца на графике
        if      (obrazec_idx == ProcessData.USED_EXP.ExpID) trend_color = ProcessData.USED_EXP.TrendColor;
        // заполнение признака использования данного образца в расчёте Fi, C
        ProcessDataForObrazcy[i].UsedFlagAll = used_flag_all;
        // Отображения на чекбоксе признака использования в расчёте Fi, C
        QWidget *used_flag_item = ui->tableWidget->cellWidget (i, 1);
        if (!used_flag_item) continue;
        QLabel *used_flag_label = qobject_cast <QLabel*> (used_flag_item->layout()->itemAt(0)->widget());
        if (!used_flag_label) continue;
        used_flag_label->setText (used_flag_all ? "YES" : " - ");
        used_flag_label->setPixmap (used_flag_all ? QPixmap(":/PICS/Ok_2.png").scaled(QSize(25,25)) : QPixmap(":/PICS/void_02_m.png").scaled(QSize(25,25)));

        if ((!used_flag_all)) continue;

        // если есть данные о цвете вывода графика, устанавливаем этот цвет соответствующей ячейке в таблице
        if (trend_color.isValid ()) ui->tableWidget->item (i, 0)->setBackgroundColor (trend_color);

        // Определение типа (варианта) эксперимента - с оттаиванием или без оттаивания
        bool is_thawing = ProcessDataForObrazcy.at(i).IsThawing;

        // масштабирование данных графиков, попадающих в отчёт в соответствии c имеющимися настройками
        gr_scaled_data_sigma1.clear ();
        for (int j=0; j<ProcessDataForObrazcy.at(i).Pressure.count(); j++) gr_scaled_data_sigma1.append (ProcessDataForObrazcy.at(i).Pressure [j] * report_pressure_unit_coef);

        // создание графиков диаграмм
        if (used_flag_all)
        {
            // отображение кривой epsylon (p) для варианта без оттаивания
            p_curve_p_epsylon = new QCPCurve (ui->pltEpsylonMfP->xAxis, ui->pltEpsylonMfP->yAxis);
            ui->pltEpsylonMfP->addPlottable (p_curve_p_epsylon);
            p_curve_p_epsylon->clearData ();
            p_curve_p_epsylon->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).Epsylon);

            // отображение кривой epsylon_th (p) для варианта с оттаиванием
            p_curve_p_epsylon_th = new QCPCurve (ui->pltEpsylonThP->xAxis, ui->pltEpsylonThP->yAxis);
            ui->pltEpsylonThP->addPlottable (p_curve_p_epsylon_th);
            p_curve_p_epsylon_th->clearData ();
            p_curve_p_epsylon_th->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).EpsylonTh);

            // отображение прямой линии аппроксимации к epsylon_th (p) для варианта с оттаиванием
            if ((TVoidValueWork::HasValue(ProcessData.Ath)) && (TVoidValueWork::HasValue(ProcessData.mth)))
            {
                double p_min = 0.0;                                     // ui->pltEpsylonThP->xAxis->range ().lower;
                double p_max = ProcessDataForObrazcy.at(i).PressureMax; // ui->pltEpsylonThP->xAxis->range ().upper; //    / 1.5;
                QVector <double> eps_tangent_x;
                QVector <double> eps_tangent_y;
                int j_max = 20; // рисуем линию по 20 точкам. Хотя, в общем-то, достаточно всего двух
                double d_p = (p_max - p_min) / j_max;
                double k_a = ProcessData.mth;
                double k_b = ProcessData.Ath;
                for (int j=0; j<j_max; j++)
                {
                    double curr_p = p_min + d_p * j;
                    double curr_eps   = curr_p * k_a + k_b;
                    eps_tangent_x.append (curr_p  );
                    eps_tangent_y.append (curr_eps);
                }
                gr_approx_line_th = ui->pltEpsylonThP->addGraph ();
                gr_approx_line_th->setData (eps_tangent_x, eps_tangent_y);
                gr_approx_line_th->setPen (QColor(Qt::darkRed));
                gr_approx_line_th->setName (QString("расчёт Ath, m"));
            }

            // добавление графика epsylon_th_1 (вариант с оттаиванием)

            // точка 1 (переход с Step 0 в Step 1) - завершение сжатия мерзлого грунта перед оттаиванием
            // точка 2 (переход с Step 1 в Step 2) - процесс оттаивания, завершение повышения температуры
            // точка 3 (переход с Step 2 в Step 3) - завершение оттаивания, грунт стабилизировался, первая точка талого грунта

            if (ProcessDataForObrazcy.at(i).EpsylonTh.count() > 3)    // EpsylonTh [3] соответствует 1-ой точке оттаившего грунта
            {
                double epsylon_th_1 = ProcessDataForObrazcy.at(i).EpsylonTh.at(3);
                gr_p_epsylon_th_1 = ui->pltEpsylonThP->addGraph ();
                QVector <double> x_eps_g;
                QVector <double> y_eps_g;
                double p_min = 0.0;                                     // ui->pltEpsylonThP->xAxis->range ().lower;
                double p_max = ProcessDataForObrazcy.at(i).PressureMax; // ui->pltEpsylonThP->xAxis->range ().upper; //    / 1.5;
                double p_offset = (p_max - p_min) * 0.05;
                x_eps_g.append (p_min + p_offset); // (p_min);
                x_eps_g.append (p_max - p_offset); // (p_max);
                y_eps_g.append (epsylon_th_1);
                y_eps_g.append (epsylon_th_1);
                gr_p_epsylon_th_1->setData (x_eps_g, y_eps_g);
                QPen pen (QBrush(Qt::green, Qt::Dense5Pattern), 3);
                gr_p_epsylon_th_1->setPen (pen);
                gr_p_epsylon_th_1->setName (QString("ε th 1"));
            }

            ui->pltEpsylonMfP->replot ();
            ui->pltEpsylonThP->replot ();

            p_curve_rep_kporist_sigma = new QCPCurve (ui->pltReport_KPoristSigma->xAxis2, ui->pltReport_KPoristSigma->yAxis);
            ui->pltReport_KPoristSigma->addPlottable (p_curve_rep_kporist_sigma);
            p_curve_rep_kporist_sigma->clearData ();
            p_curve_rep_kporist_sigma->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).KPorist);
            p_curve_rep_kporist_sigma->setName ("e - коэф. порист.");


            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                p_curve_rep_p_epsylon = new QCPCurve (ui->pltReport_EpsylonMfP->xAxis, ui->pltReport_EpsylonMfP->yAxis);
                ui->pltReport_EpsylonMfP->addPlottable (p_curve_rep_p_epsylon);
                p_curve_rep_p_epsylon->clearData ();
                p_curve_rep_p_epsylon->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                p_curve_rep_p_epsylon->setName ("ε - отн. деформ.");

                ui->pltReport_EpsylonMfP->yAxis ->setRangeReversed (false);
                ui->pltReport_EpsylonMfP->xAxis ->setVisible (true );
                ui->pltReport_EpsylonMfP->xAxis2->setVisible (false);


                p_curve_rep_p_epsylon_th = new QCPCurve (ui->pltReport_EpsylonThP->xAxis, ui->pltReport_EpsylonThP->yAxis);
                ui->pltReport_EpsylonThP->addPlottable (p_curve_rep_p_epsylon_th);
                p_curve_rep_p_epsylon_th->clearData ();
                p_curve_rep_p_epsylon_th->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).EpsylonTh);
                p_curve_rep_p_epsylon_th->setName ("ε th - отн. деформ.");

                ui->pltReport_EpsylonThP->yAxis ->setRangeReversed (false);
                ui->pltReport_EpsylonThP->xAxis ->setVisible (true );
                ui->pltReport_EpsylonThP->xAxis2->setVisible (false);

                // отображение прямой линии аппроксимации к epsylon_th (p) для варианта с оттаиванием
                if ((TVoidValueWork::HasValue(ProcessData.Ath)) && (TVoidValueWork::HasValue(ProcessData.mth)))
                {
                    double p_min = 0.0;                                     // ui->pltEpsylonThP->xAxis->range ().lower;
                    double p_max = ProcessDataForObrazcy.at(i).PressureMax; // ui->pltEpsylonThP->xAxis->range ().upper; //    / 1.5;
                    QVector <double> eps_tangent_x;
                    QVector <double> eps_tangent_y;
                    int j_max = 20; // рисуем линию по 20 точкам. Хотя, в общем-то, достаточно всего двух
                    double d_p = (p_max - p_min) / j_max;
                    double k_a = ProcessData.mth;
                    double k_b = ProcessData.Ath;
                    for (int j=0; j<j_max; j++)
                    {
                        double curr_p = p_min + d_p * j;
                        double curr_eps   = curr_p * k_a + k_b;
                        eps_tangent_x.append (curr_p  * report_pressure_unit_coef);
                        eps_tangent_y.append (curr_eps);
                    }
                    gr_approx_line_th = ui->pltReport_EpsylonThP->addGraph ();
                    gr_approx_line_th->setData (eps_tangent_x, eps_tangent_y);
                    gr_approx_line_th->setPen (QColor(Qt::darkRed));
                    gr_approx_line_th->setName (QString("расчёт Ath, m"));
                }

                // добавление графика epsylon_th_1 (вариант с оттаиванием)

                // точка 1 (переход с Step 0 в Step 1) - завершение сжатия мерзлого грунта перед оттаиванием
                // точка 2 (переход с Step 1 в Step 2) - процесс оттаивания, завершение повышения температуры
                // точка 3 (переход с Step 2 в Step 3) - завершение оттаивания, грунт стабилизировался, первая точка талого грунта

                if (ProcessDataForObrazcy.at(i).EpsylonTh.count() > 3)    // EpsylonTh [3] соответствует 1-ой точке оттаившего грунта
                {
                    double epsylon_th_1 = ProcessDataForObrazcy.at(i).EpsylonTh.at(3);
                    gr_p_epsylon_th_1 = ui->pltReport_EpsylonThP->addGraph ();
                    QVector <double> x_eps_g;
                    QVector <double> y_eps_g;
                    double p_min = 0.0;                                     // ui->pltEpsylonThP->xAxis->range ().lower;
                    double p_max = ProcessDataForObrazcy.at(i).PressureMax; // ui->pltEpsylonThP->xAxis->range ().upper; //    / 1.5;
                    double p_offset = (p_max - p_min) * 0.05;
                    x_eps_g.append ((p_min + p_offset) * report_pressure_unit_coef); // (p_min);
                    x_eps_g.append ((p_max - p_offset) * report_pressure_unit_coef); // (p_max);
                    y_eps_g.append (epsylon_th_1);
                    y_eps_g.append (epsylon_th_1);
                    gr_p_epsylon_th_1->setData (x_eps_g, y_eps_g);
                    QPen pen (QBrush(Qt::green, Qt::Dense5Pattern), 3);
                    gr_p_epsylon_th_1->setPen (pen);
                    gr_p_epsylon_th_1->setName (QString("ε th 1"));
                }
            }
            else
            {
                p_curve_rep_p_epsylon = new QCPCurve (ui->pltReport_EpsylonMfP->xAxis2, ui->pltReport_EpsylonMfP->yAxis);
                ui->pltReport_EpsylonMfP->addPlottable (p_curve_rep_p_epsylon);
                p_curve_rep_p_epsylon->clearData ();
                p_curve_rep_p_epsylon->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon);
                p_curve_rep_p_epsylon->setName ("ε - отн. деформ.");

                ui->pltReport_EpsylonMfP->yAxis ->setRangeReversed (true);
                ui->pltReport_EpsylonMfP->xAxis ->setVisible (false);
                ui->pltReport_EpsylonMfP->xAxis2->setVisible (true );


                p_curve_rep_p_epsylon_th = new QCPCurve (ui->pltReport_EpsylonThP->xAxis2, ui->pltReport_EpsylonThP->yAxis);
                ui->pltReport_EpsylonThP->addPlottable (p_curve_rep_p_epsylon_th);
                p_curve_rep_p_epsylon_th->clearData ();
                p_curve_rep_p_epsylon_th->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).EpsylonTh);
                p_curve_rep_p_epsylon_th->setName ("ε th - отн. деформ.");

                ui->pltReport_EpsylonThP->yAxis ->setRangeReversed (true);
                ui->pltReport_EpsylonThP->xAxis ->setVisible (false);
                ui->pltReport_EpsylonThP->xAxis2->setVisible (true );

                // отображение прямой линии аппроксимации к epsylon_th (p) для варианта с оттаиванием
                if ((TVoidValueWork::HasValue(ProcessData.Ath)) && (TVoidValueWork::HasValue(ProcessData.mth)))
                {
                    double p_min = 0.0;                                      // ui->pltEpsylonThP->xAxis->range ().lower;
                    double p_max = ProcessDataForObrazcy.at(i).PressureMax; // ui->pltEpsylonThP->xAxis->range ().upper; //    / 1.5
                    QVector <double> eps_tangent_x;
                    QVector <double> eps_tangent_y;
                    int j_max = 20; // рисуем линию по 20 точкам. Хотя, в общем-то, достаточно всего двух
                    double d_p = (p_max - p_min) / j_max;
                    double k_a = ProcessData.mth;
                    double k_b = ProcessData.Ath;
                    for (int j=0; j<j_max; j++)
                    {
                        double curr_p = p_min + d_p * j;
                        double curr_eps   = curr_p * k_a + k_b;
                        eps_tangent_x.append (curr_p  * report_pressure_unit_coef);
                        eps_tangent_y.append (curr_eps);
                    }
                    gr_approx_line_th = ui->pltReport_EpsylonThP->addGraph (ui->pltReport_EpsylonThP->xAxis2, ui->pltReport_EpsylonThP->yAxis);
                    gr_approx_line_th->setData (eps_tangent_x, eps_tangent_y);
                    gr_approx_line_th->setPen (QColor(Qt::darkRed));
                    gr_approx_line_th->setName (QString("расчёт Ath, m"));
                }

                // добавление графика epsylon_th_1 (вариант с оттаиванием)

                // точка 1 (переход с Step 0 в Step 1) - завершение сжатия мерзлого грунта перед оттаиванием
                // точка 2 (переход с Step 1 в Step 2) - процесс оттаивания, завершение повышения температуры
                // точка 3 (переход с Step 2 в Step 3) - завершение оттаивания, грунт стабилизировался, первая точка талого грунта

                if (ProcessDataForObrazcy.at(i).EpsylonTh.count() > 3)    // EpsylonTh [3] соответствует 1-ой точке оттаившего грунта
                {
                    double epsylon_th_1 = ProcessDataForObrazcy.at(i).EpsylonTh.at(3);
                    gr_p_epsylon_th_1 = ui->pltReport_EpsylonThP->addGraph (ui->pltReport_EpsylonThP->xAxis2, ui->pltReport_EpsylonThP->yAxis);
                    QVector <double> x_eps_g;
                    QVector <double> y_eps_g;
                    double p_min = 0.0;                                     // ui->pltEpsylonThP->xAxis->range ().lower;
                    double p_max = ProcessDataForObrazcy.at(i).PressureMax; // ui->pltEpsylonThP->xAxis->range ().upper; //    / 1.5;
                    double p_offset = (p_max - p_min) * 0.05;
                    x_eps_g.append ((p_min + p_offset) * report_pressure_unit_coef); // (p_min);
                    x_eps_g.append ((p_max - p_offset) * report_pressure_unit_coef); // (p_max);
                    y_eps_g.append (epsylon_th_1);
                    y_eps_g.append (epsylon_th_1);
                    gr_p_epsylon_th_1->setData (x_eps_g, y_eps_g);
                    QPen pen (QBrush(Qt::green, Qt::Dense5Pattern), 3);
                    gr_p_epsylon_th_1->setPen (pen);
                    gr_p_epsylon_th_1->setName (QString("ε th 1"));
                }
            }

            QVector <double> e_oed_x;
            QVector <double> e_oed_y;
            int n = ProcessDataForObrazcy.at(i).Pressure.count ();
            if (ProcessDataForObrazcy.at(i).mf  .count() < n) n = ProcessDataForObrazcy.at(i).mf  .count ();
            for (int j=1; j<n; j++)
            {
                double x_1 = ProcessDataForObrazcy.at(i).Pressure.at(j-1);
                double x   = ProcessDataForObrazcy.at(i).Pressure.at(j  );
                double y_1 = ProcessDataForObrazcy.at(i).mf      .at(j-1);
                double y   = ProcessDataForObrazcy.at(i).mf      .at(j  );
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
            if (ProcessDataForObrazcy.at(i).EpsylonMax  > epsylon_k ) epsylon_k  = ProcessDataForObrazcy.at(i).EpsylonMax ;
            if (ProcessDataForObrazcy.at(i).KPoristMax  > k_porist_k) k_porist_k = ProcessDataForObrazcy.at(i).KPoristMax ;
            if (ProcessDataForObrazcy.at(i).EfMax       > e_f_k     ) e_f_k      = ProcessDataForObrazcy.at(i).EfMax      ;
            if (ProcessDataForObrazcy.at(i).mfMax       > e_f_k     ) m_f_k      = ProcessDataForObrazcy.at(i).mfMax      ;
        }

        // установка цвета графикам текущего эксперимента на диаграммах
        QPen   pen (QBrush(), 2);
        QColor color = ui->tableWidget->item (i, 0)->backgroundColor ();
        pen.setColor (color);
        if (used_flag_all && (p_curve_p_epsylon        != 0)) p_curve_p_epsylon        ->setPen (pen);
        if (used_flag_all && (p_curve_p_epsylon_th     != 0)) p_curve_p_epsylon_th     ->setPen (pen);
        if (used_flag_all && (p_curve_rep_p_epsylon    != 0)) p_curve_rep_p_epsylon    ->setPen (pen);
        if (used_flag_all && (p_curve_rep_p_epsylon_th != 0)) p_curve_rep_p_epsylon_th ->setPen (pen);
        if (used_flag_all && (p_curve_rep_kporist_sigma!= 0)) p_curve_rep_kporist_sigma->setPen (pen);

        if (UsingForCalc.count() < (i-1)) UsingForCalc.append (used_flag_all);
        else                              UsingForCalc[i] = used_flag_all;

        // скрытие элементов отображения, несоответствующих типу (варианту) эксперимента
        if (is_thawing)
        {
            ui->grpResultMain   ->setVisible (false);
            ui->grpResultThawing->setVisible (true );

            ui->stkDiagramms->setCurrentIndex (1);    // pageCommonView
        }
        else
        {
            ui->grpResultMain   ->setVisible (true );
            ui->grpResultThawing->setVisible (false);

            ui->stkDiagramms->setCurrentIndex (4);    // pageCommonViewThawing
        }

    } // конец цикла по всем выбранным экспериментам

    ui->pltEpsylonMfP->xAxis ->setRange (pressure_0, (pressure_k*1.5));
    ui->pltEpsylonMfP->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));
    ui->pltEpsylonMfP->yAxis2->setRange (e_oed_0   , (e_oed_k   *1.5));
    ui->pltEpsylonMfP->replot ();

    ui->pltEpsylonThP->xAxis ->setRange (pressure_0, (pressure_k*1.5));
    ui->pltEpsylonThP->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));
    ui->pltEpsylonThP->replot ();

    if (!Report_Plot_Format.EpsylonDirection_Down)
    {
        ui->pltReport_EpsylonMfP->xAxis ->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_EpsylonMfP->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));
//      ui->pltReport_EpsylonMfP->yAxis2->setRange (e_oed_0   , (e_oed_k   *1.5));

        ui->pltReport_EpsylonMfP->xAxis ->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
//      ui->pltReport_EpsylonMfP->xAxis2->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonMfP->yAxis ->setLabel (".    Отн. деформация ε    .");


        ui->pltReport_EpsylonThP->xAxis ->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_EpsylonThP->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));
//      ui->pltReport_EpsylonThP->yAxis2->setRange (e_oed_0   , (e_oed_k   *1.5));

        ui->pltReport_EpsylonThP->xAxis ->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
//      ui->pltReport_EpsylonThP->xAxis2->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonThP->yAxis ->setLabel (".    Отн. стаб. деформация ε    .");
    }
    else
    {
//      ui->pltReport_EpsylonMfP->xAxis ->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_EpsylonMfP->xAxis2->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_EpsylonMfP->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));
//      ui->pltReport_EpsylonMfP->yAxis2->setRange (e_oed_0   , (e_oed_k   *1.5));

//      ui->pltReport_EpsylonMfP->xAxis ->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonMfP->xAxis2->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonMfP->yAxis ->setLabel (".    Отн. деформация ε    .");


//      ui->pltReport_EpsylonThP->xAxis ->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_EpsylonThP->xAxis2->setRange ((pressure_0 * report_pressure_unit_coef), (pressure_k * report_pressure_unit_coef*1.5));
        ui->pltReport_EpsylonThP->yAxis ->setRange (epsylon_0 , (epsylon_k *1.5));
//      ui->pltReport_EpsylonThP->yAxis2->setRange (e_oed_0   , (e_oed_k   *1.5));

//      ui->pltReport_EpsylonThP->xAxis ->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonThP->xAxis2->setLabel (QString(". Давление P, ") + report_pressure_unit_str + QString(" ."));
        ui->pltReport_EpsylonThP->yAxis ->setLabel (".    Отн. стаб. деформация ε    .");
    }
    ui->pltReport_EpsylonMfP->replot ();
    ui->pltReport_EpsylonThP->replot ();
/*
    if (ui->pltReport_KPoristSigma->graphCount () > 0)
    {
        double x_range_min = pressure_0;
        // чтобы график был более наглядным, логарифмическая шкала начинается
        // не с 0, а с первой значимой степени 10-ки
        double p_min = ui->pltReport_KPoristSigma->graph(0)->data()->firstKey();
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

    // включение/скрытие легенды в зависимости от выбранных настроек отчёта
    if (Report_Plot_Format.Legend)
    {
        // Включаем Легенду графика (вариант без оттаивания)
        ui->pltReport_KPoristSigma->legend->setVisible (true );
        ui->pltReport_EpsylonMfP  ->legend->setVisible (true );
        ui->pltReport_EpsylonThP  ->legend->setVisible (true );
/*
        // Устанавливаем Легенду в левый верхний угол графика
        ui->pltReport_KPoristSigma->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignLeft|Qt::AlignTop);
        ui->pltReport_EpsylonMfP  ->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignLeft|Qt::AlignTop);
        ui->pltReport_EpsylonThP  ->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignLeft|Qt::AlignTop);
*/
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
        ui->pltReport_KPoristSigma->axisRect()->insetLayout()->setInsetAlignment(0, align);
        ui->pltReport_EpsylonMfP  ->axisRect()->insetLayout()->setInsetAlignment(0, align);
        ui->pltReport_EpsylonThP  ->axisRect()->insetLayout()->setInsetAlignment(0, align);

        ui->pltReport_KPoristSigma->replot ();
        ui->pltReport_EpsylonMfP  ->replot ();
        ui->pltReport_EpsylonThP  ->replot ();
    }
    else
    {
        ui->pltReport_KPoristSigma->legend->setVisible (false);
        ui->pltReport_EpsylonMfP  ->legend->setVisible (false);
        ui->pltReport_EpsylonThP  ->legend->setVisible (false);

        ui->pltReport_KPoristSigma->replot ();
        ui->pltReport_EpsylonMfP  ->replot ();
        ui->pltReport_EpsylonThP  ->replot ();
    }

    ui->pltCalc_EpsylonMfP->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom);
    ui->pltCalc_EpsylonThP->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom);

    ui->tableWidget->setColumnHidden (1, false);
}
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/*    реакция на выбор пользователем экспериментов для отрисовки    */
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotSelectionChanged ()
{
    SlotRepaintAndRecalc ();
}
/*------------------------------------------------------------------*/
/*    метод для перерасчёта значений и отображения построений на    */
/*    графиках расчётов                                             */
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotRepaintAndRecalc ()
{   /*
VAR: */

    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;

    double pressure_0 = 0.0, pressure_k = 0.0;
    double epsylon_0  = 0.0, epsylon_k  = 0.0;
    double e_f_0      = 0.0, e_f_k      = 0.0;
    double m_f_0      = 0.0, m_f_k      = 0.0;

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

BEGIN:

    // первоначально очищаем графики
    ui->pltCalc_EpsylonMfP->clearGraphs ();
    ui->pltCalc_EpsylonMfP->clearPlottables ();

    ui->pltCalc_EpsylonThP->clearGraphs ();
    ui->pltCalc_EpsylonThP->clearPlottables ();

    GparhsForCalcAll.clear   ();
    GparhsForCalcAll.squeeze ();

    // сбрасываем новые значения рассчитанных переменных
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1i_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1i  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Ef);
    TVoidValueWork :: SetNoValue (NewCalcVal_mf);
    TVoidValueWork :: SetNoValue (NewCalcVal_Kporist);
    TVoidValueWork :: SetNoValue (NewCalcVal_e0  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Beta);
    TVoidValueWork :: SetNoValue (NewCalcVal_DeltaHi_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_DeltaHi  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Ef);
    TVoidValueWork :: SetNoValue (NewCalcVal_mf);
    TVoidValueWork :: SetNoValue (NewCalcVal_Ath);
    TVoidValueWork :: SetNoValue (NewCalcVal_mth);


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

    // проходим по всем образцам (экспериментам)
    for (int i=0; i<Obrazcy.count(); i++)
    {
        // если образец не выбран для использования, то он пропускается
        if (!obrazcy_using[i]) continue;

        // Определение типа (варианта) эксперимента - с оттаиванием или без оттаивания
        bool is_thawing = ProcessDataForObrazcy.at(i).IsThawing;

        // открытие нужной вкладки в зависимости от типа "с оттаиванием или без оттаивания"
        if (is_thawing) ui->stkDiagramms->setCurrentIndex (3);
        else            ui->stkDiagramms->setCurrentIndex (2);

        // создание графиков диаграмм (вариант без оттаивания)
        QCPGraph *gr_p_epsylon = ui->pltCalc_EpsylonMfP->addGraph ();
        gr_p_epsylon->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).Epsylon);

        QCPCurve *curve_gr_p_epsylon = new QCPCurve (ui->pltCalc_EpsylonMfP->xAxis, ui->pltCalc_EpsylonMfP->yAxis);
        ui->pltCalc_EpsylonMfP->addPlottable (curve_gr_p_epsylon);
        curve_gr_p_epsylon->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).Epsylon);

        if (ProcessDataForObrazcy.at(i).PressureMax > pressure_k) pressure_k = ProcessDataForObrazcy.at(i).PressureMax;
        if (ProcessDataForObrazcy.at(i).EpsylonMax  > epsylon_k ) epsylon_k  = ProcessDataForObrazcy.at(i).EpsylonMax ;
        if (ProcessDataForObrazcy.at(i).EfMax       > e_f_k     ) e_f_k      = ProcessDataForObrazcy.at(i).EfMax      ;
        if (ProcessDataForObrazcy.at(i).mfMax       > m_f_k     ) m_f_k      = ProcessDataForObrazcy.at(i).mfMax      ;

        // установка цвета графикам текущего эксперимента на диаграммах Напряжение-Деформация
        QPen   pen (QBrush(), 2);
        QColor color = ui->tableWidget->item (i, 0)->backgroundColor ();
        pen.setColor (color);
        // цвет подписей тиков по Оси Y
        ui->pltCalc_EpsylonMfP->yAxis->setTickLabelColor(color);

        curve_gr_p_epsylon->setPen (pen);
        curve_gr_p_epsylon->setSelectable (false);

        gr_p_epsylon->setPen (QPen(Qt::lightGray));
        gr_p_epsylon->setLineStyle (QCPGraph::lsNone);
        gr_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));
        gr_p_epsylon->setSelectable (true );

        // устанавливаем имя графика в соответствии с названием образца
        gr_p_epsylon->setName (QString("ε(p) ") + ui->tableWidget->item (i, 2)->text());
        gr_p_epsylon->removeFromLegend ();

        curve_gr_p_epsylon->setName (QString("ε(p) ") + ui->tableWidget->item (i, 2)->text());

        // сохранение ссылок на графики напряжение-деформация, по которым будут рассчитывать-
        // ся параметры.
        // здесь же происходит сохранение самих данных эксперимента для участия в расчётах
        // !!!ATT!!!
        // этот путь довольно ресурсоёмкий и можно было бы вполне обойтись расчётами прямо
        // здесь, что не потребовало бы таких затрат памяти и времени. Но пока расчёт все же
        // вынесен в отдельный метод. Представляется, что при этом структура программы будет
        // более понятной.
        TGraphForCalcAll gr_for_calc;
        gr_for_calc.ObrazecIdxInList = i;
        gr_for_calc.pGraph = gr_p_epsylon;
        gr_for_calc.pGraphCurve = curve_gr_p_epsylon;
        GparhsForCalcAll.append (gr_for_calc);

        // создание графиков диаграмм (вариант с оттаиванием)
        QCPGraph *gr_p_epsylon_th = ui->pltCalc_EpsylonThP->addGraph ();
        gr_p_epsylon_th->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).EpsylonTh);

        QCPCurve *curve_gr_p_epsylon_th = new QCPCurve (ui->pltCalc_EpsylonThP->xAxis, ui->pltCalc_EpsylonThP->yAxis);
        ui->pltCalc_EpsylonThP->addPlottable (curve_gr_p_epsylon_th);
        curve_gr_p_epsylon_th->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).EpsylonTh);

/*
        if (ProcessDataForObrazcy.at(i).PressureMax > pressure_k) pressure_k = ProcessDataForObrazcy.at(i).PressureMax;
        if (ProcessDataForObrazcy.at(i).EpsylonMax  > epsylon_k ) epsylon_k  = ProcessDataForObrazcy.at(i).EpsylonMax ;
        if (ProcessDataForObrazcy.at(i).EfMax       > e_f_k     ) e_f_k      = ProcessDataForObrazcy.at(i).EfMax      ;
        if (ProcessDataForObrazcy.at(i).mfMax       > m_f_k     ) m_f_k      = ProcessDataForObrazcy.at(i).mfMax      ;
*/
        // установка цвета графикам текущего эксперимента на диаграммах Кулона-Мора и Напряжение-Деформация
//      QPen   pen (QBrush(), 2);
//      QColor color = ui->tableWidget->item (i, 0)->backgroundColor ();
        pen.setColor (color);
//      gr_p_epsylon_th->setPen (pen);

        curve_gr_p_epsylon_th->setPen (pen);
        curve_gr_p_epsylon_th->setSelectable (false);

        gr_p_epsylon_th->setPen (QPen(Qt::lightGray));
        gr_p_epsylon_th->setLineStyle (QCPGraph::lsNone);
        gr_p_epsylon_th->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));
        gr_p_epsylon_th->setSelectable (true );


        // цвет подписей тиков по Оси Y
        ui->pltCalc_EpsylonThP->yAxis->setTickLabelColor(color);

        // устанавливаем имя графика в соответствии с названием образца
        gr_p_epsylon_th->setName (QString("εth(p) ") + ui->tableWidget->item (i, 2)->text());
        gr_p_epsylon_th->removeFromLegend ();

        curve_gr_p_epsylon_th->setName (QString("εth(p) ") + ui->tableWidget->item (i, 2)->text());


#ifdef __DELETED_FRAGMENT__
Удалено, потому что в координатах epsylon th, этот график должен всегда совпадать с осью X

        // добавление графика delta_h_g (вариант с оттаиванием)
        if (ProcessDataForObrazcy.at(i).ObrazecHeight > 1.0e-5)
        {
Здесь расчёт не в тех координатах            double epsylon_g = ProcessDataForObrazcy.at(i).deltaHg / (ProcessDataForObrazcy.at(i).ObrazecHeight * 1000.0);
            QCPGraph *gr_p_epsylon_g = ui->pltCalc_EpsylonThP->addGraph ();
            QVector <double> x_eps_g;
            QVector <double> y_eps_g;
//          x_eps_g.append (ui->pltCalc_EpsylonThP->xAxis->range().minRange);
//          x_eps_g.append (ui->pltCalc_EpsylonThP->xAxis->range().maxRange);
            x_eps_g.append (pressure_0);
            x_eps_g.append (pressure_k);
            y_eps_g.append (epsylon_g);
            y_eps_g.append (epsylon_g);
            gr_p_epsylon_g->setData (x_eps_g, y_eps_g);
            QPen pen (QBrush(Qt::lightGray, Qt::Dense7Pattern), 2);
            gr_p_epsylon_g->setPen (pen);
            gr_p_epsylon_g->setName (QString("ε перед отт."));
        }
#endif /*__DELETED_FRAGMENT__*/

        // добавление графика epsylon_th_1 (вариант с оттаиванием)

        // точка 1 (переход с Step 0 в Step 1) - завершение сжатия мерзлого грунта перед оттаиванием
        // точка 2 (переход с Step 1 в Step 2) - процесс оттаивания, завершение повышения температуры
        // точка 3 (переход с Step 2 в Step 3) - завершение оттаивания, грунт стабилизировался, первая точка талого грунта

        if (ProcessDataForObrazcy.at(i).EpsylonTh.count() > 3)    // EpsylonTh [3] соответствует 1-ой точке оттаившего грунта
        {
            double epsylon_th_1 = ProcessDataForObrazcy.at(i).EpsylonTh.at(3);
            QCPGraph *gr_p_epsylon_th_1 = ui->pltCalc_EpsylonThP->addGraph ();
            QVector <double> x_eps_g;
            QVector <double> y_eps_g;
//          x_eps_g.append (ui->pltCalc_EpsylonThP->xAxis->range().minRange);
//          x_eps_g.append (ui->pltCalc_EpsylonThP->xAxis->range().maxRange);
            x_eps_g.append (pressure_0);
            x_eps_g.append (pressure_k);
            y_eps_g.append (epsylon_th_1);
            y_eps_g.append (epsylon_th_1);
            gr_p_epsylon_th_1->setData (x_eps_g, y_eps_g);
            QPen pen (QBrush(Qt::green, Qt::Dense5Pattern), 3);
            gr_p_epsylon_th_1->setPen (pen);
            gr_p_epsylon_th_1->setName (QString("ε th 1"));
        }

        // сохранение ссылок на графики напряжение-деформация, по которым будут рассчитывать-
        // ся параметры.
        // здесь же происходит сохранение самих данных эксперимента для участия в расчётах
        // !!!ATT!!!
        // этот путь довольно ресурсоёмкий и можно было бы вполне обойтись расчётами прямо
        // здесь, что не потребовало бы таких затрат памяти и времени. Но пока расчёт все же
        // вынесен в отдельный метод. Представляется, что при этом структура программы будет
        // более понятной.
        TGraphForCalcAll gr_for_calc_th;
        gr_for_calc_th.ObrazecIdxInList = i;
        gr_for_calc_th.pGraph = gr_p_epsylon_th;
        gr_for_calc_th.pGraphCurve = curve_gr_p_epsylon_th;
        GparhsForCalcAll.append (gr_for_calc_th);

    } // конец цикла по всем экспериментам

    // Включаем Легенду графика (вариант без оттаивания)
    ui->pltCalc_EpsylonMfP->legend->setVisible (true );
    // Устанавливаем Легенду в левый верхний угол графика
    ui->pltCalc_EpsylonMfP->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignLeft|Qt::AlignTop);
    ui->pltCalc_EpsylonMfP->xAxis ->setRange (pressure_0 , (pressure_k *1.5));
    ui->pltCalc_EpsylonMfP->yAxis ->setRange (epsylon_0  , (epsylon_k  *1.5));
    ui->pltCalc_EpsylonMfP->yAxis2->setRange (m_f_0      , (m_f_k      *1.5));
    ui->pltCalc_EpsylonMfP->replot ();

    // Включаем Легенду графика (вариант с оттаиванием)
    ui->pltCalc_EpsylonThP->legend->setVisible (true );
    // Устанавливаем Легенду в левый верхний угол графика
    ui->pltCalc_EpsylonThP->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignLeft|Qt::AlignTop);
    ui->pltCalc_EpsylonThP->xAxis ->setRange (pressure_0 , (pressure_k *1.5));
    ui->pltCalc_EpsylonThP->yAxis ->setRange (epsylon_0  , (epsylon_k  *1.5));
//  ui->pltCalc_EpsylonThP->yAxis2->setRange (e_oed_0    , (e_oed_k    *1.5));
    ui->pltCalc_EpsylonThP->replot ();

    QCPItemTracer *tr_epsylon1_deviator_2;
    Q_UNUSED (tr_epsylon1_deviator_2)
//  tr_epsylon1_deviator_2 = new QCPItemTracer (ui->pltSigmaEpsylon_2);
//  ui->pltSigmaEpsylon_2->setInteraction (QCP::iSelectPlottables, true);
    ui->pltCalc_EpsylonMfP->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    QCPItemTracer *tr_epsylon1_deviator_2_th;
    Q_UNUSED (tr_epsylon1_deviator_2_th)
    ui->pltCalc_EpsylonThP->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);


    // Установка переменной SelectedGraphForCalcAll - номера образца, выбранного
    // для произведения дальнейших расчётов
    SelectedGraphForCalcAll = -1;
    // проходим по всем образцам (экспериментам)
    for (int i=0; i<Obrazcy.count(); i++)
    {
        // если образец не выбран для использования, то он пропускается
        if (!obrazcy_using[i]) continue;
        SelectedGraphForCalcAll = 0;
        break;
    }

    // вызов функции расчёта параметров для выбранного графика
    CalcParams ();

    // Отображение текущих рассчитанных значений под графиком и таблицей
    ShowCurrentCalcVals ();

}

void DialogProcessFrozenCmprs :: ShowCurrentCalcVals ()
{
    // выводим текст со значениями выбранного интервала
    if (TVoidValueWork::HasValue (NewCalcVal_Pi) && TVoidValueWork::HasValue (NewCalcVal_Pi_1))
        ui->lblCalcInterval->setText (QString::number (NewCalcVal_Pi_1) + "..." + QString::number (NewCalcVal_Pi));
    else
        ui->lblCalcInterval->setText (QString ("???") + "..." + QString ("???"));
    ShowValOnLabel (ui->lblCalcMf, NewCalcVal_mf );
    ui->lblCalcAth->setText (QString::number (NewCalcVal_Ath));
    ui->lblCalcMth->setText (QString::number (NewCalcVal_mth));

    // находим координаты и отрисовываем касательную линию

    double p_min = ui->pltCalc_EpsylonThP->xAxis->range ().lower;
    double p_max = ui->pltCalc_EpsylonThP->xAxis->range ().upper / 1.5;
    QVector <double> eps_tangent_x;
    QVector <double> eps_tangent_y;
    int j_max = 20;
    double d_p = (p_max - p_min) / j_max;
//  double k_a = tan (NewCalcVal_mth / 180.0 * 3.14159265354);
    double k_a = NewCalcVal_mth;
    double k_b = NewCalcVal_Ath;

    for (int j=0; j<j_max; j++)
    {
        double curr_p = p_min + d_p * j;
        double curr_eps   = curr_p * k_a + k_b;
        eps_tangent_x.append (curr_p  );
        eps_tangent_y.append (curr_eps);
    }
    if (GraphCalcAthMth) ui->pltCalc_EpsylonThP->removeGraph (GraphCalcAthMth);
    GraphCalcAthMth = ui->pltCalc_EpsylonThP->addGraph ();
    GraphCalcAthMth->setData (eps_tangent_x, eps_tangent_y);
    GraphCalcAthMth->setPen (QColor(Qt::darkRed));
    GraphCalcAthMth->setName (QString("расчёт Ath, m"));

    ui->pltCalc_EpsylonThP->replot ();

}

/*------------------------------------------------------------------*/
/* выбор пользователем интервала давления, для которого будет       */
/* рассчитываться Eoed (и m0). Выбор производится путём выделения   */
/* строчки в таблице интервалов ui->tblCalc                         */
/* При этом запоминается выбранный интервал, соответствующее зна-   */
/* чение Eoed и m0 (если оно рассчитывалось), а также подсвечивает- */
/* ся выбранный интервал на графиках epsylon(p) и Eoed(p)           */
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotIntervalSelected ()
{   /*
VAR: */
    double p_i_1, p_i;
    double epsylon_i, epsylon_i_1;
//  double e_oed, m0;
    double e_f, m_f, m0;

BEGIN:

    Q_UNUSED (m0)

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
//  NewCalcVal_Eoed = -1.0;
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi  );
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1i_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_Epsylon1i  );
//  TVoidValueWork :: SetNoValue (NewCalcVal_Eoed);
    TVoidValueWork :: SetNoValue (NewCalcVal_DeltaHi_1);
    TVoidValueWork :: SetNoValue (NewCalcVal_DeltaHi  );
    TVoidValueWork :: SetNoValue (NewCalcVal_mf);
    TVoidValueWork :: SetNoValue (NewCalcVal_Ef);

    p_i_1       = 0.0;
    p_i         = 0.0;
    epsylon_i   = 0.0;
    epsylon_i_1 = 0.0;
//  e_oed       = 0.0;
    m0          = 0.0;
    m_f         = 0.0;
    e_f         = 0.0;

    // находим значения границ интервала, соответствующие Eoed, m0
    QTableWidgetItem *p_item = 0;
    p_item = ui->tblCalc->item (row, 1);
    if (p_item) p_i_1       = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, 2);
    if (p_item) p_i         = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, 3);
    if (p_item) epsylon_i_1 = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, 4);
    if (p_item) epsylon_i   = p_item->text().toDouble ();
//  p_item = ui->tblCalc->item (row, 5);
//  if (p_item) e_oed       = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, 5);
    if (p_item) m_f         = p_item->text().toDouble ();
    p_item = ui->tblCalc->item (row, 5+1);
    if (p_item) e_f         = p_item->text().toDouble ();

    // присвоение рассчитанных значений соответствующим переменным
    NewCalcVal_Pi          = p_i  ;
    NewCalcVal_Pi_1        = p_i_1;
//  NewCalcVal_Eoed        = e_oed;
    NewCalcVal_Epsylon1i_1 = epsylon_i_1;
    NewCalcVal_Epsylon1i   = epsylon_i  ;
    NewCalcVal_DeltaHi_1   = epsylon_i_1 * ProcessDataForObrazcy.at(sel_idx).ObrazecHeight * 1000.0;    // перевод из м в мм
    NewCalcVal_DeltaHi     = epsylon_i   * ProcessDataForObrazcy.at(sel_idx).ObrazecHeight * 1000.0;    // перевод из м в мм
    NewCalcVal_mf          = m_f;
    NewCalcVal_Ef          = e_f;
    NewCalcVal_Beta        = ProcessDataForObrazcy.at(sel_idx).Beta;
/*
    // выводим текст со значениями выбранного интервала
    ui->lblCalcInterval->setText (QString::number (NewCalcVal_Pi) + "..." + QString::number (NewCalcVal_Pi_1));
    ui->lblCalcEoed    ->setText (QString::number (NewCalcVal_Eoed));
*/
    QPen   pen (QBrush(), 2);
    QColor eps_color (Qt::blue);
    if (sel_idx >= 0) eps_color = ui->tableWidget->item (sel_idx, 0)->backgroundColor ();

    RedrawAfterChangeInterval ();
}
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: on_spnCalcIntervalFrom_editingFinished ()
{
    NewCalcVal_Pi_1 = ui->spnCalcIntervalFrom->value ();

    AfterManualChangePInterval ();
    RedrawAfterChangeInterval ();
}
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs::on_spnCalcIntervalTo_editingFinished()
{
    NewCalcVal_Pi = ui->spnCalcIntervalTo->value ();

    AfterManualChangePInterval ();
    RedrawAfterChangeInterval ();
}
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: AfterManualChangePInterval ()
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
//  if (ProcessDataForObrazcy[sel_idx].Eoed    .count () < n) n = ProcessDataForObrazcy[sel_idx].Eoed    .count ();
    if (ProcessDataForObrazcy[sel_idx].mf      .count () < n) n = ProcessDataForObrazcy[sel_idx].mf      .count ();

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

        // 2 - производится расчёт значений mf с использованием
        //     аппроксимации графика Epsylon1 (P)
        bool approx_result = false;
        double epsylon_i  ;
        double epsylon_i_1;

        approx_result = ApproximateEpsylonByPoynomNearPointP (NewCalcVal_Pi_1);
        if (!approx_result) return;
        epsylon_i_1 = Polynom (NewCalcVal_Pi_1);
        approx_result = ApproximateEpsylonByPoynomNearPointP (NewCalcVal_Pi  );
        if (!approx_result) return;
        epsylon_i   = Polynom (NewCalcVal_Pi  );

        NewCalcVal_Epsylon1i   = epsylon_i  ;
        NewCalcVal_Epsylon1i_1 = epsylon_i_1;
        NewCalcVal_DeltaHi_1   = epsylon_i_1 * ProcessDataForObrazcy.at(sel_idx).ObrazecHeight * 1000.0;    // перевод из м в мм
        NewCalcVal_DeltaHi     = epsylon_i   * ProcessDataForObrazcy.at(sel_idx).ObrazecHeight * 1000.0;    // перевод из м в мм
/*
        // !!!ATT!!! здесь перерасчёт Eoed для выбранного интервала NewCalcVal_Pi_1 ... NewCalcVal_Pi;
        double delta_pressure = NewCalcVal_Pi          - NewCalcVal_Pi_1       ;
        double delta_epsylon  = NewCalcVal_Epsylon1i   - NewCalcVal_Epsylon1i_1;
        if (delta_epsylon > 1.0e-7) NewCalcVal_Eoed =  (delta_pressure / delta_epsylon);
        else                        TVoidValueWork :: SetNoValue (NewCalcVal_Eoed);
*/
        // !!!ATT!!! здесь перерасчёт mf для выбранного интервала NewCalcVal_Pi_1 ... NewCalcVal_Pi;
        double delta_pressure = NewCalcVal_Pi          - NewCalcVal_Pi_1       ;
        double delta_epsylon  = NewCalcVal_Epsylon1i   - NewCalcVal_Epsylon1i_1;
        if (delta_pressure > 1.0e-7) NewCalcVal_mf =  (delta_epsylon / delta_pressure);
        else                         TVoidValueWork :: SetNoValue (NewCalcVal_mf);
        if ((TVoidValueWork::HasValue(NewCalcVal_mf)) && (NewCalcVal_mf > 1.0e-7)) NewCalcVal_Ef = ProcessDataForObrazcy.at(sel_idx).Beta / NewCalcVal_mf;
        else                                                                       TVoidValueWork :: SetNoValue (NewCalcVal_Ef);
        NewCalcVal_Beta = ProcessDataForObrazcy.at(sel_idx).Beta;

        // 3 - отрисовываются рассчитанные значения
    }

}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: RedrawAfterChangeInterval ()
{
    QVector <double> epsylon_x;
    QVector <double> epsylon_y;
//  QVector <double> e_oed_x  ;
//  QVector <double> e_oed_y  ;
    QVector <double> m_f_x  ;
    QVector <double> m_f_y  ;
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
    if (GraphCalcSelectedIntervalEpsylon) ui->pltCalc_EpsylonMfP->removeGraph (GraphCalcSelectedIntervalEpsylon);
    GraphCalcSelectedIntervalEpsylon = 0;
    if (GraphCalcSelectedIntervalEoed   ) ui->pltCalc_EpsylonMfP->removeGraph (GraphCalcSelectedIntervalEoed   );
    GraphCalcSelectedIntervalEoed    = 0;

    if (GraphCalcSelectedIntervalVertical1 ) ui->pltCalc_EpsylonMfP->removeGraph (GraphCalcSelectedIntervalVertical1 );
    GraphCalcSelectedIntervalVertical1  = 0;
    if (GraphCalcSelectedIntervalVertical2 ) ui->pltCalc_EpsylonMfP->removeGraph (GraphCalcSelectedIntervalVertical2 );
    GraphCalcSelectedIntervalVertical2  = 0;
    if (GraphCalcSelectedIntervalVertical3 ) ui->pltCalc_EpsylonMfP->removeGraph (GraphCalcSelectedIntervalVertical3 );
    GraphCalcSelectedIntervalVertical3  = 0;
    if (GraphCalcSelectedIntervalVertical4 ) ui->pltCalc_EpsylonMfP->removeGraph (GraphCalcSelectedIntervalVertical4 );
    GraphCalcSelectedIntervalVertical4  = 0;
    if (GraphCalcSelectedIntervalHorizontal) ui->pltCalc_EpsylonMfP->removeGraph (GraphCalcSelectedIntervalHorizontal);
    GraphCalcSelectedIntervalHorizontal = 0;

    ui->pltCalc_EpsylonMfP->replot ();

    if ((SelectedGraphForCalcAll < 0) || (SelectedGraphForCalcAll >= GparhsForCalcAll.count()))
    {
        return;
    }


    // отрисовываем подсветку выбранного интервала на графиках
    epsylon_x.append (NewCalcVal_Pi_1);
    epsylon_x.append (NewCalcVal_Pi  );
    epsylon_y.append (NewCalcVal_Epsylon1i_1);
    epsylon_y.append (NewCalcVal_Epsylon1i  );

    m_f_x.append (NewCalcVal_Pi_1);
    m_f_x.append (NewCalcVal_Pi  );
    m_f_y.append (NewCalcVal_mf  );
    m_f_y.append (NewCalcVal_mf  );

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
    vertical3_y.append (NewCalcVal_mf  );

    vertical4_x.append (NewCalcVal_Pi);
    vertical4_x.append (NewCalcVal_Pi);
    vertical4_y.append (0.0);
    vertical4_y.append (NewCalcVal_mf  );

    horizontal_x.append (NewCalcVal_Pi);
    horizontal_x.append (ui->pltCalc_EpsylonMfP->xAxis->range().maxRange);
    horizontal_y.append (NewCalcVal_mf  );
    horizontal_y.append (NewCalcVal_mf  );

    QPen   pen (QBrush(), 2);
    QColor eps_color (Qt::blue);
//  if (sel_idx >= 0) eps_color = ui->tableWidget->item (sel_idx, 0)->backgroundColor ();

    GraphCalcSelectedIntervalEpsylon = ui->pltCalc_EpsylonMfP->addGraph (ui->pltCalc_EpsylonMfP->xAxis, ui->pltCalc_EpsylonMfP->yAxis);
    GraphCalcSelectedIntervalEpsylon ->setData (epsylon_x, epsylon_y);
    pen.setWidth (4);
//  pen.setColor (QColor(Qt::blue));
    pen.setColor (eps_color);
    GraphCalcSelectedIntervalEpsylon->setPen (pen);
    GraphCalcSelectedIntervalEpsylon->removeFromLegend ();

    GraphCalcSelectedIntervalEoed = ui->pltCalc_EpsylonMfP->addGraph (ui->pltCalc_EpsylonMfP->xAxis, ui->pltCalc_EpsylonMfP->yAxis2);
//  GraphCalcSelectedIntervalEoed ->setData (e_oed_x, e_oed_y);
    GraphCalcSelectedIntervalEoed ->setData (m_f_x, m_f_y);
    pen.setWidth (4);
    pen.setColor (QColor(Qt::red));
    GraphCalcSelectedIntervalEoed->setPen (pen);
    GraphCalcSelectedIntervalEoed->removeFromLegend ();

    GraphCalcSelectedIntervalVertical1 = ui->pltCalc_EpsylonMfP->addGraph (ui->pltCalc_EpsylonMfP->xAxis, ui->pltCalc_EpsylonMfP->yAxis);
    GraphCalcSelectedIntervalVertical1 ->setData (vertical1_x, vertical1_y);
    pen.setWidth (1);
//  pen.setColor (QColor(Qt::blue));
    pen.setColor (eps_color);
    GraphCalcSelectedIntervalVertical1->setPen (pen);
    GraphCalcSelectedIntervalVertical1->removeFromLegend ();

    GraphCalcSelectedIntervalVertical2 = ui->pltCalc_EpsylonMfP->addGraph (ui->pltCalc_EpsylonMfP->xAxis, ui->pltCalc_EpsylonMfP->yAxis);
    GraphCalcSelectedIntervalVertical2 ->setData (vertical2_x, vertical2_y);
    pen.setWidth (1);
//  pen.setColor (QColor(Qt::blue));
    pen.setColor (eps_color);
    GraphCalcSelectedIntervalVertical2->setPen (pen);
    GraphCalcSelectedIntervalVertical2->removeFromLegend ();

    GraphCalcSelectedIntervalVertical3 = ui->pltCalc_EpsylonMfP->addGraph (ui->pltCalc_EpsylonMfP->xAxis, ui->pltCalc_EpsylonMfP->yAxis2);
    GraphCalcSelectedIntervalVertical3 ->setData (vertical3_x, vertical3_y);
    pen.setWidth (1);
    pen.setColor (QColor(Qt::red));
    GraphCalcSelectedIntervalVertical3->setPen (pen);
    GraphCalcSelectedIntervalVertical3->removeFromLegend ();

    GraphCalcSelectedIntervalVertical4 = ui->pltCalc_EpsylonMfP->addGraph (ui->pltCalc_EpsylonMfP->xAxis, ui->pltCalc_EpsylonMfP->yAxis2);
    GraphCalcSelectedIntervalVertical4 ->setData (vertical4_x, vertical4_y);
    pen.setWidth (1);
    pen.setColor (QColor(Qt::red));
    GraphCalcSelectedIntervalVertical4->setPen (pen);
    GraphCalcSelectedIntervalVertical4->removeFromLegend ();

    GraphCalcSelectedIntervalHorizontal = ui->pltCalc_EpsylonMfP->addGraph (ui->pltCalc_EpsylonMfP->xAxis, ui->pltCalc_EpsylonMfP->yAxis2);
    GraphCalcSelectedIntervalHorizontal ->setData (horizontal_x, horizontal_y);
    pen.setWidth (1);
    pen.setColor (QColor(Qt::red));
    GraphCalcSelectedIntervalHorizontal->setPen (pen);
//  GraphCalcSelectedIntervalHorizontal->removeFromLegend ();
    GraphCalcSelectedIntervalHorizontal->setName (QString("mf (P=") + QString::number(NewCalcVal_Pi_1) + QString("..") + QString::number(NewCalcVal_Pi) + QString("кПа-1)"));

    ui->pltCalc_EpsylonMfP->replot ();

    // отображение выбранного интервала в полях ручного ввода интервала
    ui->spnCalcIntervalFrom->setValue (NewCalcVal_Pi_1);
    ui->spnCalcIntervalTo  ->setValue (NewCalcVal_Pi  );

    ShowCurrentCalcVals ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotSetRangeCoulombMohr_2 ()
{
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotSetRangeCoulombMohr_0 ()
{
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/**/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SetModeNew ()
{
    MainMode = mainmodeNew ;
    ui->lblMainTitle->setText ("Обработка данных экспериментов компрессионного сжатия мерзл. грунтов");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SetModeEdit ()
{
    MainMode = mainmodeEdit;
    ui->lblMainTitle->setText ("Обработка данных экспериментов компрессионного сжатия мерзл. грунтов");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SetModeView ()
{
    MainMode = mainmodeView;
    ui->lblMainTitle->setText ("Просмотр результатов обработки данных экспериментов компрессионного сжатия мерзл. грунтов");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: MainButtonsShow ()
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
void DialogProcessFrozenCmprs :: MainButtonsHide ()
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
void DialogProcessFrozenCmprs :: SlotApply ()
{
}
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SetCalcModeNone ()
{
    // выход из режима расчёта

    CalcMode = calcmodeNone;

    // открываем столбцы с галочками
    ui->tableWidget->setColumnHidden (1, false);
//  ui->tableWidget->setColumnHidden (2, false);

    // Устанавливаем запрет на выделение ячеек таблицы
    ui->tableWidget->setSelectionMode (QAbstractItemView::NoSelection);

    // открываем панель с графиками просмотра произведённого расчёта
//  ui->stkDiagramms->setCurrentIndex (4);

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
void DialogProcessFrozenCmprs :: SetCalcModeE ()
{
    SetCalcModeALL ();
}
void DialogProcessFrozenCmprs :: SetCalcModeFIC ()
{
}
void DialogProcessFrozenCmprs :: SetCalcModeALL ()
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

void DialogProcessFrozenCmprs :: CalcButtonsSetVisible ()
{
    bool main_editable = ((MainMode == mainmodeNew) || (MainMode == mainmodeEdit));

    // скрываем неиспользуемые кнопки
    ui->btnDiagramm0 ->setVisible (false);
    ui->btnDiagramm1 ->setVisible (false);
    ui->label_10     ->setVisible (false);

    if (false);

    else if (CalcMode == calcmodeNone)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcAllOk       ->setVisible (false);
        ui->btnCalcAllCancel   ->setVisible (false);
        ui->btnCalcAllClose    ->setVisible (false);

        ui->btnCalcAllOkTh     ->setVisible (false);
        ui->btnCalcAllCancelTh ->setVisible (false);
        ui->btnCalcAllCloseTh  ->setVisible (false);

        // показываем кнопки перехода к расчётам Fi, C и E
//      ui->btnDiagramm3 ->setVisible (main_editable);
//      ui->btnDiagramm4 ->setVisible (main_editable);
        ui->btnDiagramm3 ->setVisible (true );
    }
    else if (CalcMode == calcmodeE)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcAllOk       ->setVisible ( main_editable);
        ui->btnCalcAllCancel   ->setVisible ( main_editable);
        ui->btnCalcAllClose    ->setVisible (!main_editable);

        ui->btnCalcAllOkTh     ->setVisible ( main_editable);
        ui->btnCalcAllCancelTh ->setVisible ( main_editable);
        ui->btnCalcAllCloseTh  ->setVisible (!main_editable);

        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
    }
    else if (CalcMode == calcmodeFIC)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcAllOk       ->setVisible (false);
        ui->btnCalcAllCancel   ->setVisible (false);
        ui->btnCalcAllClose    ->setVisible (false);

        ui->btnCalcAllOkTh     ->setVisible (false);
        ui->btnCalcAllCancelTh ->setVisible (false);
        ui->btnCalcAllCloseTh  ->setVisible (false);

        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
    }
    else if (CalcMode == calcmodeALL)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcAllOk       ->setVisible ( main_editable);
        ui->btnCalcAllCancel   ->setVisible ( main_editable);
        ui->btnCalcAllClose    ->setVisible (!main_editable);

        ui->btnCalcAllOkTh     ->setVisible ( main_editable);
        ui->btnCalcAllCancelTh ->setVisible ( main_editable);
        ui->btnCalcAllCloseTh  ->setVisible (!main_editable);

        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
    }
}
/*------------------------------------------------------------------*/

void DialogProcessFrozenCmprs :: on_btnDiagramm1_clicked ()
{
    CalcMode = calcmodeNone;
    ui->stkDiagramms->setCurrentIndex (0);
}

void DialogProcessFrozenCmprs :: on_btnDiagramm2_clicked ()
{
    CalcMode = calcmodeNone;
    ui->stkDiagramms->setCurrentIndex (1);
}

void DialogProcessFrozenCmprs :: on_btnDiagramm3_clicked ()
{
    SetCalcModeE ();
}

void DialogProcessFrozenCmprs :: on_btnDiagramm3_2_clicked ()
{
    SetCalcModeE ();
}
void DialogProcessFrozenCmprs :: on_btnDiagramm4_clicked ()
{
    SetCalcModeFIC ();
}

void DialogProcessFrozenCmprs :: on_btnDiagramm0_clicked()
{
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: on_btnCalcFicOk_clicked ()
{
    // переход в режим отображения рассчитанных значений
    // и перерисовка
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

void DialogProcessFrozenCmprs :: on_btnCalcEOk_clicked ()
{
    // переход в режим отображения рассчитанных значений
    // и перерисовка
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

void DialogProcessFrozenCmprs :: on_btnCalcFicCancel_clicked ()
{
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

void DialogProcessFrozenCmprs :: on_btnCalcECancel_clicked ()
{
    SetCalcModeNone ();
    SlotShowProcessedData ();
}
void DialogProcessFrozenCmprs :: on_btnCalcFicClose_clicked ()
{
    SetCalcModeNone ();
    SlotShowProcessedData ();
}
void DialogProcessFrozenCmprs :: on_btnCalcEClose_clicked ()
{
    SetCalcModeNone ();
    SlotShowProcessedData ();
}
/*------------------------------------------------------------------*/
/* http://www.cyberforum.ru/cpp-builder/thread1379987.html          */
/*------------------------------------------------------------------*/
QColor DialogProcessFrozenCmprs :: ContrastTextColor (const QColor &BackgroundColor)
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
/* http://www.cyberforum.ru/qt/thread1323681.html                   */
/*------------------------------------------------------------------*/
QColor DialogProcessFrozenCmprs :: AutoColorForTrend ()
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
bool DialogProcessFrozenCmprs :: GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec)
{
    pObrazec->Pressure .clear ();
    pObrazec->Epsylon  .clear ();
    pObrazec->Ef       .clear ();
    pObrazec->KPorist  .clear ();
    pObrazec->mf       .clear ();
    pObrazec->EpsylonTh.clear ();

    pObrazec->PressureMax = 0.0;
    pObrazec->EpsylonMax  = 0.0;
    pObrazec->EfMax       = 0.0;
    pObrazec->KPoristMax  = 0.0;
    pObrazec->mfMax       = 0.0;


    if (pMainObject == 0) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_FrozenCmprs metadata;
    metadata.CDATA.OBRAZEC_DATA = Obrazcy[obrazcy_list_idx];
    bool db_result = false;
    db_result = pMainObject->DBGetRecExperimentMetaDataByObrazec_FrozenCmprs (&metadata);
    if (!db_result)
    {
//      pMainObject->ShowErr ("Ошибка при считывании данных!\nКод ошибки E2R61");
        return false;
    }
#ifdef __DELETED_FRAGMENT__
    // в описателе эксперимента есть информация о величине Sigma3
    pObrazec->Sigma3 = metadata.SIGMA3;
#endif /*__DELETED_FRAGMENT__*/
    // попутно заносим в структуру значение ID образца
//  pObrazec->ObrazecID =  Obrazcy[obrazcy_list_idx].ID;
    // также в описателе эксперимента есть информация о некоторых дополнительных параметрах, которые могут понадобиться, например, для отчёта
    pObrazec->GruntState       = metadata.CDATA.GRUNT_STATE;
    pObrazec->Equipment        = metadata.CDATA.EQUIPMENT  ;
    pObrazec->Beta             = metadata.BETA      ;
    pObrazec->IsThawing        = metadata.IS_THAWING;
    pObrazec->ExperimentMode   = metadata.CDATA.DESCRIPTION;
    pObrazec->ObrazecDiameter  = metadata.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;
    pObrazec->ObrazecHeight    = metadata.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
    pObrazec->Temperature      = metadata.Temperature;

    // считывание данных эксперимента из файла архива
    QString filename_in_db = metadata.CDATA.DATASOURCE_SETTINGS01;
    pExperimentData->ReadFromArchiveFile (filename_in_db);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }
#ifdef __DELETED_FRAGMENT__
    QVector <DataPoint_FrozenOedCompr> *p_data = pExperimentData->GetData ();
#endif /*__DELETED_FRAGMENT__*/
    QVector <DataPoint_Universal> *p_data = pExperimentData->GetData ();

    double max_pressure = 0.0;
    double max_epsylon  = 0.0;
    double max_k_porist = 0.0;
    double max_e_f      = 0.0;
    double max_m_f      = 0.0;

    int step_curr = 0;
    int step_next = 0;

    double no_val;
    TVoidValueWork::SetNoValue (no_val);

    // находится величина начального коэффициента пористости e0.
    // Сначала пробуем взять это значение из данных конкретного
    // образца, но если их нет, то берём значение из данных всей
    // пробы целиком
    double k_porist_0 = Obrazcy[obrazcy_list_idx].PORIST_E;
    if (!TVoidValueWork::HasValue (k_porist_0)) k_porist_0 = Proba.PORIST_E;
    else if (k_porist_0 <= 0.0)                 k_porist_0 = Proba.PORIST_E;
    if (!TVoidValueWork::HasValue (k_porist_0)) k_porist_0 = 0.0;
    else if (k_porist_0 <= 0.0)                 k_porist_0 = 0.0;


    double h, d_h_g, h1; // для расчёт отн. деформаций по оттаившему грунту
    h = pObrazec->ObrazecHeight * 1000.0;

    // инициализирующая точка (до начала нагружения)
    pObrazec->Pressure .append (0.0);
    pObrazec->Epsylon  .append (0.0);
    pObrazec->KPorist  .append (k_porist_0);
    pObrazec->EpsylonTh.append (no_val);
    pObrazec->Ef       .append (no_val);
    pObrazec->mf       .append (no_val);
    pObrazec->H        .append (h);
    pObrazec->deltaH   .append (0.0);
    pObrazec->FrozenThawedStateCode  .append (soil_st_frozen);
    pObrazec->FrozenThawedStateString.append ("мерзлый");


    for (int i=0; i<p_data->count(); i++)
    {
        // выбираем только те точки, где меняется номер щага
        bool store_point = false;
        if (i >= (p_data->count()-1)) store_point = true ;
        else
        {
            step_curr = p_data->at(i  ).StepNo;
            step_next = p_data->at(i+1).StepNo;
            if (step_next != step_curr) store_point = true ;
        }
        // eсли эта точка не находится на границе шага, то пропускается
        if (!store_point) continue;

        double curr_val_pressure;
        double curr_val_epsylon ;
        double curr_val_k_porist;
        double curr_val_e_f     ;
        double curr_val_m_f     ;
        double curr_val_deform  ;
        double curr_val_epsylon_th;

        curr_val_deform  = p_data->at(i).VerticalDeformation_mm;
        pObrazec->H        .append (h - curr_val_deform);
        pObrazec->deltaH   .append (curr_val_deform);

        curr_val_pressure = p_data->at(i).VerticalPress_kPa;
        curr_val_epsylon  = p_data->at(i).Epsylon1;

        pObrazec->Pressure.append (curr_val_pressure);
        pObrazec->Epsylon .append (curr_val_epsylon );

        curr_val_k_porist  = k_porist_0 - curr_val_epsylon * (1 + k_porist_0);
        pObrazec->KPorist.append (curr_val_k_porist);

        // расчёт отн. деформаций для оттаившего грунта

        // точка 0 (инициализирующая точка, Step 0) - точка начала эксперимента
        // точка 1 (переход с Step 0 в Step 1) - завершение сжатия мерзлого грунта перед оттаиванием
        // точка 2 (переход с Step 1 в Step 2) - процесс оттаивания, завершение повышения температуры
        // точка 3 (переход с Step 2 в Step 3) - завершение оттаивания, грунт стабилизировался, первая точка талого грунта

        if ((step_curr == 0) && (step_next == 1)) // точка завершения мерзлого участка
        {
            d_h_g = curr_val_deform;
            h1 = h - d_h_g;
        }
        pObrazec->deltaHg = d_h_g;
        pObrazec->H1      = h1   ;

        if (step_curr < 2)
        {
//          curr_val_epsylon_th = 0.0;
            curr_val_epsylon_th = no_val;
        }
        else if (h1 < 1.0e-5)
        {
//          curr_val_epsylon_th = 0.0;
            curr_val_epsylon_th = no_val;
        }
        else
        {
            curr_val_epsylon_th = (curr_val_deform - d_h_g) / h1;
        }
        pObrazec->EpsylonTh.append (curr_val_epsylon_th);

        // если ещё не было добавлено 2 точки данных, то рассчитать Eoed пока невозможно
        if ((pObrazec->Pressure.count() < 2) || (pObrazec->Epsylon.count() < 2))
        {
//          curr_val_e_f   = 0.0;
//          curr_val_m_f   = 0.0;
            curr_val_e_f   = no_val;
            curr_val_m_f   = no_val;
        }
        // если уже более одной точки данных было добавлено, то можно рассчитать Eoed
        else // if ((pObrazec->Pressure.count() >= 2) && (pObrazec->Epsylon.count() >= 2))
        {
            int j = (pObrazec->Pressure.count() < pObrazec->Epsylon.count()) ? (pObrazec->Pressure.count()-1) : (pObrazec->Epsylon.count()-1);
            double delta_pressure = pObrazec->Pressure.at(j) - pObrazec->Pressure.at(j-1);
            double delta_epsylon  = pObrazec->Epsylon .at(j) - pObrazec->Epsylon .at(j-1);
            curr_val_m_f   = (delta_pressure > 1.0e-7) ? (delta_epsylon / delta_pressure) : 0.0;
            curr_val_e_f   = (curr_val_m_f   > 1.0e-7) ? (pObrazec->Beta / curr_val_m_f ) : 0.0;
        }
        pObrazec->Ef  .append (curr_val_e_f  );
        pObrazec->mf  .append (curr_val_m_f  );

        if (curr_val_pressure > max_pressure) max_pressure = curr_val_pressure;
        if (curr_val_epsylon  > max_epsylon ) max_epsylon  = curr_val_epsylon ;
        if (curr_val_k_porist > max_k_porist) max_k_porist = curr_val_k_porist;
        if (curr_val_e_f      > max_e_f     ) max_e_f      = curr_val_e_f     ;
        if (curr_val_m_f      > max_m_f     ) max_m_f      = curr_val_m_f     ;


        // нахождение параметра "тип мерзлый/талый"
        bool is_thawed = pObrazec->IsThawing;
        TSoilSt soil_state = soil_st_frozen;
        if (is_thawed)    // если это эксперимент с оттаиванием
        {
            // для точек начиная с первой точки после завершения оттаивания ставится признак талого грунта
            // точка 0 (инициализирующая точка, Step 0) - точка начала эксперимента
            // точка 1 (переход с Step 0 в Step 1) - завершение сжатия мерзлого грунта перед оттаиванием
            // точка 2 (переход с Step 1 в Step 2) - процесс оттаивания, завершение повышения температуры
            // точка 3 (переход с Step 2 в Step 3) - завершение оттаивания, грунт стабилизировался, первая точка талого грунта
            int k = pObrazec->EpsylonTh.count () - 1;
            if (k < 0);
            else if (k < 2) soil_state = soil_st_frozen    ;
            else if (k < 3) soil_state = soil_st_is_thawing;
            else            soil_state = soil_st_thawed    ;
        }

        QString soil_st_str = "";
        if (0);
        else if (soil_state == soil_st_frozen    ) soil_st_str = "мерзлый";
        else if (soil_state == soil_st_is_thawing) soil_st_str = "оттаивание";
        else if (soil_state == soil_st_thawed    ) soil_st_str = "талый";

        pObrazec->FrozenThawedStateCode  .append (soil_state );
        pObrazec->FrozenThawedStateString.append (soil_st_str);
    }

    pObrazec->PressureMax = max_pressure;
    pObrazec->EpsylonMax  = max_epsylon ;
    pObrazec->KPoristMax  = max_k_porist;
    pObrazec->EfMax       = max_e_f     ;
    pObrazec->mfMax       = max_m_f     ;

    return true ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
bool DialogProcessFrozenCmprs :: GetPointsForExperiment (int obrazcy_list_idx, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1,
                                                     double &max_epsilon1, double &max_deviator, double &max_sigma1, double &sigma3, int &first_act_point)
{
    epsilon1.clear ();
    deviator.clear ();
    sigma1  .clear ();
    max_epsilon1 = 0.0;
    max_deviator = 0.0;
    max_sigma1   = 0.0;
    sigma3       = 0.0;

    if (pMainObject == 0) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Prs3 metadata;
    metadata.CDATA.OBRAZEC_DATA = Obrazcy[obrazcy_list_idx];
    bool db_result = false;
    db_result = pMainObject->DBGetRecExperimentMetaDataByObrazec_Prs3 (&metadata);
    if (!db_result)
    {
        pMainObject->ShowErr ("Ошибка при считывании данных!\nКод ошибки E2R61");
        return false;
    }

    sigma3 = metadata.SIGMA3;

    QString filename_in_db = metadata.CDATA.DATASOURCE_SETTINGS01;
    pExperimentData->ReadFromArchiveFile (filename_in_db);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }

    QVector <DataPoint_TriaxialCompression> *p_data = pExperimentData->GetData ();

    first_act_point = -1;

    for (int i=0; i<p_data->count(); i++)
    {
        double curr_val_epsylon1 = p_data->at(i).Epsylon1    ;
        double curr_val_deviator = p_data->at(i).Deviator_kPa;
        double curr_val_sigma1   = p_data->at(i).VerticalPress_kPa;

        epsilon1.append (curr_val_epsylon1);
        deviator.append (curr_val_deviator);
        sigma1  .append (curr_val_sigma1  );

        if (curr_val_epsylon1 > max_epsilon1) max_epsilon1 = curr_val_epsylon1;
        if (curr_val_deviator > max_deviator) max_deviator = curr_val_deviator;
        if (curr_val_sigma1   > max_sigma1  ) max_sigma1   = curr_val_sigma1  ;

        if (first_act_point < 0)
        {
            if (p_data->at(i).Trajectory == DataPoint_TriaxialCompression::trjCTC)
            {
                first_act_point = i;
            }
        }
    }

    return true ;
}
*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotOnTableClicked (int Row, int Column)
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
/*------------------------------------------------------------------*/
/*
void DialogProcessFrozenCmprs :: SaveGraphForCalcE (TGraphForCalcE &Graph, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1)
{
    int n = epsilon1.count ();
    if (deviator.count() < n) n = deviator.count ();
    if (sigma1  .count() < n) n = sigma1  .count ();

    Graph.Deviator.clear ();
    Graph.Epsylon1.clear ();
    Graph.Sigma1  .clear ();

    Graph.Deviator.squeeze ();
    Graph.Epsylon1.squeeze ();
    Graph.Sigma1  .squeeze ();

    for (int i=0; i<n; i++)
    {
        Graph.Deviator.append (deviator[i]);
        Graph.Epsylon1.append (epsilon1[i]);
        Graph.Sigma1  .append (sigma1  [i]);
    }
}
*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotPlotCalcEMouseClick (QMouseEvent *Event)
{
    // Event
    QList <QCPGraph *> sel_graphs = ui->pltCalc_EpsylonMfP->selectedGraphs ();
//  qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_graphs.count ();

    Q_UNUSED (Event)
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotPlotCalcSelectChanged ()
{
/* !!!ATT!!! раньше предполагалось, что в списке образцов пользователь может выбирать
             несколько штук, чтобы видеть наглядно их данные на графике и иметь возможность
             сравнивать. Затем уже щёлкая по конкретной криввой на графике он выбирает
             образец, над которым будут производиться расчёты
             Сейчас принят другой порядок - пользователь выбирает в списке только один
             образец и именно над ним и будут вестись расчёты.
             Соответственно, метод выбора образца для расчёта при щелчке на кривой
             графика больше не требуется

    QList <QCPGraph *> sel_graphs = ui->pltCalc_EpsylonEoed->selectedGraphs ();
    int sel_count = sel_graphs.count ();
    qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_count;

    // поиск номера выделенного графика
    SelectedGraphForCalcAll = -1;
    if (sel_count > 0)
    {
        for (int i=0; i<GparhsForCalcAll.count(); i++)
        {
            if (GparhsForCalcAll[i].pGraph == sel_graphs[0]) {SelectedGraphForCalcAll = i; break;}
        }
    }

    // перерисовка графиков
//  SlotRepaintAndRecalc ();

    // вызов процедуры расчёта параметров для эксперимента, график которого был выделен
    CalcParams ();
*/
}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* Вызов ф-ции пересчёта Eoed ref при изменении Pref                */
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotPrefChanged ()
{
    CalcParamsRef ();
    ShowCurrentCalcVals ();
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/*   нахождение значений расчётных параметров, то есть, собственно  */
/*  обработка, а также подсчёт различных координат для отображения  */
/*  результатов на графиках                                         */
/*------------------------------------------------------------------*/
bool DialogProcessFrozenCmprs :: CalcParams ()
{
    bool result = false;

    TVoidValueWork :: SetNoValue (NewCalcVal_Pi     );
    TVoidValueWork :: SetNoValue (NewCalcVal_Pi_1   );
    TVoidValueWork :: SetNoValue (NewCalcVal_Ef     );
    TVoidValueWork :: SetNoValue (NewCalcVal_mf     );
    TVoidValueWork :: SetNoValue (NewCalcVal_Kporist);
    TVoidValueWork :: SetNoValue (NewCalcVal_Ath    );
    TVoidValueWork :: SetNoValue (NewCalcVal_mth    );

    if (GraphCalcEoed) ui->pltCalc_EpsylonMfP->removeGraph (GraphCalcEoed);
    GraphCalcEoed = 0;
    ui->pltCalc_EpsylonMfP->replot ();

    if ((SelectedGraphForCalcAll < 0) || (SelectedGraphForCalcAll >= GparhsForCalcAll.count()))
    {
        return false;
    }

    int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    if (sel_idx <  0                            ) return false;
    if (sel_idx >= ProcessDataForObrazcy.count()) return false;

    /// <!-- ------------------------------------ -->
    /// # Расчёт для варианта без оттаивания

    int n = ProcessDataForObrazcy[sel_idx].Epsylon.count ();
    if (ProcessDataForObrazcy[sel_idx].Pressure.count () < n) n = ProcessDataForObrazcy[sel_idx].Pressure.count ();
    if (ProcessDataForObrazcy[sel_idx].mf      .count () < n) n = ProcessDataForObrazcy[sel_idx].mf      .count ();

    ESecLine_X1 = 0.0;
    ESecLine_Y1 = 0.0;

    bool is_thawed = ProcessDataForObrazcy.at(sel_idx).IsThawing;


    /// <!-- --------------------------------------------- -->
    /// # Расчёт для варианта без оттаивания
    /// <!-- --------------------------------------------- -->

    if (!is_thawed)
    {

    // Заполнение таблицы данных по интервалам
//  ui->tblCalc->setSelectionMode (QAbstractItemView::NoSelection);
    ui->tblCalc->setSelectionMode (QAbstractItemView::SingleSelection);
    ui->tblCalc->resizeColumnsToContents ();
    ui->tblCalc->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tblCalc->horizontalHeader()->setStretchLastSection (true);
    // создание столбцов в таблице данных
    ui->tblCalc->setColumnCount (8);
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
    QTableWidgetItem *newItem5 = new QTableWidgetItem(QString("mf i (кПа-1)"));
    ui->tblCalc->setHorizontalHeaderItem (5, newItem5);
    QTableWidgetItem *newItem6 = new QTableWidgetItem(QString("E i (кПа)"));
    ui->tblCalc->setHorizontalHeaderItem (6, newItem6);
/*
    QTableWidgetItem *newItem7 = new QTableWidgetItem(QString("Kпорист i"));
    ui->tblCalc->setHorizontalHeaderItem (7, newItem7);
*/
    // скрываем вертикальный заголовок
    ui->tblCalc->verticalHeader()->setHidden (true);
    // делаем первые три столбца минимальной ширины
    ui->tblCalc->horizontalHeader()->resizeSection (0, 40);
    ui->tblCalc->horizontalHeader()->resizeSection (1, 40);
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

        for (col=0; col<20; col++)    // 20 - это просто число, которое заведомо больше чем реальное число столбцов, которое нужно сделать в таблице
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
/*
            // столбец 5 - Eoed
            else if (col == 5)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Eoed.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
//              ui->tblCalc->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }
*/
            // столбец 5 - mf i (кПа-1)
            else if (col == 5)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).mf.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
            }

            // столбец 6 - E i (кПа)
            else if (col == 6)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Ef.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
            }
/*
            // столбец 7 - Kпорист i
            else if (col == 7)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).KPorist.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalc->setItem (i-1, col, p_item[col]);
            }
*/
            else break;

        } // end for col

    } // end for row


    // создание графиков диаграмм
    QVector <double> mf_x;
    QVector <double> mf_y;
    for (int i=1; i<n; i++)
    {
        double x_1 = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i-1);
        double x   = ProcessDataForObrazcy.at(sel_idx).Pressure.at(i  );
        double y_1 = ProcessDataForObrazcy.at(sel_idx).mf      .at(i-1);
        double y   = ProcessDataForObrazcy.at(sel_idx).mf      .at(i  );

        Q_UNUSED (y_1)

        if (x_1 >= x) continue;

        if (i == 1)
        {
            mf_x.append (x_1);
            mf_y.append (y  );
        }

        mf_x.append (x);
        mf_y.append (y);
    }

    GraphCalcEoed = ui->pltCalc_EpsylonMfP->addGraph (ui->pltCalc_EpsylonMfP->xAxis, ui->pltCalc_EpsylonMfP->yAxis2);
    GraphCalcEoed ->setData (mf_x, mf_y);
    GraphCalcEoed->setPen (QColor(Qt::darkGray));
    GraphCalcEoed->setLineStyle (QCPGraph::lsStepRight);
    GraphCalcEoed->setName ("mf(p)");
    ui->pltCalc_EpsylonMfP->yAxis2->setRange (0.0, (ProcessDataForObrazcy.at(sel_idx).mfMax * 1.5));

    // move bars above graphs and grid below bars:
    ui->pltCalc_EpsylonMfP->addLayer("abovemain", ui->pltCalc_EpsylonMfP->layer("main"), QCustomPlot::limAbove);
    ui->pltCalc_EpsylonMfP->addLayer("belowmain", ui->pltCalc_EpsylonMfP->layer("main"), QCustomPlot::limBelow);
    GraphCalcEoed->setLayer("abovemain");
    ui->pltCalc_EpsylonMfP->xAxis->grid()->setLayer("belowmain");
    ui->pltCalc_EpsylonMfP->yAxis->grid()->setLayer("belowmain");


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


    }

    /// <!-- ------------------------------------ -->
    /// # Расчёт для варианта с оттаиванием

    else
    {

    // Заполнение таблицы данных по интервалам
    ui->tblCalcTh->setSelectionMode (QAbstractItemView::NoSelection);
//  ui->tblCalcTh->setSelectionMode (QAbstractItemView::SingleSelection);
    ui->tblCalcTh->resizeColumnsToContents ();
    ui->tblCalcTh->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tblCalcTh->horizontalHeader()->setStretchLastSection (true);
    // создание столбцов в таблице данных
    ui->tblCalcTh->setColumnCount (7);
    // формирование заголовков таблицы данных
    QTableWidgetItem *newItemTh0 = new QTableWidgetItem(QString("№"));
    ui->tblCalcTh->setHorizontalHeaderItem (0, newItemTh0);
    QTableWidgetItem *newItemTh1 = new QTableWidgetItem(QString("P (кПа)"));
    ui->tblCalcTh->setHorizontalHeaderItem (1, newItemTh1);
    QTableWidgetItem *newItemTh2 = new QTableWidgetItem(QString("h (мм)"));
    ui->tblCalcTh->setHorizontalHeaderItem (2, newItemTh2);
    QTableWidgetItem *newItemTh3 = new QTableWidgetItem(QString("Δh (мм)"));
    ui->tblCalcTh->setHorizontalHeaderItem (3, newItemTh3);
    QTableWidgetItem *newItemTh4 = new QTableWidgetItem(QString("ε (д.е.)"));
    ui->tblCalcTh->setHorizontalHeaderItem (4, newItemTh4);
    QTableWidgetItem *newItemTh5 = new QTableWidgetItem(QString("εth (д.е.)"));
    ui->tblCalcTh->setHorizontalHeaderItem (5, newItemTh5);
    QTableWidgetItem *newItemTh6 = new QTableWidgetItem(QString("сост. грунта"));
    ui->tblCalcTh->setHorizontalHeaderItem (6, newItemTh6);

    // скрываем вертикальный заголовок
    ui->tblCalcTh->verticalHeader()->setHidden (true);
    // делаем первые три столбца минимальной ширины
//  ui->tblCalcTh->horizontalHeader()->resizeSection (0, 40);
//  ui->tblCalcTh->horizontalHeader()->resizeSection (1, 40);
//  ui->tblCalcTh->horizontalHeader()->resizeSection (2, 40);
    // первоначально очищаем таблицу данных
    ui->tblCalcTh->setRowCount (0);

    int row_number = -1;

    ThawedApproxPoints_X.clear ();
    ThawedApproxPoints_Y.clear ();

    ThawedApproxPoints_X.squeeze ();
    ThawedApproxPoints_Y.squeeze ();

    // заполнение таблицы данными по образцам
    for (int i=0; i<n; i++)
    {
        QString val;
        QTableWidgetItem *p_item[20];
        int col;
        TSoilSt soil_state  = ProcessDataForObrazcy [sel_idx].FrozenThawedStateCode   [i];
        QString soil_st_str = ProcessDataForObrazcy [sel_idx].FrozenThawedStateString [i];

        // добавление новой строки в таблицу
        ui->tblCalcTh->insertRow (i);
        col = 0;

        for (col=0; col<20; col++) // 20 - это просто число, которое заведомо больше чем реальное число столбцов, которое нужно сделать в таблице
        {
            if (false); // просто для удобства форматирования

            // столбец 0 - порядковый номер точки
            else if (col == 0)
            {
                QString number_str = " - ";
                // если грунт ещё не талый, то номер точки - пустой
                // 1-ая точка после завершения оттаивания - номер 1
                // далее по нарастающей
                if (soil_state == soil_st_thawed)
                {
                    if (row_number <= 0) row_number = 1; // первая точка в момент перехода к талому грунту
                    else                 row_number ++ ;
                    number_str = QString::number (row_number);
                }

                val = number_str;
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalcTh->setItem (i, col, p_item[col]);
//              ui->tblCalcTh->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 1 - P
            else if (col == 1)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Pressure.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalcTh->setItem (i, col, p_item[col]);
//              ui->tblCalcTh->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 2 - h (мм)
            else if (col == 2)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).H.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalcTh->setItem (i, col, p_item[col]);
//              ui->tblCalcTh->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 3 - Δh (мм)
            else if (col == 3)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).deltaH.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalcTh->setItem (i, col, p_item[col]);
//              ui->tblCalcTh->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 4 - Epsylon
            else if (col == 4)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).Epsylon.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalcTh->setItem (i, col, p_item[col]);
//              ui->tblCalcTh->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 5 - EpsylonTh
            else if (col == 5)
            {
                val = QString::number (ProcessDataForObrazcy.at(sel_idx).EpsylonTh.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalcTh->setItem (i, col, p_item[col]);
//              ui->tblCalcTh->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 6 - сост. грунта
            else if (col == 6)
            {
/*
                QString soil_st_str = "";

                if (0);
                else if (soil_state == soil_st_frozen    ) soil_st_str = "мерзлый";
                else if (soil_state == soil_st_is_thawing) soil_st_str = "оттаивание";
                else if (soil_state == soil_st_thawed    ) soil_st_str = "талый";
*/

                val = soil_st_str;
                p_item[col] = new QTableWidgetItem (val);
                ui->tblCalcTh->setItem (i, col, p_item[col]);
//              ui->tblCalcTh->item(i-1, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }
            else break;

        } // end for col


        if (soil_state == soil_st_thawed)
        {
            ThawedApproxPoints_X.append (ProcessDataForObrazcy.at(sel_idx).Pressure .at(i));
            ThawedApproxPoints_Y.append (ProcessDataForObrazcy.at(sel_idx).EpsylonTh.at(i));
        }

    } // end for row

    ui->lblCalcH1 ->setText (QString::number (ProcessDataForObrazcy.at(sel_idx).H1     ));
    ui->lblCalcdHg->setText (QString::number (ProcessDataForObrazcy.at(sel_idx).deltaHg));


    // расчёт Ath и mth для варианта с оттаиванием
    if ((ThawedApproxPoints_X.count () > 0) && (ThawedApproxPoints_Y.count () > 0))
    {
        CalcAthAndMth ();

        // перенесено в метод ShowCurrentCalcVals
//      ui->lblCalcH1 ->setText (QString::number (NewCalcVal_Ath));
//      ui->lblCalcdHg->setText (QString::number (NewCalcVal_mth));
    }

    }


    return result;
}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* Обсчёт параметров, зависящих от Pref при изменении его значения  */
/*------------------------------------------------------------------*/
bool DialogProcessFrozenCmprs :: CalcParamsRef ()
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

        TDataForFrozenEoedPowerFunApprox::TOneIntervalData interval;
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
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
bool DialogProcessFrozenCmprs :: ApproximateEpsylonByPoynomNearPointP (double PVal)
{
    // аппроксимация графика epsylon (p)

    int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    if (sel_idx <  0                            ) return false;
    if (sel_idx >= ProcessDataForObrazcy.count()) return false;

//  int n = (TimeMinSQRT.size() <= Epsylon.size()) ? TimeMinSQRT.size() : Epsylon.size();
    int n = (ProcessDataForObrazcy.at(sel_idx).Pressure.size() <= ProcessDataForObrazcy.at(sel_idx).Epsylon.size()) ? ProcessDataForObrazcy.at(sel_idx).Pressure.size() : ProcessDataForObrazcy.at(sel_idx).Epsylon.size();

//  qDebug () << "---- 1 ----" << "ApproximateEpsylonByPoynomNearPointP" << ", PVal=" << PVal;

    double x_used [n];
    double y_used [n];
    double x_min = 0.0;
    double x_max = 0.0;

//  qDebug () << "---- 2 ----" << "ApproximateEpsylonByPoynomNearPointP";

    // аппроксимируем данные текущего отрезка полиномом, для чего:

//  const int PolynomPower = 3; //2;
    int PolynomPower = 3; //2;

    int polynom_cnt = 0;
    int polynom_cnt_max = PolynomPower + 2;  // достаточное для аппроксимации количество точек

//  qDebug () << "---- 3 ----" << "ApproximateEpsylonByPoynomNearPointP" << ", polynom_cnt_max=" << polynom_cnt_max << ", n=" << n;

//  if (n < polynom_cnt_max) return false;
    while (n < polynom_cnt_max)
    {
        if (0);
        else if ((PolynomPower > 2) && (polynom_cnt_max > (PolynomPower+1))) polynom_cnt_max -- ;
        else if (PolynomPower > 2) {PolynomPower = 2; polynom_cnt_max = 3;}
        else return false;
    }

//  qDebug () << "---- 4 ----" << "ApproximateEpsylonByPoynomNearPointP";

    // находим интервал, к которому относится PVal и устанавливаем конец
    // этого интервала в качестве стартовой точки для заполнения массива
    // точек аппроксимации
    int i_left  = -1;    double p_left  = 0.0;
    int i_right = -1;    double p_right = 0.0;

//  qDebug () << "---- 5 ----" << "ApproximateEpsylonByPoynomNearPointP";

    for (int i=1; i<n; i++)
    {
        double p   = ProcessDataForObrazcy.at(sel_idx).Pressure [i  ];
        double p_1 = ProcessDataForObrazcy.at(sel_idx).Pressure [i-1];

//  qDebug () << "---- 5+" << i << " ----" << "ApproximateEpsylonByPoynomNearPointP" << "PVal=" << PVal << ", p=" << p << ", p_1=" << p_1;

        if ((PVal >= p_1) && (PVal <= p))
        {
            i_left  = i;    p_left  = p;
            i_right = i;    p_right = p;
            break;
        }
    }

//  qDebug () << "---- 6 ----" << "ApproximateEpsylonByPoynomNearPointP" << ", i_left=" << i_left << ", i_right=" << i_right << ", p_left=" << p_left << ", p_right=" << p_right;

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

//  qDebug () << "---- 7 ----" << "ApproximateEpsylonByPoynomNearPointP" << ", i_left=" << i_left << ", i_right=" << i_right << ", p_left=" << p_left << ", p_right=" << p_right;

    // заполнение массивов точек, участвующих в аппроксимации Epsylon (P)
    // точки будут добавляться поочерёдно справа и слева от стартовой пока не наберётся
    // достаточное количество

    bool exit_flag = false;
    char curr_dir = 'R'; // начнётся поиск справа от PVal
    bool dir_enabled_left  = true;
    bool dir_enabled_right = true;

//  qDebug () << "---- 8 ----" << "ApproximateEpsylonByPoynomNearPointP";

    while (!exit_flag)
    {
        if (curr_dir == 'R') // поиск точек справа от PVal
        {

//          qDebug () << "---- 8 Right ----" << "ApproximateEpsylonByPoynomNearPointP";

            int i = i_right + 1;
            do
            {
                if (i >= n) {dir_enabled_right = false; break;} // запрещаем справа если дошли до правого края
                double p     = ProcessDataForObrazcy.at(sel_idx).Pressure [i  ];
                double eps   = ProcessDataForObrazcy.at(sel_idx).Epsylon  [i  ];
                double p_1   = ProcessDataForObrazcy.at(sel_idx).Pressure [i-1];
                double eps_1 = ProcessDataForObrazcy.at(sel_idx).Epsylon  [i-1];

//              qDebug () << "---- 8 Right ----" << "ApproximateEpsylonByPoynomNearPointP" << ", p=" << p << ", eps=" << eps << ", p_1=" << p_1 << ", eps_1=" << eps_1;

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

//      qDebug () << "---- 9 ----" << "ApproximateEpsylonByPoynomNearPointP";

        else if (curr_dir == 'L') // поиск точек слева от PVal
        {

//          qDebug () << "---- 9 L ----" << "ApproximateEpsylonByPoynomNearPointP";

            int i = i_left; // - 1;
            do
            {
                if (i <= 0) {dir_enabled_left = false; break;} // запрещаем слева если дошли до левого края
                double p     = ProcessDataForObrazcy.at(sel_idx).Pressure [i  ];
                double eps   = ProcessDataForObrazcy.at(sel_idx).Epsylon  [i  ];
                double p_1   = ProcessDataForObrazcy.at(sel_idx).Pressure [i-1];
                double eps_1 = ProcessDataForObrazcy.at(sel_idx).Epsylon  [i-1];

//              qDebug () << "---- 9 L ----" << "ApproximateEpsylonByPoynomNearPointP" << ", p=" << p << ", eps=" << eps << ", p_1=" << p_1 << ", eps_1=" << eps_1;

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

//      qDebug () << "---- 10 ----" << "ApproximateEpsylonByPoynomNearPointP";

        // если уже набрано достаточное количество точек для
        // аппроксимации, то прекращаем поиск
        if (polynom_cnt >= polynom_cnt_max) {break; exit_flag = true;} // exit_flag - на всякий случай

//      qDebug () << "---- 11 ----" << "ApproximateEpsylonByPoynomNearPointP";

        // выбор следующего направления поиска
        if (curr_dir == 'L')
        {
            if      (dir_enabled_right) curr_dir = 'R';
            else if (dir_enabled_left ) curr_dir = 'L';
            // если некуда дальше искать ни влево ни вправо, то прекращаем поиск точек для аппроксимации
            else                        {break; exit_flag = true;} // exit_flag - на всякий случай
        }

//      qDebug () << "---- 12 ----" << "ApproximateEpsylonByPoynomNearPointP";

        if (curr_dir == 'R')
        {
            if      (dir_enabled_left ) curr_dir = 'L';
            else if (dir_enabled_right) curr_dir = 'R';
            // если некуда дальше искать ни влево ни вправо, то прекращаем поиск точек для аппроксимации
            else                        {break; exit_flag = true;} // exit_flag - на всякий случай
        }
/*
        for (int i=0; i<polynom_cnt; i++)
        {
            qDebug () << "---- 12-A ----" << "ApproximateEpsylonByPoynomNearPointP" << ", x_used[" << i << "]=" << x_used[i] << ", y_used[" << i << "=" << y_used[i];
        }
*/
//      qDebug () << "---- 13 ----" << "ApproximateEpsylonByPoynomNearPointP";

    }

//  qDebug () << "---- 14 ----" << "ApproximateEpsylonByPoynomNearPointP";

    for (int i=0; i<polynom_cnt; i++)
    {
        double p = x_used [i];
        if (p > x_max) x_max = p;
        if (p < x_min) x_min = p;

        EpsApproxPmin = x_min;
        EpsApproxPmax = x_max;
    }
//  qDebug () << "---- 14A ----" << "ApproximateEpsylonByPoynomNearPointP" << ", EpsApproxPmin=" << EpsApproxPmin << ", EpsApproxPmax=" << EpsApproxPmax;


//  qDebug () << "---- 15 ----" << "ApproximateEpsylonByPoynomNearPointP";

    // построение полинома заданной степени
    TMathMethods MathMethods;
    double coef   [PolynomPower+1];

//  qDebug () << "---- 16 ----" << "ApproximateEpsylonByPoynomNearPointP";

    MathMethods.PolynomApproximation (polynom_cnt, (double *)x_used, (double *)y_used, PolynomPower, (double *)coef);

//  qDebug () << "---- 17 ----" << "ApproximateEpsylonByPoynomNearPointP";
/*
    for (int i=0; i<=PolynomPower; i++)
    {
        qDebug () << "---- 17-A ----" << "ApproximateEpsylonByPoynomNearPointP" << ", coef[" << i << "]=" << coef[i];
    }
*/
    PolynomCoef.clear ();
    for (int j=0; j<=PolynomPower; j++) PolynomCoef.append (coef[j]); // когда глобальный вектор PolynomCoef задан, можно использовать функцию Polynom

//  qDebug () << "---- 18 ----" << "ApproximateEpsylonByPoynomNearPointP";

    return true ;
}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotShowEpsylonApproxPref ()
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
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: SlotShowEoedApproxPowerFun ()
{
#ifdef __DELETED_FRAGMENT__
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
#endif /*__DELETED_FRAGMENT__*/
}

/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: ShowReportPanel ()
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
void DialogProcessFrozenCmprs :: MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsFrozenCmprs &argReportFrozenCmprs)
{
//  argReportCmprs.ClearData ();

    if (ProcessDataForObrazcy.count() < 1) return;
//  if (!ProcessData.IsProcessed_Eoed () ) return;    // если ещё не рассчитаны параметры, то возврат

    int obrazec_idx_for_common_data = -1; // образец, из данных которого будут взяты некоторые общие данные для отчёта

    // Заполнение общих данных

    // выбираем образец, из данных которого будут взяты некоторые общие данные для отчёта
    // находим первый образец, используемый в вычислениях
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagAll) {obrazec_idx_for_common_data = i; break;}
    }
    if (obrazec_idx_for_common_data < 0                              ) return;
    if (obrazec_idx_for_common_data >= ProcessDataForObrazcy.count ()) return;

    argReportFrozenCmprs.ExperimentCommonParams.Mode             = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
    argReportFrozenCmprs.ExperimentCommonParams.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
    argReportFrozenCmprs.ExperimentCommonParams.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
    argReportFrozenCmprs.ExperimentCommonParams.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
    argReportFrozenCmprs.Temperature                             = ProcessDataForObrazcy[obrazec_idx_for_common_data].Temperature;
    argReportFrozenCmprs.ExperimentCommonParams.SoilState        = ProcessDataForObrazcy[obrazec_idx_for_common_data].GruntState;

    // Заполнение данных текущей обработки

    // чтобы в отчёт передать изображение графика для отчёта (который в окне расчётов обычно не виден)
    // сначала делаем его видимым, потом копируем, потом снова скрываем
    {
        // чтобы учесть настройкм вывода графиков в отчётах, устанавливаем настройки и вывзываем перерисовку всего
        Report_Plot_Format.EpsylonDirection_Down = (argReportFrozenCmprs.AxisDir_Plot_Epsylon == reppltaxisdirDown);
        Report_Plot_Format.Pressure_Unit_MPa     = ((argReportFrozenCmprs.Format_Plot_Pressure.UnitName.toUpper() == "MPA") ||
                                                    (argReportFrozenCmprs.Format_Plot_Pressure.UnitName.toUpper() == "МПА")  );
        Report_Plot_Format.Legend                = argReportFrozenCmprs.Legend_Plot;
        Report_Plot_Format.LegendPos             = argReportFrozenCmprs.LegendPos_Plot;
        SlotShowProcessedData ();

        int cur_opened_page_index = ui->stkDiagramms->currentIndex();

        ui->stkDiagramms->setCurrentIndex (5);    // на вкладке с индексом 5 находятся графики epsylon(P) и epsylon_th(P) для отчёта
        argReportFrozenCmprs.PlotEpsylonMfP = ui->pltReport_EpsylonMfP->toPixmap (ui->pltReport_EpsylonMfP->viewport().width(), ui->pltReport_EpsylonMfP->viewport().height(), 2.0);
        argReportFrozenCmprs.PlotEpsylonThP = ui->pltReport_EpsylonThP->toPixmap (ui->pltReport_EpsylonThP->viewport().width(), ui->pltReport_EpsylonThP->viewport().height(), 2.0);
        ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);

        ui->stkDiagramms->setCurrentIndex (0);    // на вкладкe 0 предполагалось наличие графика K порист. для отчёта
        argReportFrozenCmprs.PlotKPoristSigma = ui->pltReport_KPoristSigma->toPixmap (ui->pltReport_KPoristSigma->viewport().width(), ui->pltReport_KPoristSigma->viewport().height(), 2.0);

        ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);
    }

    // Занесение конкретных данных по расчёту в отчётную структуру по компрессионному сжатию

    int sel_idx = -1;
    for (int i=0; i<UsingForCalc.count(); i++) { if (UsingForCalc[i]) {sel_idx = i; break;} }
    if (sel_idx <  0                            ) return;
    if (sel_idx >= ProcessDataForObrazcy.count()) return;

    TProcessDataForOneObrazec pr_data = ProcessDataForObrazcy.at (sel_idx);

    argReportFrozenCmprs.IsThawed    = pr_data.IsThawing;

    argReportFrozenCmprs.Pressure  .clear ();
    argReportFrozenCmprs.Epsylon_f .clear ();
    argReportFrozenCmprs.DeltaH    .clear ();
    argReportFrozenCmprs.e_porist  .clear ();
    argReportFrozenCmprs.Ef        .clear ();
    argReportFrozenCmprs.mf        .clear ();
    argReportFrozenCmprs.Epsylon_th.clear ();
    argReportFrozenCmprs.H         .clear ();
    argReportFrozenCmprs.FrozenThawedState.clear ();
    int n = pr_data.Pressure .count();
    if (n > pr_data.Epsylon  .count()) n = pr_data.Epsylon  .count();
    if (n > pr_data.deltaH   .count()) n = pr_data.deltaH   .count();
    if (n > pr_data.KPorist  .count()) n = pr_data.KPorist  .count();
    if (n > pr_data.Ef       .count()) n = pr_data.Ef       .count();
    if (n > pr_data.mf       .count()) n = pr_data.mf       .count();
    if (n > pr_data.EpsylonTh.count()) n = pr_data.EpsylonTh.count();
    if (n > pr_data.H        .count()) n = pr_data.H        .count();
    if (n > pr_data.FrozenThawedStateString.count()) n = pr_data.FrozenThawedStateString.count();
    for (int i=0; i<n; i++)
    {
        argReportFrozenCmprs.Pressure  .append (pr_data.Pressure .at(i));
        argReportFrozenCmprs.Epsylon_f .append (pr_data.Epsylon  .at(i));
        argReportFrozenCmprs.DeltaH    .append (pr_data.deltaH   .at(i));
        argReportFrozenCmprs.e_porist  .append (pr_data.KPorist  .at(i));
        argReportFrozenCmprs.Ef        .append (pr_data.Ef       .at(i));
        argReportFrozenCmprs.mf        .append (pr_data.mf       .at(i));
        argReportFrozenCmprs.Epsylon_th.append (pr_data.EpsylonTh.at(i));
        argReportFrozenCmprs.H         .append (pr_data.H        .at(i));
        argReportFrozenCmprs.FrozenThawedState.append (pr_data.FrozenThawedStateString);
    }

    argReportFrozenCmprs.Pressure_i_1 = ProcessData.Pi_1;
    argReportFrozenCmprs.Pressure_i   = ProcessData.Pi  ;
    argReportFrozenCmprs.Ef_i         = ProcessData.Ef  ;
    argReportFrozenCmprs.mf_i         = ProcessData.mf   ;
//  argReportFrozenCmprs.Kporist      = ProcessData.Kporist;
    argReportFrozenCmprs.Epsylon_i    = ProcessData.Epsyloni;
    argReportFrozenCmprs.Epsylon_i_1  = ProcessData.Epsyloni_1;
    argReportFrozenCmprs.DeltaH_i     = ProcessData.DeltaHi;
    argReportFrozenCmprs.DeltaH_i_1   = ProcessData.DeltaHi_1;

    argReportFrozenCmprs.Ath          = ProcessData.Ath ;
    argReportFrozenCmprs.mth          = ProcessData.mth ;
}
void DialogProcessFrozenCmprs :: on_btnReportCreate_clicked ()
{
    if (ProcessDataForObrazcy.count() < 1) return;

    pMainObject->MakeWithDialogReportOfProcess_FrozenCmprs (pProbaDataModel, ProcessData);
    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs::on_btnReportView_clicked()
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
void DialogProcessFrozenCmprs::on_btnReportDelete_clicked()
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
    pMainObject->DBDelReportFileName_FrozenCmprs (&ProcessData);

    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
void DialogProcessFrozenCmprs :: on_btnReportNew_clicked ()
{
    on_btnReportCreate_clicked ();
}
/*------------------------------------------------------------------*/
bool DialogProcessFrozenCmprs :: WasReportMade (QString &argReportFileName)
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


/*------------------------------------------------------------------*/


void DialogProcessFrozenCmprs::on_btnTest1_clicked()
{
    if (ui->stkDiagramms->currentIndex() != 5) ui->stkDiagramms->setCurrentIndex (5);
    else                                       ui->stkDiagramms->setCurrentIndex (4);
}
/*------------------------------------------------------------------*/



void DialogProcessFrozenCmprs::on_pushButton_clicked()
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
double DialogProcessFrozenCmprs :: Polynom (double x)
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
double DialogProcessFrozenCmprs :: PolynomDeriv (double x)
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

void DialogProcessFrozenCmprs :: on_btnCalcAllOk_clicked ()
{
    CalcAllOk ();
}
void DialogProcessFrozenCmprs :: on_btnCalcAllOkTh_clicked ()
{
    CalcAllOk ();
}
void DialogProcessFrozenCmprs :: CalcAllOk ()
{
    // первоначальный сброс в структуре расчёта всех данных,
    // касающихся E

    TVoidValueWork :: SetNoValue (ProcessData.Pi_1);
    TVoidValueWork :: SetNoValue (ProcessData.Pi  );
    TVoidValueWork :: SetNoValue (ProcessData.Ef  );
    TVoidValueWork :: SetNoValue (ProcessData.mf  );
    TVoidValueWork :: SetNoValue (ProcessData.Porist_e0);
    TVoidValueWork :: SetNoValue (ProcessData.Kporist);
    TVoidValueWork :: SetNoValue (ProcessData.beta);
    TVoidValueWork :: SetNoValue (ProcessData.Epsyloni_1);
    TVoidValueWork :: SetNoValue (ProcessData.Epsyloni  );
    TVoidValueWork :: SetNoValue (ProcessData.DeltaHi_1 );
    TVoidValueWork :: SetNoValue (ProcessData.DeltaHi   );

    TVoidValueWork :: SetNoValue (ProcessData.Ath );
    TVoidValueWork :: SetNoValue (ProcessData.mth );

//  ProcessData.USED_EXP_ID = -1;
    ProcessData.USED_EXP.ClearData ();

    // внесение значений в структуру расчёта

    ProcessData.Pi_1       = NewCalcVal_Pi_1       ;
    ProcessData.Pi         = NewCalcVal_Pi         ;
    ProcessData.Ef         = NewCalcVal_Ef         ;
    ProcessData.mf         = NewCalcVal_mf         ;
    ProcessData.Porist_e0  = NewCalcVal_e0         ;
    ProcessData.Kporist    = NewCalcVal_Kporist    ;
    ProcessData.beta       = NewCalcVal_Beta       ;
    ProcessData.Epsyloni_1 = NewCalcVal_Epsylon1i_1;
    ProcessData.Epsyloni   = NewCalcVal_Epsylon1i  ;
    ProcessData.DeltaHi_1  = NewCalcVal_DeltaHi_1  ;
    ProcessData.DeltaHi    = NewCalcVal_DeltaHi    ;
    ProcessData.Ath        = NewCalcVal_Ath        ;
    ProcessData.mth        = NewCalcVal_mth        ;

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

void DialogProcessFrozenCmprs :: on_btnCalcAllCancel_clicked ()
{
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

void DialogProcessFrozenCmprs :: on_btnCalcAllClose_clicked ()
{
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

void DialogProcessFrozenCmprs :: ShowValOnLabel (QLabel *pLabel, double Val)
{
    if (TVoidValueWork :: HasValue (Val)) pLabel->setText (QString::number (Val));
    else                                  pLabel->setText ("???");
}


void DialogProcessFrozenCmprs::on_btnCalcAllCancelTh_clicked()
{
    SetCalcModeNone ();
    SlotShowProcessedData ();
}
void DialogProcessFrozenCmprs::on_btnCalcAllCloseTh_clicked()
{
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

/*------------------------------------------------------------------*/
/* функция и необходимые для неё данные, требуемые для расчёта      */
/* суммы квадратов отклонения прямой, аппроксимирующей касательную  */
/* к точкам графика EpsylonTh (P)                                   */
/*------------------------------------------------------------------*/
//static QVector <double> ApproxPoints_X;
//static QVector <double> ApproxPoints_Y;
static double CurrentCoefA;

static double NewCalcVal_ApproxA;
static double NewCalcVal_ApproxB;

static double SquareDistance (double a, double b)
{
    int n;
    n = ThawedApproxPoints_X.size ();
    if (ThawedApproxPoints_Y.size () < n) n = ThawedApproxPoints_Y.size ();

    double delta2 = 0.0;

    for (int i=0; i<n; i++)
    {
        double p, q;
        double x, y, lr;
        double delta;

        x = ThawedApproxPoints_X.at(i);    /* координата x */
        y = ThawedApproxPoints_Y.at(i);    /* координата y */
        p = a * x + b;                     /* высота аппроксимирующей прямой над осью X */
        delta = y - p;                     /* разница между реальной и аппроксимированной высотой над осью X */

        delta2 = delta2 + delta * delta;   /* сумма квадратов разниц */

        Q_UNUSED (q );
        Q_UNUSED (lr);
    }

    return -delta2; /* возвращается минус сумма квадратов, так как нам надо найти её минимум, а используем для этого алгоритм максимизации */
}

static double SquareDistanceWithCurrentA (double b)
{
    double a = CurrentCoefA;
    return SquareDistance (a, b);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* CalcAthAndMth - расчёт величин Ath и Mth путём проведения        */
/* аппроксимирующей касательной к точкам графика                    */
/*------------------------------------------------------------------*/
bool DialogProcessFrozenCmprs :: CalcAthAndMth ()
{
    // Ищется аппроксимирующая прямая, наиболее близкая к точкам графика
    // выбранного эксперимента.
    // Прямая ищется в виде y = A * x + B. Далее коэффициенты A и B будут
    // пересчитаны в значения Ath и Mth.
    // Принцип проведения аппроксимирующей прямой:
    // 0 - Задаётся максимальный и минимальный возможные углы наклона
    //     прямой (коэффициенты A). Выбирается текущий рассматриваемый
    //     диапазон углов, его границами становятся максимальный и
    //     минималный возможные углы. Ширина диапазона равна разнице
    //     между максимальным и минимальным углами.
    // 1 - Текущий рассматриваемый диапазон разбивается на n интерва-
    //     лов.
    // 2 - Для каждого интервала берётся его угол и ищется наилучшее
    //     смещение (коэффициент B). Наилучшее, это такое, при котором
    //     сумма квадратов расстояний от точек до прямой с заданным
    //     углом минимальна.
    // 3 - Находим тот угол, при котором результат оказался самым
    //     наилучшим.
    // 4 - Если ширина текущего рассматриваемого диапазона достаточно
    //     мала, то коэффициентом A искомой прямой считаем найденный
    //     наилучший угол, а коэффициентом B - то смещение, которое
    //     соответствует наилучшему результату. Конец поиска.
    //     Если же диапазон углов недостаточно мал, то поиск продол-
    //     жается.
    // 5 - Уменьшаем ширину текущего диапазона углов и выбираем его
    //     новые границы. Для этого берём найденный наилучший угол
    //     и откладываем от него в обе стороны по половине новой
    //     ширины диапазона. После чего повторяем все действия начиная
    //     с пункта 1.


    // экземпляр класса для мат. методов, будет использоваться для поиска
    // наилучших значений коэф-та B при фиксированных A
    TMathMethods m;

    // для вспомогательных целей находим индекс обсчитываемого графика
    // (образца) в списке образцов
    int sel_idx = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
    if (sel_idx <  0                            ) sel_idx = -1;
    if (sel_idx >= ProcessDataForObrazcy.count()) sel_idx = -1;

    // поиск границ возможных значений коэф-та B. Учитывая специфику
    // графика EpsylonTh (P), можно принять, что максимально возможное
    // смещение (коэффициент B) будет равно максимальному значению
    // EpsylonTh из всех имеющихся. Минимальное возможное смещение должно
    // быть 0 по физическому смыслу, но, учитывая, что экспериментальные
    // данные могут иметь различные отклонения, принимаем минимально
    // возможное смещение равным максимально возможному, но с минусом
    double b_max = 0.0;
    for (int i=0; i<ProcessDataForObrazcy.at(sel_idx).EpsylonTh.count(); i++)
    {
        double val = ProcessDataForObrazcy.at(sel_idx).EpsylonTh.at(i) * 10.0;
        if (val > b_max) b_max = val;
    }
    m.SetRangeX ((-b_max), b_max);
    // установка функции, которая будет максимизироваться
    m.SetFuncY (SquareDistanceWithCurrentA);


    // 0 - Задаётся максимальный и минимальный возможные углы наклона
    //     прямой (коэффициенты A). Выбирается текущий рассматриваемый
    //     диапазон углов, его границами становятся максимальный и
    //     минималный возможные углы. Ширина диапазона равна разнице
    //     между максимальным и минимальным углами.
    double a_max = 200.0 ; // соответствует наклону 89.71  градусов
//  double a_min = 0.0001; // соответствует наклону 0.0057 градусов
    double a_min = 0.0   ; // соответствует наклону 0.0    градусов

    double a0 = a_min;
    double ak = a_max;

    bool exit_flag = false;
    while (!exit_flag)
    {
//      qDebug () << "---------- 1 -------------";

        double diap_a = ak - a0;

//      qDebug () << "---------- 2 -------------";
        // 1 - Текущий рассматриваемый диапазон разбивается на n интерва-
        //     лов.
        int    n = 20;
        double delta_a = diap_a / n;

//      qDebug () << "---------- 3 -------------";
        // 2 - Для каждого интервала берётся его угол и ищется наилучшее
        //     смещение (коэффициент B). Наилучшее, это такое, при котором
        //     сумма квадратов расстояний от кругов до прямой с заданным
        //     углом минимальна.
        double a_array   [n+5];  // выделяется n+5 элементов, чтобы точно хватило
        double b_array   [n+5];  // выделяется n+5 элементов, чтобы точно хватило
        double res_array [n+5];  // выделяется n+5 элементов, чтобы точно хватило
        for (int i=0; i<(n+5); i++) {a_array[i] = -1.0; b_array[i] = -1.0; res_array[i] = -1e8;}
//      qDebug () << "---------- 4 -------------";

        int j = 0;
        double a_curr = a0;

//      qDebug () << "---------- 5 -------------";
        while (a_curr <= ak)
        {
            CurrentCoefA = a_curr;
            m.MaxYByX (b_array[j], res_array[j]);
//          qDebug () << "---------- 6 ------------- j=" << j << ", a_curr = " << a_curr << ", b = " << b_array[j] << ", res = " << res_array [j];
            a_array [j] = a_curr;

//          qDebug () << "---------- 7 -------------";
            if (a_curr == ak) break;
            a_curr = a_curr + delta_a;
            if (a_curr > ak) a_curr = ak;
            j ++ ;

            if (j >= (n+5)) break;
        }
//      qDebug () << "---------- 8 -------------";

        // 3 - Находим тот угол, при котором результат оказался самым
        //     наилучшим.
        double   a_best = a_array   [0];
        double res_best = res_array [0];
        int      i_best =            0;
        for (int i = 1; i<j; i++)
        {
            if (res_array[i] > res_best)
            {
                a_best   = a_array   [i];
                res_best = res_array [i];
                i_best   =            i;
            }
        }
//      qDebug () << "---------- 9 -------------";
        NewCalcVal_ApproxA = a_best;
        NewCalcVal_ApproxB = b_array [i_best];
//      NewCalcVal_FiCApproxB = b_array [i_best] * 1000.0; // пересчёт из МПа в кило
//      qDebug () << "---------- 10 -------------";

        // 4 - Если ширина текущего рассматриваемого диапазона достаточно
        //     мала, то коэффициентом A искомой прямой считаем найденный
        //     наилучший угол, а коэффициентом B - то смещение, которое
        //     соответствует наилучшему результату. Конец поиска.
        //     Если же диапазон углов недостаточно мал, то поиск продол-
        //     жается.
        if (diap_a < 1.0e-4) break;
//      qDebug () << "---------- 11 -------------";

        // 5 - Уменьшаем ширину текущего диапазона углов и выбираем его
        //     новые границы. Для этого берём найденный наилучший угол
        //     и откладываем от него в обе стороны по половине новой
        //     ширины диапазона. После чего повторяем все действия начиная
        //     с пункта 1.
        diap_a = diap_a / 1.5;
        a0 = a_best - diap_a / 2.0;
        ak = a_best + diap_a / 2.0;
        if (ak > a_max) {ak = a_max; a0 = ak - diap_a;}
        if (a0 < a_min) {a0 = a_min; ak = a0 + diap_a;}
        if (ak > a_max) {ak = a_max;}
        if (a0 < a_min) {a0 = a_min;}
//      qDebug () << "---------- 12 -------------";
    }

    // пересчёт коэффициентов A и B в значения Fi и C
//  NewCalcVal_mth = atan (NewCalcVal_ApproxA) * 57.29578;
    NewCalcVal_mth = NewCalcVal_ApproxA;
    NewCalcVal_Ath = NewCalcVal_ApproxB;

    return true;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
void DialogProcessFrozenCmprs::contextMenuRequest(QPoint pos)
{
  QMenu *menu = new QMenu(this);
  menu->setAttribute(Qt::WA_DeleteOnClose);

  if (ui->pltCalc_EpsylonMfP->legend->selectTest(pos, false) >= 0) // context menu on legend requested
  {
    menu->addAction("Move to top left", this, SLOT(moveLegend()))->setData((int)(Qt::AlignTop|Qt::AlignLeft));
    menu->addAction("Move to top center", this, SLOT(moveLegend()))->setData((int)(Qt::AlignTop|Qt::AlignHCenter));
    menu->addAction("Move to top right", this, SLOT(moveLegend()))->setData((int)(Qt::AlignTop|Qt::AlignRight));
    menu->addAction("Move to bottom right", this, SLOT(moveLegend()))->setData((int)(Qt::AlignBottom|Qt::AlignRight));
    menu->addAction("Move to bottom left", this, SLOT(moveLegend()))->setData((int)(Qt::AlignBottom|Qt::AlignLeft));
  }

  menu->popup(ui->pltCalc_EpsylonMfP->mapToGlobal(pos));
}
*/
void DialogProcessFrozenCmprs :: contextMenuRequest (QMouseEvent *ev)
{
    if (ev->button() != Qt::RightButton) return;

    QMenu *menu = new QMenu(this);
    menu->setAttribute (Qt::WA_DeleteOnClose);

    bool is_calc_frozen = (ui->stkDiagramms->currentIndex() == 2);
    bool is_calc_thawed = (ui->stkDiagramms->currentIndex() == 3);

    if (is_calc_frozen)
    {
        if (ui->pltCalc_EpsylonMfP->legend->visible()) menu->addAction("Скрыть легенду" , this, SLOT(hideLegend()));
        else                                           menu->addAction("Открыть легенду", this, SLOT(showLegend()));
        menu->popup(ui->pltCalc_EpsylonMfP->mapToGlobal(ev->pos()));
    }
    if (is_calc_thawed)
    {
        if (ui->pltCalc_EpsylonThP->legend->visible()) menu->addAction("Скрыть легенду" , this, SLOT(hideLegend()));
        else                                           menu->addAction("Открыть легенду", this, SLOT(showLegend()));
        menu->popup(ui->pltCalc_EpsylonThP->mapToGlobal(ev->pos()));
    }
}

void DialogProcessFrozenCmprs::hideLegend()
{
    ui->pltCalc_EpsylonMfP->legend->setVisible (false);
    ui->pltCalc_EpsylonThP->legend->setVisible (false);
    ui->pltCalc_EpsylonMfP->replot ();
    ui->pltCalc_EpsylonThP->replot ();
}
void DialogProcessFrozenCmprs::showLegend()
{
    ui->pltCalc_EpsylonMfP->legend->setVisible (true );
    ui->pltCalc_EpsylonThP->legend->setVisible (true );
    ui->pltCalc_EpsylonMfP->replot ();
    ui->pltCalc_EpsylonThP->replot ();
}
