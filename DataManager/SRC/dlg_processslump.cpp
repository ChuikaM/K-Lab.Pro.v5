/**
  ******************************************************************
  * @file    dlg_processslump.cpp
  * @author  ProgressGeo
  * @version 0.2
  * @date    first commit: 16.11.2021
  * @date    last update : 22.02.2022
  * @brief   LigaProc
  * @details source-file for dialog of slump experiment processing
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#include "dlg_processslump.h"
#include "ui_dlg_processslump.h"

#include "dlg_processslump_curvetypeselect.h"
#include "math_methods.h"
/*
#include "math_methods.h"
#include "reportparamsdialog_v3.h"
#include "experiment_type_names.h"
*/
#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL

#define ROUND_INTERVALS 100; // число отрезков, из которых строится круг на графике

/*==================================================================*/
/*             вспомогательные классы, данные и функции             */
/*==================================================================*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

using namespace spcExpType_SLUMP;

/*==================================================================*/
/*              методы класса DialogProcessSlump                    */
/*==================================================================*/


/*------------------------------------------------------------------*/
/*                           конструктор                            */
/*------------------------------------------------------------------*/
DialogProcessSlump :: DialogProcessSlump (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogProcessSlump)
{
    ui->setupUi(this);


    setWindowTitle ("Обработка данных эксперимента11");

    pMonolithData = 0;

//  SetResultScheme (scheme_UNKNOWN);
//  MainMode = mainmodeView;
    SetModeView ();

#ifndef IT_IS_UI_PROTOTYPE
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

    ui->lblE50_2->setVisible (false);

    PolynomCoef.clear ();

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);

#endif /*IT_IS_UI_PROTOTYPE*/

    // Разрешаем выделение строк
//  ui->tblObrazcy->setSelectionBehavior (QAbstractItemView::SelectRows);
    // Устанавливаем режим выделения нескольких строк в таблице
//  ui->tblObrazcy->setSelectionMode (QAbstractItemView::MultiSelection);
    // Изначально устанавливаем запрет на выделение ячеек таблицы
    ui->tblObrazcy->setSelectionMode (QAbstractItemView::NoSelection);
    // Устанавливаем размер колонок по содержимому
    ui->tblObrazcy->resizeColumnsToContents ();
    ui->tblObrazcy->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tblObrazcy->horizontalHeader()->setStretchLastSection (true);

    QObject :: connect (ui->tblObrazcy->selectionModel(), SIGNAL(selectionChanged(const QItemSelection, const QItemSelection)), this, SLOT(SlotSelectionChanged()));
    QObject :: connect (ui->tblObrazcy, SIGNAL(cellClicked(int,int)), this, SLOT(SlotOnTableClicked(int,int)));

    ColorSelectCounter = -1;

    ui->stkDiagramms->setCurrentIndex (1);    // pageCommonView

    // текст "Доп. сведения" временно не используется
    ui->lblTitleDescription->hide ();
    ui->lblDescription->hide ();

    ui->splitLeftVertical->setStretchFactor (0, 1);
    ui->splitLeftVertical->setStretchFactor (1, 8);

    SetSubMode_ShowResult ();

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);

    // отдельное задание высоты некоторым кнопкам, чтобы они перерисовались и
    // стали нормального размера
    ui->btnMakeProc_OneCurve->setMinimumHeight (45);

    ui->btnTest1->hide ();

    // настройка вывода графиков для отчёта
    Report_Plot_Format.Pressure_Unit_MPa     = false;
    Report_Plot_Format.Pressure_Precision    = 0;
    Report_Plot_Format.EpsylonDirection_Down = false;
    Report_Plot_Format.Legend                = false;
    Report_Plot_Format.LegendPos             = reppltlegendposUpLeft;

    // !!!ATT!!! Временно недоступны расчёты по методам "комбинированный"
    //           и "по четырём-пяти кривым"
    ui->btnMakeProc_Combined     ->hide ();
    ui->btnMakeProc_FourFiveCurve->hide ();
}

/*------------------------------------------------------------------*/
/*                            деструктор                            */
/*------------------------------------------------------------------*/
DialogProcessSlump::~DialogProcessSlump()
{
    delete ui;
}
/*------------------------------------------------------------------*/
#ifndef IT_IS_UI_PROTOTYPE
void DialogProcessSlump :: SetMainObject (TDataManager *argpMainObject)
{
    // инициализируется ссылка на DataManager (она пригодится много раз)
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    // инициализируется элемент, предназначенный для считывания данных экспериментов из хранилища
    pExperimentData = new TExperimentData_Universal (0);

//  pExperimentData->SetDBDirName (pMainObject->GetDBDirPath());
    pExperimentData->SetFileArchieveDirName (pMainObject->GetFileArchieveDirPath());
}
#endif /*IT_IS_UI_PROTOTYPE*/
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetMonolithData (TDBTableRecordProba * in_pMonolithData)
{
    pMonolithData = in_pMonolithData;
    ShowMonolithData ();
}
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetObrazcyList  (const QList <spcExpType_SLUMP::TObrazecAndExperimentData> * in_Obrazcy)
{
    pObrazcy = in_Obrazcy;
    FillTableObrazcy ();
}
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetProcessData  (spcExpType_SLUMP::TProcessData_Slump inProcessData)
{
    ProcessData_Result = inProcessData;
    ui->lblID->setText (QString::number(ProcessData_Result.ID));
    SetSubMode_ShowResult ();

    // Структура данных обработки содержит отдельные значения и
    // массивы данных (точки данных эксперимента, точки стабилизации и др.).
    // Хранение обработки в базе данных может быть организовано так,
    // что отдельные значения будут храниться, а массивы - нет. Вместо
    // массивов будет только ссылки на образцы (ID образцов), а уже из
    // данных этих образцов можно получить необходимые значения для
    // массивов. Соответственно, сюда может быть передана такая структура
    // обработки с незаполненными массивами.
    // Поэтому, если в переданной структуре данных обработки отсутствует детальная
    // информация по образцам (в первую очередь, данные эксперимента),
    // то эти данные считываются из списка образцов (если он уже был передан
    // ранее).
    for (int i=0; i<ProcessData_Result.UsedExperiments.count(); i++)
    {
        // если по i-му используемому образцу не переданы данные эксперимента
        if (ProcessData_Result.UsedExperiments.at(i).Obrazec.ExperimentData.count() <= 0)
        {
            // то находим соответствующий образец в списке экспериментов
            for (int j=0; j<pObrazcy->count(); j++)
            {
                if (ProcessData_Result.UsedExperiments.at(i).Obrazec.ID == pObrazcy->at(j).ID)
                {
                    TObrazecAndExperimentData obrazec = pObrazcy->at(j);

                    // дополнительные расчёты для исходных точек - проход по всем точкам
                    // исходных данных чтобы заполнить возможно недостающие поля (может
                    // потребоваться потом для отчётов)
                    PreProcess_CalcMissingValuesInSrcData (obrazec);

                    // и копируем данные из него
                    ProcessData_Result.UsedExperiments[i].Obrazec = obrazec;

                    // также делаем предварительную обработку этих данных

                    // выборка точек условной стабилизации (точек границ ступеней
                    // нагружения). именно они, в основном, участвуют в дальнейших расчётах
                    SelectStabilizationPoints_ForUsedExperiment (ProcessData_Result.UsedExperiments[i]);

                    // расчёт значений параметров на ступенях нагружения
                    // - проход по всем точкам стабилизации и расчёт всех необходимых
                    //   значений на этих точках и интервалах между ними
                    CalcValuesInStabilizationPoints_ForUsedExperiment (ProcessData_Result.UsedExperiments[i]);
                }
            }
        }
    }

    // Аналогичная ситуация с рассчитываемыми табличными значениями -
    // они могут не сохраняться в базе и их нужно перерассчитать.
    // Здесь производится пересчёт для таких данных (если они
    // предусмотрены для текущего метода расчёта)
    if (ProcessData_Result.Scheme == scheme_TWO_CURVE)
    {
        // для расчёта по схеме двух кривых есть табличные расчётные
        // данные - это зависимость относительной просадочности (epsylon_sl)
        // от давления (p)
        TwoCurve_CalcEpsylonSl_ForProcess (ProcessData_Result);

    }


    // данные обработки копируются во временный объект
    // (который используется при правке/просмотре подробностей расчёта)
    ProcessData_Temp = ProcessData_Result;

    // запоминаем заданную обработку, чтобы потом сравнивать и
    // узнавать, появились ли изменения
    ProcessData_AtStart = inProcessData;

    // Отобразить сохранённые цвета графиков в списке образцов для
    // тех из них, которые используются в эксперименте
    ShowSavedColorsForUsedObrazcy ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetModeNew ()
{
    MainMode = mainmodeNew ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetModeEdit ()
{
    MainMode = mainmodeEdit;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetModeView ()
{
    MainMode = mainmodeView;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
#ifndef IT_IS_UI_PROTOTYPE
void DialogProcessSlump :: SetProbaDataModel (QAbstractItemModel *pModel)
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
//              bool is_experiment_data = obr.SLUMP_IS_EXPERIMENT_DATA ();
                bool is_experiment_data = obr.IS_EXPERIMENT_DATA_ByType (EXPERIMENT_TYPE_SHORTNAME_SLUMP);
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
#endif /*IT_IS_UI_PROTOTYPE*/
#ifndef IT_IS_UI_PROTOTYPE
/*------------------------------------------------------------------*/
//void DialogProcessPrs3FCE :: GetProbaDataModel (QAbstractItemModel *pModel)
QAbstractItemModel * DialogProcessSlump :: GetProbaDataModel ()
{
    return pProbaDataModel;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
//void DialogProcessSlump :: SetData (TDBTableProcess_Slump &argProcessData)
void DialogProcessSlump :: SetData (TDBTableProcess_Universal &argProcessData)
{
    ProcessData = argProcessData;
//  if (ProcessData == 0) return;

    SlotShowProcessedData ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
//void DialogProcessSlump :: GetData (TDBTableProcess_Slump &argProcessData)
void DialogProcessSlump :: GetData (TDBTableProcess_Universal &argProcessData)
{
    argProcessData = ProcessData;
}

/*------------------------------------------------------------------*/
/*           метод для показа текущего состояния расчёта.           */
/* Это включает:                                                    */
/* - текущие значения параметров, если они рассчитаны               */
/* - галочки в столбце 1 таблицы напротив образцов, использу-  */
/*   емых в расчётах                                                */
/* - линии на странице показа графиков и построений, текущих рас-   */
/*   чётов                                                          */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SlotShowProcessedData ()
{   /*
VAR: */
    // данные для заполнения графиков диаграмм Кулона-Мора
//  QVector <double> sigma;
//  QVector <double> tau  ;

    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;

    bool used_flag_all;

    double pressure_0 = 0.0, pressure_k = 0.0;
    double epsylon_0  = 0.0, epsylon_k  = 0.0;
    double e_oed_0    = 0.0, e_oed_k    = 0.0;
    double k_porist_0 = 0.0, k_porist_k = 0.0;
    double e_f_0      = 0.0, e_f_k      = 0.0;
    double m_f_0      = 0.0, m_f_k      = 0.0;

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

    QCPGraph *gr_p_epsylon = 0;

    QCPCurve *p_curve_p_epsylon = 0;
    QCPCurve *p_curve_rep_p_epsylon = 0;
    QCPCurve *p_curve_rep_kporist_sigma = 0;

    QCPCurve *p_curve_p_epsylon_two = 0;
    QCPCurve *p_curve_rep_p_epsylon_two = 0;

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
/*
//  ShowValOnLabel (ui->lblValPi_1    , ProcessData.Pi_1     ); // ui->spnPi_1    ->setValue (ProcessData.Pi_1     );
//  ShowValOnLabel (ui->lblValPi      , ProcessData.Pi       ); // ui->spnPi      ->setValue (ProcessData.Pi       );
    ShowValOnLabel (ui->lblValEf      , ProcessData.Ef       ); // ui->spnEoed    ->setValue (ProcessData.Eoed     );
//  ShowValOnLabel (ui->lblValMf      , ProcessData.mf       ); // ui->spnM0      ->setValue (ProcessData.m0       );
//  ShowValOnLabel (ui->lblValPoristE0, ProcessData.Porist_e0); // ui->spnPoristE0->setValue (ProcessData.Porist_e0);
//  ShowValOnLabel (ui->lblValKporist , ProcessData.Kporist  ); // ui->spnEk      ->setValue (ProcessData.Ek       );
//  ShowValOnLabel (ui->lblValBeta    , ProcessData.beta     ); // ui->spnBeta    ->setValue (ProcessData.beta     );
    ShowValOnLabel (ui->lblValAth     , ProcessData.Ath      ); //
    ShowValOnLabel (ui->lblValMth     , ProcessData.mth      ); //
*/
    ShowValOnLabel (ui->lblValEf      , ProcessData.PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_EF ));
    ShowValOnLabel (ui->lblValAth     , ProcessData.PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_ATH));
    ShowValOnLabel (ui->lblValMth     , ProcessData.PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_MTH));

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

//      for (int j=0; j<ProcessData.USED_EXP.Count(); j++)
        for (int j=0; j<ProcessData.USED_EXP.count(); j++)
        {
            // проверка, используется ли данный образец при расчёте параметров
/*
            TExperimentInProcessUsingDescription exp_using;
            QString name, description, unit;
            bool get_res;
            get_res = ProcessData.USED_EXP.Get (j, name, exp_using, description, unit);

            if (!get_res) continue;
*/
            TExperimentInProcessUsingDescription exp_using;
            exp_using = ProcessData.USED_EXP.at (j);

            if (obrazec_idx == exp_using.ExpID)    // собственно проверка
            {
                used_flag_all = true;
                trend_color   = exp_using.TrendColor;
            }
        }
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

        // Определение типа (варианта) эксперимента - с оттаиванием или без оттаивания
//      bool is_thawing = ProcessDataForObrazcy.at(i).IsThawing;

        // масштабирование данных графиков, попадающих в отчёт в соответствии c имеющимися настройками
        gr_scaled_data_sigma1.clear ();
        for (int j=0; j<ProcessDataForObrazcy.at(i).Pressure.count(); j++) gr_scaled_data_sigma1.append (ProcessDataForObrazcy.at(i).Pressure [j] * report_pressure_unit_coef);

        // создание графиков диаграмм
        if (used_flag_all)
        {
            // отображение кривой epsylon (p) для варианта обработки "по методу одной кривой"
            p_curve_p_epsylon = new QCPCurve (ui->pltEpsylonMfP->xAxis, ui->pltEpsylonMfP->yAxis);
            ui->pltEpsylonMfP->addPlottable (p_curve_p_epsylon);
            p_curve_p_epsylon->clearData ();
            p_curve_p_epsylon->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).Epsylon);

            // отображение кривой epsylon_two (p) для варианта обработки "по методу двух кривых"
            p_curve_p_epsylon_two = new QCPCurve (ui->pltEpsylonThP->xAxis, ui->pltEpsylonThP->yAxis);
            ui->pltEpsylonThP->addPlottable (p_curve_p_epsylon_two);
            p_curve_p_epsylon_two->clearData ();
            p_curve_p_epsylon_two->setData (ProcessDataForObrazcy.at(i).Pressure, ProcessDataForObrazcy.at(i).EpsylonTh);

#ifdef __DELETED_FRAGMENT__
            // отображение прямой линии аппроксимации к epsylon_th (p) для варианта с оттаиванием
//          if ((TVoidValueWork::HasValue(ProcessData.Ath)) && (TVoidValueWork::HasValue(ProcessData.mth)))
            if ((ProcessData.IsProcessedParam_Double(PROCESS_VALUES_SLUMP_ATH)) && (ProcessData.IsProcessedParam_Double(PROCESS_VALUES_SLUMP_MTH)))
            {
                double p_min = 0.0;                                     // ui->pltEpsylonThP->xAxis->range ().lower;
                double p_max = ProcessDataForObrazcy.at(i).PressureMax; // ui->pltEpsylonThP->xAxis->range ().upper; //    / 1.5;
                QVector <double> eps_tangent_x;
                QVector <double> eps_tangent_y;
                int j_max = 20; // рисуем линию по 20 точкам. Хотя, в общем-то, достаточно всего двух
                double d_p = (p_max - p_min) / j_max;
//              double k_a = ProcessData.mth;
//              double k_b = ProcessData.Ath;
                double k_a = ProcessData.PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_MTH);
                double k_b = ProcessData.PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_ATH);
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
#endif /*__DELETED_FRAGMENT__*/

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


                p_curve_rep_p_epsylon_two = new QCPCurve (ui->pltReport_EpsylonThP->xAxis, ui->pltReport_EpsylonThP->yAxis);
                ui->pltReport_EpsylonThP->addPlottable (p_curve_rep_p_epsylon_two);
                p_curve_rep_p_epsylon_two->clearData ();
                p_curve_rep_p_epsylon_two->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).EpsylonTh);
                p_curve_rep_p_epsylon_two->setName ("ε th - отн. деформ.");

                ui->pltReport_EpsylonThP->yAxis ->setRangeReversed (false);
                ui->pltReport_EpsylonThP->xAxis ->setVisible (true );
                ui->pltReport_EpsylonThP->xAxis2->setVisible (false);

                // отображение прямой линии аппроксимации к epsylon_th (p) для варианта с оттаиванием
//              if ((TVoidValueWork::HasValue(ProcessData.Ath)) && (TVoidValueWork::HasValue(ProcessData.mth)))
                if ((ProcessData.IsProcessedParam_Double(PROCESS_VALUES_SLUMP_ATH)) && (ProcessData.IsProcessedParam_Double(PROCESS_VALUES_SLUMP_MTH)))
                {
                    double p_min = 0.0;                                     // ui->pltEpsylonThP->xAxis->range ().lower;
                    double p_max = ProcessDataForObrazcy.at(i).PressureMax; // ui->pltEpsylonThP->xAxis->range ().upper; //    / 1.5;
                    QVector <double> eps_tangent_x;
                    QVector <double> eps_tangent_y;
/*
                    int j_max = 20; // рисуем линию по 20 точкам. Хотя, в общем-то, достаточно всего двух
                    double d_p = (p_max - p_min) / j_max;
                    double k_a = ProcessData.mth;
                    double k_b = ProcessData.Ath;
*/
                    int j_max = 20;
                    double d_p = (p_max - p_min) / j_max;
                    double k_a = ProcessData.PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_MTH);
                    double k_b = ProcessData.PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_ATH);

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


                p_curve_rep_p_epsylon_two = new QCPCurve (ui->pltReport_EpsylonThP->xAxis2, ui->pltReport_EpsylonThP->yAxis);
                ui->pltReport_EpsylonThP->addPlottable (p_curve_rep_p_epsylon_two);
                p_curve_rep_p_epsylon_two->clearData ();
                p_curve_rep_p_epsylon_two->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).EpsylonTh);
                p_curve_rep_p_epsylon_two->setName ("ε th - отн. деформ.");

                ui->pltReport_EpsylonThP->yAxis ->setRangeReversed (true);
                ui->pltReport_EpsylonThP->xAxis ->setVisible (false);
                ui->pltReport_EpsylonThP->xAxis2->setVisible (true );

                // отображение прямой линии аппроксимации к epsylon_th (p) для варианта с оттаиванием
//              if ((TVoidValueWork::HasValue(ProcessData.Ath)) && (TVoidValueWork::HasValue(ProcessData.mth)))
                if ((ProcessData.IsProcessedParam_Double(PROCESS_VALUES_SLUMP_ATH)) && (ProcessData.IsProcessedParam_Double(PROCESS_VALUES_SLUMP_MTH)))
                {
                    double p_min = 0.0;                                      // ui->pltEpsylonThP->xAxis->range ().lower;
                    double p_max = ProcessDataForObrazcy.at(i).PressureMax; // ui->pltEpsylonThP->xAxis->range ().upper; //    / 1.5
                    QVector <double> eps_tangent_x;
                    QVector <double> eps_tangent_y;
                    int j_max = 20; // рисуем линию по 20 точкам. Хотя, в общем-то, достаточно всего двух
                    double d_p = (p_max - p_min) / j_max;
//                  double k_a = ProcessData.mth;
//                  double k_b = ProcessData.Ath;
                    double k_a = ProcessData.PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_MTH);
                    double k_b = ProcessData.PropertiesDouble.GetVal (PROCESS_VALUES_SLUMP_ATH);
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
        if (used_flag_all && (p_curve_p_epsylon_two    != 0)) p_curve_p_epsylon_two    ->setPen (pen);
        if (used_flag_all && (p_curve_rep_p_epsylon    != 0)) p_curve_rep_p_epsylon    ->setPen (pen);
        if (used_flag_all && (p_curve_rep_p_epsylon_two!= 0)) p_curve_rep_p_epsylon_two->setPen (pen);
        if (used_flag_all && (p_curve_rep_kporist_sigma!= 0)) p_curve_rep_kporist_sigma->setPen (pen);

        if (UsingForCalc.count() < (i-1)) UsingForCalc.append (used_flag_all);
        else                              UsingForCalc[i] = used_flag_all;
/*
        // скрытие элементов отображения, несоответствующих типу (варианту) эксперимента
        if (is_thawing)
        {
            ui->grpResultOneCurve->setVisible (false);
            ui->grpResultTwoCurve->setVisible (true );

            ui->stkDiagramms->setCurrentIndex (1);    // pageCommonView
        }
        else
        {
            ui->grpResultOneCurve->setVisible (true );
            ui->grpResultTwoCurve->setVisible (false);

            ui->stkDiagramms->setCurrentIndex (4);    // pageCommonViewThawing
        }
*/
    } // конец цикла по всем выбранным экспериментам

    // скрытие элементов отображения, несоответствующих типу (варианту) эксперимента
    if (ProcessData.USED_EXP.count() > 1)
    {
        ui->grpResultOneCurve->setVisible (false);
        ui->grpResultTwoCurve->setVisible (true );

        ui->stkDiagramms->setCurrentIndex (1);    // pageCommonView
    }
    else
    {
        ui->grpResultOneCurve->setVisible (true );
        ui->grpResultTwoCurve->setVisible (false);

        ui->stkDiagramms->setCurrentIndex (4);    // pageCommonViewThawing
    }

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
void DialogProcessSlump :: SlotSelectionChanged ()
{
    SlotRepaintAndRecalc ();
}
/*------------------------------------------------------------------*/
/*    метод для перерасчёта значений и отображения построений на    */
/*    графиках расчётов                                             */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SlotRepaintAndRecalc ()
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
/*
        // Определение типа (варианта) эксперимента - с оттаиванием или без оттаивания
        bool is_thawing = ProcessDataForObrazcy.at(i).IsThawing;

        // открытие нужной вкладки в зависимости от типа "с оттаиванием или без оттаивания"
        if (is_thawing) ui->stkDiagramms->setCurrentIndex (3);
        else            ui->stkDiagramms->setCurrentIndex (2);
*/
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

    // Определение типа (варианта) эксперимента - "по одной кривой" или "по двум кривым"
    int used_count = 0;
    for (int j=0; j<ProcessDataForObrazcy.count(); j++) {if (ProcessDataForObrazcy.at(j).UsedFlagAll) used_count++;}
    bool is_two = (used_count > 0);

    // открытие нужной вкладки в зависимости от типа "по одной кривой" или "по двум кривым"
    if (is_two) ui->stkDiagramms->setCurrentIndex (3);
    else            ui->stkDiagramms->setCurrentIndex (2);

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

void DialogProcessSlump :: ShowCurrentCalcVals ()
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
void DialogProcessSlump :: SlotIntervalSelected ()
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
#endif /*IT_IS_UI_PROTOTYPE*/
/*------------------------------------------------------------------*/
void DialogProcessSlump :: on_spnCalcIntervalFrom_editingFinished ()
{
#ifndef IT_IS_UI_PROTOTYPE
    NewCalcVal_Pi_1 = ui->spnCalcIntervalFrom->value ();

    AfterManualChangePInterval ();
    RedrawAfterChangeInterval ();
#endif /*IT_IS_UI_PROTOTYPE*/
}
/*------------------------------------------------------------------*/
void DialogProcessSlump::on_spnCalcIntervalTo_editingFinished()
{
#ifndef IT_IS_UI_PROTOTYPE
    NewCalcVal_Pi = ui->spnCalcIntervalTo->value ();

    AfterManualChangePInterval ();
    RedrawAfterChangeInterval ();
#endif /*IT_IS_UI_PROTOTYPE*/
}
/*------------------------------------------------------------------*/
#ifndef IT_IS_UI_PROTOTYPE
void DialogProcessSlump :: AfterManualChangePInterval ()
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
void DialogProcessSlump :: RedrawAfterChangeInterval ()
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
void DialogProcessSlump :: SlotSetRangeCoulombMohr_2 ()
{
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SlotSetRangeCoulombMohr_0 ()
{
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
#endif /*IT_IS_UI_PROTOTYPE*/
/**/
#ifndef IT_IS_UI_PROTOTYPE
void DialogProcessSlump :: MainButtonsShow ()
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
void DialogProcessSlump :: MainButtonsHide ()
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
void DialogProcessSlump :: SlotApply ()
{
}
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetCalcModeNone ()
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
void DialogProcessSlump :: SetCalcModeE ()
{
    SetCalcModeALL ();
}
void DialogProcessSlump :: SetCalcModeFIC ()
{
}
void DialogProcessSlump :: SetCalcModeALL ()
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

void DialogProcessSlump :: CalcButtonsSetVisible ()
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
#endif /*IT_IS_UI_PROTOTYPE*/
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* http://www.cyberforum.ru/cpp-builder/thread1379987.html          */
/*------------------------------------------------------------------*/
QColor DialogProcessSlump :: ContrastTextColor (const QColor &BackgroundColor)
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
QColor DialogProcessSlump :: AutoColorForTrend ()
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

#ifndef IT_IS_UI_PROTOTYPE
/*------------------------------------------------------------------*/
/*    считывание из БД данных эксперимента, относящихся к образцу   */
/*------------------------------------------------------------------*/
bool DialogProcessSlump :: GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec)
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
    TDBTableExperimentMetaData_Universal metadata;
    metadata.CDATA.OBRAZEC_DATA = Obrazcy[obrazcy_list_idx];
    bool db_result = false;
    db_result = pMainObject->DBGetRecExperimentMetaDataByObrazec_Slump (&metadata);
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
    pObrazec->ExperimentMode   = metadata.CDATA.DESCRIPTION;
    pObrazec->ObrazecDiameter  = metadata.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;
    pObrazec->ObrazecHeight    = metadata.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
//  pObrazec->Beta             = metadata.BETA      ;
//  pObrazec->IsThawing        = metadata.IS_THAWING;
//  pObrazec->Temperature      = metadata.Temperature;
    pObrazec->Beta             = metadata.PropertiesDouble.GetVal ("BETA");
//  pObrazec->IsThawing        = metadata.PropertiesBool  .GetVal ("IS_THAWING");
    pObrazec->Temperature      = metadata.PropertiesString.GetVal ("TEMPERATURE");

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
    pObrazec->SoakedStateCode  .append (soil_st_dry);
    pObrazec->SoakedStateString.append ("не увлажн.");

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

/* !!!ATT!!! потом использовать этот код как аналог для заполнения текстового поля "сухой/частично увлажнённый/увлажнённый"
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
*/
    }

    pObrazec->PressureMax = max_pressure;
    pObrazec->EpsylonMax  = max_epsylon ;
    pObrazec->KPoristMax  = max_k_porist;
    pObrazec->EfMax       = max_e_f     ;
    pObrazec->mfMax       = max_m_f     ;

    return true ;
}
#endif /*IT_IS_UI_PROTOTYPE*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
bool DialogProcessSlump :: GetPointsForExperiment (int obrazcy_list_idx, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1,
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
#ifndef IT_IS_UI_PROTOTYPE
void DialogProcessSlump :: SlotOnTableClicked (int Row, int Column)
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
/*
            if (obrazec_idx == ProcessData.USED_EXP_ONE.ID) ProcessData.USED_EXP_ONE.TrendColor = new_color;
*/
//          for (int j=0; ProcessData.USED_EXP.Count(); j++)
            for (int j=0; ProcessData.USED_EXP.count(); j++)
            {
                if (ProcessData.USED_EXP.at(j).ExpID == obrazec_idx) ProcessData.USED_EXP[j].TrendColor = new_color;
            }

        }

        SlotShowProcessedData ();
        SlotSelectionChanged ();
    }
}
#endif /*IT_IS_UI_PROTOTYPE*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
void DialogProcessSlump :: SaveGraphForCalcE (TGraphForCalcE &Graph, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1)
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
#ifndef IT_IS_UI_PROTOTYPE
void DialogProcessSlump :: SlotPlotCalcEMouseClick (QMouseEvent *Event)
{
    // Event
    QList <QCPGraph *> sel_graphs = ui->pltCalc_EpsylonMfP->selectedGraphs ();
//  qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_graphs.count ();

    Q_UNUSED (Event)
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SlotPlotCalcSelectChanged ()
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
#endif /*IT_IS_UI_PROTOTYPE*/

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* Вызов ф-ции пересчёта Eoed ref при изменении Pref                */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SlotPrefChanged ()
{
    CalcParamsRef ();
    ShowCurrentCalcVals ();
}
#endif /*__DELETED_FRAGMENT__*/

#ifndef IT_IS_UI_PROTOTYPE
/*------------------------------------------------------------------*/
/*   нахождение значений расчётных параметров, то есть, собственно  */
/*  обработка, а также подсчёт различных координат для отображения  */
/*  результатов на графиках                                         */
/*------------------------------------------------------------------*/
bool DialogProcessSlump :: CalcParams ()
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

//    bool is_thawed = ProcessDataForObrazcy.at(sel_idx).IsThawing;


    /// <!-- --------------------------------------------- -->
    /// # Расчёт для варианта без оттаивания
    /// <!-- --------------------------------------------- -->

//    if (!is_thawed)
    if (true )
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
        TSoilSt soil_state  = ProcessDataForObrazcy [sel_idx].SoakedStateCode   [i];
        QString soil_st_str = ProcessDataForObrazcy [sel_idx].SoakedStateString [i];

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
                if (soil_state == soil_st_soaked)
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


        if (soil_state == soil_st_soaked)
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
#endif /*IT_IS_UI_PROTOTYPE*/

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* Обсчёт параметров, зависящих от Pref при изменении его значения  */
/*------------------------------------------------------------------*/
bool DialogProcessSlump :: CalcParamsRef ()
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
#ifndef IT_IS_UI_PROTOTYPE
bool DialogProcessSlump :: ApproximateEpsylonByPoynomNearPointP (double PVal)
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

//      qDebug () << "---- 5+" << i << " ----" << "ApproximateEpsylonByPoynomNearPointP" << "PVal=" << PVal << ", p=" << p << ", p_1=" << p_1;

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

        qDebug () << "---- 13 ----" << "ApproximateEpsylonByPoynomNearPointP";
*/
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


//   qDebug () << "---- 15 ----" << "ApproximateEpsylonByPoynomNearPointP";

    // построение полинома заданной степени
    TMathMethods MathMethods;
    double coef   [PolynomPower+1];

//  qDebug () << "---- 16 ----" << "ApproximateEpsylonByPoynomNearPointP";

    MathMethods.PolynomApproximation (polynom_cnt, (double *)x_used, (double *)y_used, PolynomPower, (double *)coef);
/*
    qDebug () << "---- 17 ----" << "ApproximateEpsylonByPoynomNearPointP";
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
#endif /*IT_IS_UI_PROTOTYPE*/

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SlotShowEpsylonApproxPref ()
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
#ifndef IT_IS_UI_PROTOTYPE
void DialogProcessSlump :: SlotShowEoedApproxPowerFun ()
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
#endif /*IT_IS_UI_PROTOTYPE*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessSlump :: MakeDataForReport (TReportParamsSlump &argReportSlump)
{
//  argReportCmprs.ClearData ();

/*    !!!ATT!!! прежний вариант, если новый вариант будет работать правильно, то
                эти строки можно будет убрать. 17.01.2022 г.
    if (ProcessDataForObrazcy.count() < 1) return;
//  if (!ProcessData.IsProcessed_Eoed () ) return;    // если ещё не рассчитаны параметры, то возврат
*/
    if (!ProcessData_Result.IsProcessed ()) return;   // если ещё не рассчитаны параметры, то возврат

#ifdef __DELETED_FRAGMENT__
    int obrazec_idx_for_common_data = -1; // образец, из данных которого будут взяты некоторые общие данные для отчёта

    // Заполнение общих данных
/*
    // выбираем образец, из данных которого будут взяты некоторые общие данные для отчёта
    // находим первый образец, используемый в вычислениях
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagAll) {obrazec_idx_for_common_data = i; break;}
    }
*/
    obrazec_idx_for_common_data = 0;

/*
    if (obrazec_idx_for_common_data < 0                              ) return;
    if (obrazec_idx_for_common_data >= ProcessDataForObrazcy.count ()) return;
*/
    if (obrazec_idx_for_common_data < 0                                           ) return;
    if (obrazec_idx_for_common_data >= ProcessData_Result.UsedExperiments.count ()) return;
/*
    argReportSlump.ExperimentCommonParams.Mode             = ProcessData_Result.UsedExperiments[obrazec_idx_for_common_data].Obrazec.ExperimentModeOrDescription;
    argReportSlump.ExperimentCommonParams.ObrazecDiameter  = ProcessData_Result.UsedExperiments[obrazec_idx_for_common_data].Obrazec.BEGIN_SIZE_DIAM * 1000.0; // перевод из м в мм
    argReportSlump.ExperimentCommonParams.ObrazecHeight    = ProcessData_Result.UsedExperiments[obrazec_idx_for_common_data].Obrazec.BEGIN_SIZE_H    * 1000.0; // перевод из м в мм
    argReportSlump.ExperimentCommonParams.EquipmentName    = ProcessData_Result.UsedExperiments[obrazec_idx_for_common_data].Obrazec.Equipment;
    argReportSlump.ExperimentCommonParams.SoilState        = ProcessData_Result.UsedExperiments[obrazec_idx_for_common_data].Obrazec.SoilState;
*/
#endif /*__DELETED_FRAGMENT__*/

    switch (ProcessData_Result.Scheme)
    {
        case scheme_ONE_CURVE      :    argReportSlump.ExperimentCommonParams.Schema = "метод \"одной кривой\"";    break; ///< по методу "одной кривой" (см. ГОСТ 23161-2012)
        case scheme_TWO_CURVE      :    argReportSlump.ExperimentCommonParams.Schema = "метод \"двух кривых\"" ;    break; ///< по методу "двух кривых"  (см. ГОСТ 23161-2012)
        case scheme_COMBINED       :    argReportSlump.ExperimentCommonParams.Schema = "комбинированный метод" ;    break; ///< "комбинированным" или "ускоренным" методом (см. ГОСТ 23161-2012, приложение В)
        case scheme_FOUR_FIVE_CURVE:    argReportSlump.ExperimentCommonParams.Schema = "метод \"4-5 кривыx\""  ;    break; ///< по методу "четырёх-пяти кривых"" (см. ГОСТ 23161-2012, приложение Г)
        default                    :    argReportSlump.ExperimentCommonParams.Schema = "";
    }

    for (int i=0; i<ProcessData_Result.UsedExperiments.count(); i++)
    {
        if (ProcessData_Result.UsedExperiments.at(i).RoleApplied == spcExpType_SLUMP::TExperimentDataUsedInProcess::roleSoakAtBegin)
        {
            argReportSlump.ObrazecID_SoakAtBegin = ProcessData_Result.UsedExperiments.at(i).Obrazec.ID;
        }
        if (ProcessData_Result.UsedExperiments.at(i).RoleApplied == spcExpType_SLUMP::TExperimentDataUsedInProcess::roleSoakAtEnd  )
        {
            argReportSlump.ObrazecID_SoakAtEnd   = ProcessData_Result.UsedExperiments.at(i).Obrazec.ID;
        }
    }

    // Заполнение данных текущей обработки

    // чтобы в отчёт передать изображение графика для отчёта (который в окне расчётов обычно не виден)
    // сначала делаем его видимым, потом копируем, потом снова скрываем
    {
        // чтобы учесть настройкм вывода графиков в отчётах, устанавливаем настройки и вывзываем перерисовку всего
        Report_Plot_Format.EpsylonDirection_Down = (argReportSlump.AxisDir_Plot_Epsylon == reppltaxisdirDown);
        Report_Plot_Format.Pressure_Unit_MPa     = ((argReportSlump.Format_Plot_Pressure.UnitName.toUpper() == "MPA") ||
                                                    (argReportSlump.Format_Plot_Pressure.UnitName.toUpper() == "МПА")  );
        Report_Plot_Format.Legend                = argReportSlump.Legend_Plot;
        Report_Plot_Format.LegendPos             = argReportSlump.LegendPos_Plot;
/*
        SlotShowProcessedData ();

        int cur_opened_page_index = ui->stkDiagramms->currentIndex();

        ui->stkDiagramms->setCurrentIndex (5);    // на вкладке с индексом 5 находятся графики epsylon(P) и epsylon_th(P) для отчёта
        argReportSlump.PlotEpsylonMfP = ui->pltReport_EpsylonMfP->toPixmap (ui->pltReport_EpsylonMfP->viewport().width(), ui->pltReport_EpsylonMfP->viewport().height(), 2.0);
        argReportSlump.PlotEpsylonThP = ui->pltReport_EpsylonThP->toPixmap (ui->pltReport_EpsylonThP->viewport().width(), ui->pltReport_EpsylonThP->viewport().height(), 2.0);
        ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);

        ui->stkDiagramms->setCurrentIndex (0);    // на вкладкe 0 предполагалось наличие графика K порист. для отчёта
        argReportSlump.PlotKPoristSigma = ui->pltReport_KPoristSigma->toPixmap (ui->pltReport_KPoristSigma->viewport().width(), ui->pltReport_KPoristSigma->viewport().height(), 2.0);

        ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);
*/
    }
    ShowResultProcessData_InDiagramm_ForReport ();

    int cur_opened_page_index = ui->stkDiagramms->currentIndex();

    ui->stkDiagramms->setCurrentIndex ( 9);    // на вкладке с индексом  9 находятся графики для отчёта по обработке методом "одной кривой"
    argReportSlump.PlotEpsylonSigma_OneCurve = ui->pltReport_OneCurve->toPixmap (ui->pltReport_OneCurve->viewport().width(), ui->pltReport_OneCurve->viewport().height(), 2.0);
    ui->stkDiagramms->setCurrentIndex (10);    // на вкладке с индексом 10 находятся графики для отчёта по обработке методом "двух кривых"
    argReportSlump.PlotEpsylonSigma_TwoCurve = ui->pltReport_TwoCurve->toPixmap (ui->pltReport_TwoCurve->viewport().width(), ui->pltReport_TwoCurve->viewport().height(), 2.0);
    ui->stkDiagramms->setCurrentIndex (11);    // на вкладке с индексом 11 находятся графики для отчёта по обработке комбинированным методом
    argReportSlump.PlotEpsylonSigma_Combined = ui->pltReport_Combined->toPixmap (ui->pltReport_Combined->viewport().width(), ui->pltReport_Combined->viewport().height(), 2.0);
    ui->stkDiagramms->setCurrentIndex (12);    // на вкладке с индексом 12 находятся графики для отчёта по обработке методом "четырёх-пяти кривых"
    argReportSlump.PlotEpsylonSigma_FourFiveCurve = ui->pltReport_FourFiveCurve->toPixmap (ui->pltReport_FourFiveCurve->viewport().width(), ui->pltReport_FourFiveCurve->viewport().height(), 2.0);

    ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);

    // Занесение конкретных данных по расчёту в отчётную структуру по эксперименту определения свойств просадочности

#ifdef __DELETED_FRAGMENT__
    int sel_idx = -1;
    for (int i=0; i<UsingForCalc.count(); i++) { if (UsingForCalc[i]) {sel_idx = i; break;} }
    if (sel_idx <  0                            ) return;
    if (sel_idx >= ProcessDataForObrazcy.count()) return;
#endif /*__DELETED_FRAGMENT__*/

    argReportSlump.ProcessData = ProcessData_Result;
/*
    TProcessDataForOneObrazec pr_data = ProcessDataForObrazcy.at (sel_idx);

    ProcessData_Result.UsedExperiments[obrazec_idx_for_common_data].Obrazec.

    argReportSlump.Pressure.clear ();
    argReportSlump.Epsylon .clear ();
    argReportSlump.Eoed    .clear ();
    argReportSlump.DeltaH  .clear ();
    argReportSlump.e_porist.clear ();
    argReportSlump.m0      .clear ();
    argReportSlump.Ek      .clear ();
    int n = pr_data.Pressure .count();
    if (n > pr_data.Epsylon  .count()) n = pr_data.Epsylon  .count();
    if (n > pr_data.deltaH   .count()) n = pr_data.deltaH   .count();
    if (n > pr_data.KPorist  .count()) n = pr_data.KPorist  .count();
    if (n > pr_data.Ef       .count()) n = pr_data.Ef       .count();
    if (n > pr_data.mf       .count()) n = pr_data.mf       .count();
    if (n > pr_data.EpsylonTh.count()) n = pr_data.EpsylonTh.count();
    if (n > pr_data.H        .count()) n = pr_data.H        .count();
    if (n > pr_data.SoakedStateString.count()) n = pr_data.SoakedStateString.count();
    for (int i=0; i<n; i++)
    {
        argReportSlump.Pressure  .append (pr_data.Pressure .at(i));
        argReportSlump.Epsylon_f .append (pr_data.Epsylon  .at(i));
        argReportSlump.DeltaH    .append (pr_data.deltaH   .at(i));
        argReportSlump.e_porist  .append (pr_data.KPorist  .at(i));
        argReportSlump.Ef        .append (pr_data.Ef       .at(i));
        argReportSlump.mf        .append (pr_data.mf       .at(i));
        argReportSlump.Epsylon_th.append (pr_data.EpsylonTh.at(i));
        argReportSlump.H         .append (pr_data.H        .at(i));
        argReportSlump.FrozenThawedState.append (pr_data.SoakedStateString);
    }
*/
#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/
#ifdef __DELETED_FRAGMENT__
/*
    argReportSlump.Pressure_i_1 = ProcessData.Pi_1;
    argReportSlump.Pressure_i   = ProcessData.Pi  ;
    argReportSlump.Ef_i         = ProcessData.Ef  ;
    argReportSlump.mf_i         = ProcessData.mf   ;
//  argReportSlump.Kporist      = ProcessData.Kporist;
    argReportSlump.Epsylon_i    = ProcessData.Epsyloni;
    argReportSlump.Epsylon_i_1  = ProcessData.Epsyloni_1;
    argReportSlump.DeltaH_i     = ProcessData.DeltaHi;
    argReportSlump.DeltaH_i_1   = ProcessData.DeltaHi_1;

    argReportSlump.Ath          = ProcessData.Ath ;
    argReportSlump.mth          = ProcessData.mth ;
*/
    argReportSlump.Pressure_i_1 = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_PI_1       );    // .Pi_1;
    argReportSlump.Pressure_i   = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_PI         );    // .Pi  ;
    argReportSlump.Ef_i         = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_EF         );    // .Ef  ;
    argReportSlump.mf_i         = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_MF         );    // .mf   ;
//  argReportSlump.Kporist      = ProcessData.PropertiesDouble.GetVal();    // .Kporist;
    argReportSlump.Epsylon_i    = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_EPSYLON_I  );    // .Epsyloni;
    argReportSlump.Epsylon_i_1  = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_EPSYLON_I_1);    // .Epsyloni_1;
    argReportSlump.DeltaH_i     = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_DELTA_H_I  );    // .DeltaHi;
    argReportSlump.DeltaH_i_1   = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_DELTA_H_I_1);    // .DeltaHi_1;

    argReportSlump.Ath          = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_ATH        );    // .Ath ;
    argReportSlump.mth          = ProcessData.PropertiesDouble.GetVal(PROCESS_VALUES_SLUMP_MTH        );    // .mth ;
#endif /*__DELETED_FRAGMENT__*/
}
/*------------------------------------------------------------------*/
#ifndef IT_IS_UI_PROTOTYPE
bool DialogProcessSlump :: WasReportMade (QString &argReportFileName)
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
#endif /*IT_IS_UI_PROTOTYPE*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/


void DialogProcessSlump::on_btnTest1_clicked()
{
//  if (ui->stkDiagramms->currentIndex() != 5) ui->stkDiagramms->setCurrentIndex (5);
//  else                                       ui->stkDiagramms->setCurrentIndex (4);
    if (ui->stkDiagramms->currentIndex() != 1) ui->stkDiagramms->setCurrentIndex (1);
    else                                       ui->stkDiagramms->setCurrentIndex (2);
}
/*------------------------------------------------------------------*/



void DialogProcessSlump::on_pushButton_clicked()
{
    //
}



#ifndef IT_IS_UI_PROTOTYPE
/*------------------------------------------------------------------*/
/* функция и вспомогательные данные, используемые для расчёта       */
/* координаты времени, соответствующей заданному значению деформа-  */
/* ции. Поиск производится не по исходной выборке, а по аппроксими- */
/* рующему её полиному. Данная функция используются при аппроксима- */
/* ции линейных участков кривых                                     */
/*------------------------------------------------------------------*/
//static QVector <double> PolynomCoef;

//static double Polynom (double x)
double DialogProcessSlump :: Polynom (double x)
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
double DialogProcessSlump :: PolynomDeriv (double x)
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
#endif /*IT_IS_UI_PROTOTYPE*/

/*------------------------------------------------------------------*/

void DialogProcessSlump :: on_btnCalcAllOk_clicked ()
{
#ifndef IT_IS_UI_PROTOTYPE
    CalcAllOk ();
#endif /*IT_IS_UI_PROTOTYPE*/
}
void DialogProcessSlump :: on_btnCalcAllOkTh_clicked ()
{
#ifndef IT_IS_UI_PROTOTYPE
    CalcAllOk ();
#endif /*IT_IS_UI_PROTOTYPE*/
}
#ifndef IT_IS_UI_PROTOTYPE
void DialogProcessSlump :: CalcAllOk ()
{
    // первоначальный сброс в структуре расчёта всех данных,
    // касающихся E
/*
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
    ProcessData.USED_EXP_ONE .ClearData ();
    ProcessData.USED_EXP_TWO1.ClearData ();
    ProcessData.USED_EXP_TWO2.ClearData ();
*/
    ProcessData.PropertiesDouble.Clear ();
    ProcessData.USED_EXP.clear ();

    // внесение значений в структуру расчёта
/*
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
*/
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_PI_1       , NewCalcVal_Pi_1       , "Pi_1"       , "кПа"  , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_PI         , NewCalcVal_Pi         , "Pi"         , "кПа"  , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_EF         , NewCalcVal_Ef         , "Ef"         , "кПа"  , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_MF         , NewCalcVal_mf         , "mf"         , "кПа"  , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_E_0        , NewCalcVal_e0         , "e0"         , "д.е." , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_K_PORIST   , NewCalcVal_Kporist    , "Kporist"    , "д.е." , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_BETA       , NewCalcVal_Beta       , "Beta"       , ""     , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_EPSYLON_I_1, NewCalcVal_Epsylon1i_1, "Epsylon1i_1", "д.е." , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_EPSYLON_I  , NewCalcVal_Epsylon1i  , "Epsylon1i"  , "д.е." , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_DELTA_H_I_1, NewCalcVal_DeltaHi_1  , "DeltaHi_1"  , "мм"   , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_DELTA_H_I  , NewCalcVal_DeltaHi    , "DeltaHi"    , "мм"   , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_ATH        , NewCalcVal_Ath        , "Ath"        , "д.е." , true);
    ProcessData.PropertiesDouble.Add (PROCESS_VALUES_SLUMP_MTH        , NewCalcVal_mth        , "mth"        , "кПа-1", true);

    // проход по всем образцам и по тому из них, который
    // выделен и выбран на графике, внесение данных в структуру расчёта
    if ((SelectedGraphForCalcAll >= 0) && (SelectedGraphForCalcAll < GparhsForCalcAll.count()))
    {
        int i = GparhsForCalcAll[SelectedGraphForCalcAll].ObrazecIdxInList;
        if ((i >= 0) && (i < Obrazcy.count()))
        {
            int obr_idx = Obrazcy[i].ID;
/*
            ProcessData.USED_EXP_ONE.ID = obr_idx;
            ProcessData.USED_EXP_ONE.TrendColor = ui->tableWidget->item(i, 0)->backgroundColor();
*/
            TExperimentInProcessUsingDescription exp_using;
            exp_using.ExpID = obr_idx;
            exp_using.TrendColor = ui->tableWidget->item(i, 0)->backgroundColor();
            ProcessData.USED_EXP.append (exp_using);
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
#endif /*IT_IS_UI_PROTOTYPE*/

void DialogProcessSlump :: on_btnCalcAllCancel_clicked ()
{
#ifndef IT_IS_UI_PROTOTYPE
    SetCalcModeNone ();
    SlotShowProcessedData ();
#endif /*IT_IS_UI_PROTOTYPE*/
}

void DialogProcessSlump :: on_btnCalcAllClose_clicked ()
{
#ifndef IT_IS_UI_PROTOTYPE
    SetCalcModeNone ();
    SlotShowProcessedData ();
#endif /*IT_IS_UI_PROTOTYPE*/
}

#ifndef IT_IS_UI_PROTOTYPE
void DialogProcessSlump :: ShowValOnLabel (QLabel *pLabel, double Val)
{
    if (TVoidValueWork :: HasValue (Val)) pLabel->setText (QString::number (Val));
    else                                  pLabel->setText ("???");
}
#endif /*IT_IS_UI_PROTOTYPE*/


void DialogProcessSlump::on_btnCalcAllCancelTh_clicked()
{
#ifndef IT_IS_UI_PROTOTYPE
    SetCalcModeNone ();
    SlotShowProcessedData ();
#endif /*IT_IS_UI_PROTOTYPE*/
}
void DialogProcessSlump::on_btnCalcAllCloseTh_clicked()
{
#ifndef IT_IS_UI_PROTOTYPE
    SetCalcModeNone ();
    SlotShowProcessedData ();
#endif /*IT_IS_UI_PROTOTYPE*/
}

#ifndef IT_IS_UI_PROTOTYPE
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
#endif /*IT_IS_UI_PROTOTYPE*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
#ifndef IT_IS_UI_PROTOTYPE
/*------------------------------------------------------------------*/
/* CalcAthAndMth - расчёт величин Ath и Mth путём проведения        */
/* аппроксимирующей касательной к точкам графика                    */
/*------------------------------------------------------------------*/
bool DialogProcessSlump :: CalcAthAndMth ()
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
#endif /*IT_IS_UI_PROTOTYPE*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
void DialogProcessSlump::contextMenuRequest(QPoint pos)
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
void DialogProcessSlump :: contextMenuRequest (QMouseEvent *ev)
{
    if (ev->button() != Qt::RightButton) return;

    QMenu *menu = new QMenu(this);
    menu->setAttribute (Qt::WA_DeleteOnClose);

    bool is_calc_frozen = (ui->stkDiagramms->currentIndex() == 2);
    bool is_calc_thawed = (ui->stkDiagramms->currentIndex() == 3);

    if (is_calc_frozen)
    {
        if (ui->pltCalc_OneCurve->legend->visible()) menu->addAction("Скрыть легенду" , this, SLOT(hideLegend()));
        else                                           menu->addAction("Открыть легенду", this, SLOT(showLegend()));
        menu->popup(ui->pltCalc_OneCurve->mapToGlobal(ev->pos()));
    }
    if (is_calc_thawed)
    {
        if (ui->pltCalc_TwoCurve->legend->visible()) menu->addAction("Скрыть легенду" , this, SLOT(hideLegend()));
        else                                           menu->addAction("Открыть легенду", this, SLOT(showLegend()));
        menu->popup(ui->pltCalc_TwoCurve->mapToGlobal(ev->pos()));
    }
}

void DialogProcessSlump::hideLegend()
{
    ui->pltCalc_OneCurve->legend->setVisible (false);
    ui->pltCalc_TwoCurve->legend->setVisible (false);
    ui->pltCalc_OneCurve->replot ();
    ui->pltCalc_TwoCurve->replot ();
}
void DialogProcessSlump::showLegend()
{
    ui->pltCalc_OneCurve->legend->setVisible (true );
    ui->pltCalc_TwoCurve->legend->setVisible (true );
    ui->pltCalc_OneCurve->replot ();
    ui->pltCalc_TwoCurve->replot ();
}
#ifndef IT_IS_UI_PROTOTYPE
#endif /*IT_IS_UI_PROTOTYPE*/

void DialogProcessSlump::on_btnHelp_clicked()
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

#ifndef IT_IS_UI_PROTOTYPE
//  QDir appDir (qApp->applicationDirPath());
    QDir plugin_doc_dir = pMainObject->GetPluginDocDirectory ();
    if (plugin_doc_dir == QDir ()) return;

    QString help_file_url = "file:///" + plugin_doc_dir.absoluteFilePath("USERS_MANUAL/HTML/ProcessSlump/ProcessSlump.html");
    text->setSource (QUrl(help_file_url));
#endif /*IT_IS_UI_PROTOTYPE*/

    connect (buttonBack   , SIGNAL(clicked()), text, SLOT(backward()));
    connect (buttonForward, SIGNAL(clicked()), text, SLOT(forward ()));
    connect (buttonHome   , SIGNAL(clicked()), text, SLOT(home    ()));

    connect (text, SIGNAL(backwardAvailable(bool)), buttonBack   , SLOT(setEnabled(bool)));
    connect (text, SIGNAL(forwardAvailable (bool)), buttonForward, SLOT(setEnabled(bool)));

    connect (text, SIGNAL(sourceChanged(QUrl)), widget, SLOT(update()));

    widget->exec ();
}

/// <!-- --------------------------------------------- -->
/// \brief DialogProcessSlump::FillTableObrazcy -
///     заполнение таблицы со списком доступных образцов
/// <!-- --------------------------------------------- -->
void DialogProcessSlump :: FillTableObrazcy ()
{
    // создание столбцов в таблице данных
    ui->tblObrazcy->setColumnCount (3);
    // формирование заголовков таблицы данных
    QTableWidgetItem *newItem0 = new QTableWidgetItem(QString("№"));
    ui->tblObrazcy->setHorizontalHeaderItem (0, newItem0);
    QTableWidgetItem *newItem1 = new QTableWidgetItem(QString("Исп. в\nрасч."));
    ui->tblObrazcy->setHorizontalHeaderItem (1, newItem1);
    QTableWidgetItem *newItem2 = new QTableWidgetItem(QString("Образец"));
    ui->tblObrazcy->setHorizontalHeaderItem (2, newItem2);

    // скрываем вертикальный заголовок
    ui->tblObrazcy->verticalHeader()->setHidden (true);
    // делаем первые три столбца минимальной ширины
    ui->tblObrazcy->horizontalHeader()->resizeSection (0, 40);
    ui->tblObrazcy->horizontalHeader()->resizeSection (1, 40);

    // первоначально очищаем таблицу данных
    ui->tblObrazcy->setRowCount (0);

    if (pObrazcy == 0) return;

    // заполнение таблицы данными по образцам
    for (int i=0; i<pObrazcy->count(); i++)
    {
        QString val;
        QTableWidgetItem *p_item[20];
        int col;

        // добавление новой строки в таблицу
        ui->tblObrazcy->insertRow (i);
        col = 0;

        for (col=0; col<20; col++)
        {
            if (false); // просто для удобства форматирования

            // столбец 0 - порядковый номер строки в таблице и индикатор цвета,
            //             которым будет выводиться график соответствующего образца
            else if (col == 0)
            {
                val = QString::number (i + 1);
                p_item[col] = new QTableWidgetItem (val);
                QColor backcolor = AutoColorForTrend ();
                QColor textcolor = ContrastTextColor (backcolor);
                p_item[col]->setBackground (QBrush(backcolor));
                p_item[col]->setForeground (QBrush(textcolor));
                ui->tblObrazcy->setItem (i, col, p_item[col]);
                ui->tblObrazcy->item(i, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 1 - чекбокс, показывающий, используется ли данный
            //             образец в расчёте значений
            else if (col == 1)
            {
                // Создаём виджет, который будет содержать в себе чекбокс
                QWidget * checkbox_widget = new QWidget ();
                QLabel  * label           = new QLabel  ();       // объявляем и инициализируем метку (для вывода изображения - галочки)
                label   ->setText    (" "  );
                QHBoxLayout *layout_checkbox = new QHBoxLayout (checkbox_widget); // создаём слой с привязкой к виджету
                layout_checkbox->addWidget (label   );            // Устанавливаем метку   в слой
                layout_checkbox->setAlignment (Qt::AlignCenter);  // Отцентровываем чекбокс
                layout_checkbox->setContentsMargins (0,0,0,0);    // Устанавливаем нулевые отступы

                // Устанавливаем чекбокс в соответствующую колонку
                ui->tblObrazcy->setCellWidget (i, col, checkbox_widget);
            }

            // столбец 2 - краткое обозначение образца
            else if (col == 2)
            {
                val = pObrazcy->at(i).ObrazecName;
                p_item[col] = new QTableWidgetItem (val);
                bool is_experiment_data = (pObrazcy->at(i).ExperimentData.count() > 0);
                if (is_experiment_data)
                {
                    p_item[col]->setIcon (QIcon(":/PICS/experiment_data_5.png"));
                }
                else
                {
                    p_item[col]->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
                }
                ui->tblObrazcy->setItem (i, col, p_item[col]);
            }

            else break;

        } // end for col

    } // end for row

    // Переотрисовка таблицы со списком образцов чтобы отобразить признаки
    // использования экспериментов.
    ShowUsingSignsInObrazcyList ();
}

/// <!-- --------------------------------------------- -->
/// \brief DialogProcessSlump::ShowProcessData_Result -
///     вызов показа результирующих данных расчёта
/// <!-- --------------------------------------------- -->
#ifdef __DELETED_FRAGMENT__
void DialogProcessSlump :: ShowProcessData_Result ()
{
    // отображение данных в панелях результатов

    ShowValOnLabel (ui->lblResultVal_Pset, ProcessData_Result.Pset_kPa);

    ShowValOnLabel (ui->lblResultVal_EpsylonSl  , ProcessData_Result.EpsylonSl_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSl_2, ProcessData_Result.EpsylonSl_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSl_3, ProcessData_Result.EpsylonSl_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSl_4, ProcessData_Result.EpsylonSl_d_ed);

    ShowValOnLabel (ui->lblResultVal_Psl  , ProcessData_Result.Psl_kPa);
    ShowValOnLabel (ui->lblResultVal_Psl_3, ProcessData_Result.Psl_kPa);
    ShowValOnLabel (ui->lblResultVal_Psl_4, ProcessData_Result.Psl_kPa);

    ShowValOnLabel (ui->lblResultVal_EpsylonSW  , ProcessData_Result.EpsylonSW_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSW_3, ProcessData_Result.EpsylonSW_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSW_4, ProcessData_Result.EpsylonSW_d_ed);

    ShowValOnLabel (ui->lblResultVal_Wsl, ProcessData_Result.Wsl_d_ed);

    // показ нужной панели результирующих данных,
    // в зависимости от схемы расчёта (эксперимента)
    SetResultScheme (ProcessData_Result.Scheme);

    // отображение данных в панели графиков
    {
        // первоначальная очистка графиков отображения результирующих данных
        ui->pltResult_OneCurve     ->clearGraphs ();
        ui->pltResult_TwoCurve     ->clearGraphs ();
        ui->pltResult_Combined     ->clearGraphs ();
        ui->pltResult_FourFiveCurve->clearGraphs ();

        ui->pltResult_OneCurve     ->clearPlottables ();
        ui->pltResult_TwoCurve     ->clearPlottables ();
        ui->pltResult_Combined     ->clearPlottables ();
        ui->pltResult_FourFiveCurve->clearPlottables ();

        // если расчитано по схеме одной крвой, то отображение линий на соответствующем графике
        if (ProcessData_Result.Scheme == scheme_ONE_CURVE)
        {
            double p_max = 0.0, epsylon_max = 0.0;

            // проход по всем образцам (экспериментам), участыующим в расчёте
            for (int used_exp_idx=0; used_exp_idx<ProcessData_Result.UsedExperiments.count(); used_exp_idx++)
            {
                QCPGraph *p_graph_p_epsylon;    // для отображения узловых точек графика в виде кружочков
                QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
                QVector <double> vec_p  ;
                QVector <double> vec_eps;
                QCPAxis *axis_p   = ui->pltResult_OneCurve->xAxis;
                QCPAxis *axis_eps = ui->pltResult_OneCurve->yAxis;
                p_graph_p_epsylon = ui->pltResult_OneCurve->addGraph (axis_p, axis_eps);
                p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
                ui->pltResult_OneCurve->addPlottable (p_curve_p_epsylon);

                vec_p  .clear ();
                vec_eps.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.count(); j++)
                {
                    if (j == 0)
                    {
                        vec_p  .append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.P_kPa       );
                        vec_eps.append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.epsylon_d_ed);
                    }

                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.P_kPa       ;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.epsylon_d_ed;
                    vec_p  .append (p      );
                    vec_eps.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_graph_p_epsylon->clearData ();
                p_graph_p_epsylon->setData (vec_p, vec_eps);
                p_curve_p_epsylon->clearData ();
                p_curve_p_epsylon->setData (vec_p, vec_eps);

                p_graph_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                p_graph_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

                // установка цвета графикам текущего эксперимента на диаграммах
                QPen   pen (QBrush(), 2);
                QColor color = ProcessData_Result.UsedExperiments.at(used_exp_idx).TrendColor;
                pen.setColor (color);
                p_graph_p_epsylon->setPen (pen);
                p_curve_p_epsylon->setPen (pen);

                // график исходных жанных (для наглядности)

                QCPCurve *p_curve_p_epsylon_src;// для отображения линии графика исходных данных
                QVector <double> vec_p_src  ;
                QVector <double> vec_eps_src;
                p_curve_p_epsylon_src = new QCPCurve (axis_p, axis_eps);
                ui->pltResult_OneCurve->addPlottable (p_curve_p_epsylon_src);

                vec_p_src  .clear ();
                vec_eps_src.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.count(); j++)
                {
                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).P_kPa       ;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).epsylon_d_ed;
                    vec_p_src  .append (p      );
                    vec_eps_src.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_curve_p_epsylon_src->clearData ();
                p_curve_p_epsylon_src->setData (vec_p_src, vec_eps_src);

                // установка цвета графикау исходных данных текущего эксперимента
                QPen   pen_src (QBrush(), 2);
                QColor color_src = QColor (Qt::lightGray);
                pen_src.setColor (color_src);
                p_curve_p_epsylon_src->setPen (pen_src);
            }

            ui->pltResult_OneCurve->xAxis ->setRange (0.0, (p_max      *1.5));
            ui->pltResult_OneCurve->yAxis ->setRange (0.0, (epsylon_max*1.5));

            ui->pltResult_OneCurve->xAxis->setLabel ("Давление P, кПа    ."  );
            ui->pltResult_OneCurve->yAxis->setLabel ("Отн. деформация ε    .");

            ui->pltResult_OneCurve->replot ();
        }

        // если расчитано по схеме двух кривых, то отображение линий на соответствующем графике
        // если расчитано по комбинированной схеме, то отображение линий на соответствующем графике
        // если расчитано по схеме четырёх-пяти кривых, то отображение линий на соответствующем графике
    }

    // в списке образцов (в таблице) отображаются признаки использования в расчёте

    // Переотрисовка таблицы со списком образцов чтобы отобразить
    // признаки использования экспериментов.
    ShowUsingSignsInObrazcyList ();

    return;
}
#endif /*__DELETED_FRAGMENT__*/

/// <!-- --------------------------------------------- -->
/// \brief DialogProcessSlump::SetResultScheme -
///     отображение схемы испытания в панели результатов,
///     а также показ соответствующего графика результатов.
/// \details При вызове этой функции отображается текст
///     с названием схемы, а также та группа
///     расчётных данных, которая относится к этой схеме.
///     Остальные группы результатов скрываются.
/// \param inScheme - параметр - код схемы испытания
/// <!-- --------------------------------------------- -->
#ifdef __DELETED_FRAGMENT__
void DialogProcessSlump :: SetResultScheme (TScheme inScheme)
{
    // текст в заголовке групп - серый, чтобы не путался с данными
    ui->grpResultOneCurve     ->setStyleSheet ("QGroupBox {color : gray;}");
    ui->grpResultTwoCurve     ->setStyleSheet ("QGroupBox {color : gray;}");
    ui->grpResultCombined     ->setStyleSheet ("QGroupBox {color : gray;}");
    ui->grpResultFourFiveCurve->setStyleSheet ("QGroupBox {color : gray;}");

    // по умолчанию схема не указана ...
    ui->lblResultValScheme->setText       ("не указана");
    ui->lblResultValScheme->setStyleSheet ("QLabel {color : red;}");
    ui->stkResultGroups->setCurrentIndex (0);
    ui->stkDiagramms   ->setCurrentIndex (0);

    // ... и все группы расчётных данных скрыты
    ui->grpResultOneCurve     ->hide ();
    ui->grpResultTwoCurve     ->hide ();
    ui->grpResultCombined     ->hide ();
    ui->grpResultFourFiveCurve->hide ();

    // собственно отображение данных в зависимости от схемы
    switch (inScheme)
    {
        case scheme_ONE_CURVE:
            ui->lblResultValScheme->setText       ("по одной кривой");
            ui->lblResultValScheme->setStyleSheet ("QLabel {color : blue;}");
            ui->grpResultOneCurve->setVisible (true );
            ui->stkResultGroups->setCurrentIndex (1);
            ui->stkDiagramms   ->setCurrentIndex (1);
            break;
        case scheme_TWO_CURVE:
            ui->lblResultValScheme->setText       ("по двум кривым");
            ui->lblResultValScheme->setStyleSheet ("QLabel {color : blue;}");
            ui->grpResultTwoCurve->setVisible (true );
            ui->stkResultGroups->setCurrentIndex (2);
            ui->stkDiagramms   ->setCurrentIndex (2);
            break;
        case scheme_COMBINED:
            ui->lblResultValScheme->setText       ("комбинированная");
            ui->lblResultValScheme->setStyleSheet ("QLabel {color : blue;}");
            ui->grpResultCombined->setVisible (true );
            ui->stkResultGroups->setCurrentIndex (3);
            ui->stkDiagramms   ->setCurrentIndex (3);
            break;
        case scheme_FOUR_FIVE_CURVE:
            ui->lblResultValScheme->setText       ("по четырём-пяти кривым");
            ui->lblResultValScheme->setStyleSheet ("QLabel {color : blue;}");
            ui->grpResultFourFiveCurve->setVisible (true );
            ui->stkResultGroups->setCurrentIndex (4);
            ui->stkDiagramms   ->setCurrentIndex (4);
            break;
        default:
            break;
    }
}
#endif /*__DELETED_FRAGMENT__*/

/// <!-- --------------------------------------------- -->
/// \brief DialogProcessSlump::SetProcessScheme -
///     переход к расчёту по выбранному методу - скрытие
///     панели результатов и показ панели расчёта нужным
///     методом вместо результирующего графика
/// \details При вызове этой функции отображается текст
///     с названием схемы, а также та группа
///     расчётных данных, которая относится к этой схеме.
///     Остальные группы результатов скрываются.
/// \param inScheme - параметр - код схемы испытания
/// <!-- --------------------------------------------- -->
#ifdef __DELETED_FRAGMENT__
void DialogProcessSlump :: SetProcessScheme (TScheme inScheme)
{
    // если заданный режим - "расчёт не производится", то
    // никаких действий не производится
    if ((inScheme == scheme_NONE) || (inScheme == scheme_UNKNOWN) || (inScheme == scheme_Stub))
    {
        return;
    }

    // скрытие блока с кнопками "произвести расчёт"
    // и "просмотреть подробности расчёта"
    ui->grpMakeProcessButtons->setVisible (false);
    ui->grpViewProcessButtons->setVisible (false);

    // собственно отображение данных в зависимости от схемы
    switch (inScheme)
    {
        case scheme_ONE_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (5);
            break;
        case scheme_TWO_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (6);
            break;
        case scheme_COMBINED:
            ui->stkDiagramms   ->setCurrentIndex (7);
            break;
        case scheme_FOUR_FIVE_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (8);
            break;
        default:
            break;
    }
}
#endif /*__DELETED_FRAGMENT__*/

void DialogProcessSlump :: on_btnMakeProc_OneCurve_clicked ()
{
//  SetSubMode_MakeProcess (scheme_ONE_CURVE);

    // устанавливается подрежим "производится расчёт"
    ShowResult_MakeProcess_SubMode = submodeMakeProcess;

    // Если схема текщего расчёта отличается от новой выбранной,
    // то производится очистка данных текущего расчёта
    if (ProcessData_Temp.Scheme != scheme_ONE_CURVE) ProcessData_Temp.Clear ();

    // на всякий случай список используемых образцов чистится от
    // используемых не по назначению
    for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
    {
        if (ProcessData_Temp.UsedExperiments.at(i).RoleApplied != TExperimentDataUsedInProcess::roleSoakAtEnd)
        {
            ProcessData_Temp.UsedExperiments.removeAt (i);
        }
    }

    // устанавливаем в обработке выбранную схему расчёта
    ProcessData_Temp.Scheme = scheme_ONE_CURVE;

    // показ требуемой вкладки в панели диаграмм в
    // соответствии со схемой расчёта
    OpenProcessDiagramm ();

    // показа блока с кнопками "произвести расчёт"
    // или "просмотреть подробности расчёта", то есть,
    // с кнопками входа в режим расчёта
    ShowOrHideProceesEnterButtonPanel ();

    // показ общих кнопок  диалога Ok и Cancel или Close
    // (в зависимости от того, в каком режиме открыт диалог в целом -
    // с возможностью проведения и сохранения расчёта или только
    // просмотра расчёта, без его применения)
    // Если никаких изменений обработки ещё не было сделано, то
    // кнопки Ok и Cancel тоже прячем, а показываем Close
    ShowOrHideMainDialogButtons ();

    // скрытие кнопок Process_Apply, Process_Cancel и Process_Close
    ShowOrHideProcessExitButtons ();

    // скрытие индикаторов того, что производится расчёт
    ShowOrHideProcessSchemeIndicators ();

    // Переотрисовка таблицы со списком образцов чтобы отобразить
    // признаки использования экспериментов.
    ShowUsingSignsInObrazcyList ();

    // собственно произведение расчёта
    MakeProcess ();
}

void DialogProcessSlump::on_btnMakeProc_TwoCurve_clicked()
{
//  SetSubMode_MakeProcess (scheme_TWO_CURVE);
//  SetSubMode_MakeProcess (scheme_ONE_CURVE);

    // устанавливается подрежим "производится расчёт"
    ShowResult_MakeProcess_SubMode = submodeMakeProcess;

    // Если схема текщего расчёта отличается от новой выбранной,
    // то производится очистка данных текущего расчёта
    if (ProcessData_Temp.Scheme != scheme_TWO_CURVE) ProcessData_Temp.Clear ();

    // на всякий случай список используемых образцов чистится от
    // используемых не по назначению
    for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
    {
        if ((ProcessData_Temp.UsedExperiments.at(i).RoleApplied != TExperimentDataUsedInProcess::roleSoakAtEnd  ) &&
            (ProcessData_Temp.UsedExperiments.at(i).RoleApplied != TExperimentDataUsedInProcess::roleSoakAtBegin)  )
        {
            ProcessData_Temp.UsedExperiments.removeAt (i);
        }
    }

    // устанавливаем в обработке выбранную схему расчёта
    ProcessData_Temp.Scheme = scheme_TWO_CURVE;

    // показ требуемой вкладки в панели диаграмм в
    // соответствии со схемой расчёта
    OpenProcessDiagramm ();

    // показа блока с кнопками "произвести расчёт"
    // или "просмотреть подробности расчёта", то есть,
    // с кнопками входа в режим расчёта
    ShowOrHideProceesEnterButtonPanel ();

    // показ общих кнопок  диалога Ok и Cancel или Close
    // (в зависимости от того, в каком режиме открыт диалог в целом -
    // с возможностью проведения и сохранения расчёта или только
    // просмотра расчёта, без его применения)
    // Если никаких изменений обработки ещё не было сделано, то
    // кнопки Ok и Cancel тоже прячем, а показываем Close
    ShowOrHideMainDialogButtons ();

    // скрытие кнопок Process_Apply, Process_Cancel и Process_Close
    ShowOrHideProcessExitButtons ();

    // скрытие индикаторов того, что производится расчёт
    ShowOrHideProcessSchemeIndicators ();

    // Переотрисовка таблицы со списком образцов чтобы отобразить
    // признаки использования экспериментов.
    ShowUsingSignsInObrazcyList ();

    // собственно произведение расчёта
    MakeProcess ();
}

void DialogProcessSlump::on_btnMakeProc_Combined_clicked()
{
//  SetSubMode_MakeProcess (scheme_COMBINED);
}

void DialogProcessSlump::on_btnMakeProc_FourFiveCurve_clicked()
{
//  SetSubMode_MakeProcess (scheme_FOUR_FIVE_CURVE);
}

void DialogProcessSlump::on_btnProcessAll_Apply_clicked()
{
    // запоминаем внесённые изменения
    ProcessData_Result = ProcessData_Temp;

    // комплексный показ текущих данных
    // обработки (без показа деталей расчёта).
    // устанавливается подрежим просмотра
    // (см. @ref SetSubMode_ShowResult ), после чего вызывается
    // отрисовка всех необходимых элементов отображения
    ShowResult ();

    return;
}

void DialogProcessSlump::on_btnProcessAll_Cancel_clicked()
{
    // игнорируем внесённые изменения

    // комплексный показ текущих ланных
    // обработки (без показа деталей расчёта).
    // устанавливается подрежим просмотра
    // (см. @ref SetSubMode_ShowResult ), после чего вызывается
    // отрисовка всех необходимых элементов отображения
    ShowResult ();

    return;
}

void DialogProcessSlump::on_btnProcessAll_Close_clicked()
{
    // игнорируем внесённые изменения

    // комплексный показ текущих ланных
    // обработки (без показа деталей расчёта).
    // устанавливается подрежим просмотра
    // (см. @ref SetSubMode_ShowResult ), после чего вызывается
    // отрисовка всех необходимых элементов отображения
    ShowResult ();

    return;
}

/*------------------------------------------------------------------*/
/*    реакция на выбор пользователем экспериментов для отрисовки    */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SlotSelectionChanged ()
{
//  SlotRepaintAndRecalc ();
}
void DialogProcessSlump :: SlotOnTableClicked (int Row, int Column)
{
//  qDebug () << "----- 1 ----- : row=" << Row << ", Column=" << Column;

    // если клик был произведён на столбце с выбором цвета для состояния 0,
    // то производим выбор цвета
    if (Column == 0)
    {
        SelectTrendColor (Row);
        return;
    }

    // проверка: Идёт расчёт (была выбрана какая-либо схема расчёта)
    if (ShowResult_MakeProcess_SubMode == submodeShowResult)
    {
        // Переотрисовка таблицы со списком образцов чтобы отобразить признаки
        // использования экспериментов.
        ShowUsingSignsInObrazcyList ();

        return;
    }

    // Дальше действия производятся уже только для под-режима Идёт расчёт,
    // то есть, ShowResult_MakeProcess_SubMode == submodeMakeProcess

    // Считывание отмеченного образца
    TExperimentDataUsedInProcess a;
    a.Obrazec = pObrazcy->at(Row);

    // Признак "надо добавлять данный образец к выбранным для обработки" изначально устанавливается:
    bool accept_to_used_flag = true ;

    // проверка: Данный образец уже отмечен ранее для использования в расчёте?
    int idx_in_list_of_using = -1; // индекс образца в списке используемых для расчёта (если не используется, т. е., отсутствует в списке, то -1)
    for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
    {
        if (ProcessData_Temp.UsedExperiments.at(i).Obrazec.ID == a.Obrazec.ID) idx_in_list_of_using = i;
    }

    if (idx_in_list_of_using >= 0)
    {
        // если данный образец уже используется в расчёте, то
        // Удалить данный образец из списка выбранных
        ProcessData_Temp.UsedExperiments.removeAt (idx_in_list_of_using);

        // Признак "надо добавлять данный образец к выбранным для обработки" сбрасывается:
        accept_to_used_flag = false;
    }
    else
    {
        // если данный образец ещё не был ранее выбран для использования в обработке

        // действия в зависимости от текущей схемы расчёта
        if (ProcessData_Temp.Scheme == scheme_ONE_CURVE)
        {
            // Расчёт по методу "одной кривой"

            // Установка способа использования данного образца в расчёте.
            // как испытание с замачиванием в конце нагружения ("первая кривая")
            a.RoleApplied = TExperimentDataUsedInProcess::roleSoakAtEnd;

            // - Удалить признаки использования для всех ранее использовавшихся образцов
            ProcessData_Temp.UsedExperiments.clear ();
            idx_in_list_of_using = -1;
        }
        else if (ProcessData_Temp.Scheme == scheme_TWO_CURVE)
        {
            // Расчёт по методу "двух кривых"

            // - Запрос о способе использования данного образца в расчёте.
            // Варианты:
            // 1) как испытание с замачиванием в конце нагружения ("первая кривая")
            // 2) как испытание с полным предварительным замачиванием ("вторая кривая")
            DialogProcessSlump_CurveTypeSelect *p_dlg = new DialogProcessSlump_CurveTypeSelect (this);
            p_dlg->SetVariantEnabled_AtEnd    (true );
            p_dlg->SetVariantEnabled_AtBegin  (true );
            p_dlg->SetVariantEnabled_Combined (false);
            p_dlg->SetVariantEnabled_Partial  (false);
            int dlg_res = p_dlg->exec ();
            if (dlg_res != QDialog::Accepted) return;
            a.RoleApplied = p_dlg->GetRole ();

            // Проверка, используется ли уже другой эксперимент в этом качестве
            int already_occuped_idx = -1;
            for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
            {
                if (ProcessData_Temp.UsedExperiments.at(i).RoleApplied == a.RoleApplied) already_occuped_idx = i;
            }

            // Уже есть другой эксперимент, участвующий в расчёте в этом качестве
            if (already_occuped_idx >= 0)
            {
                // Запрос: использовать данный образец в расчёте вместо ранее выбранного?
                bool delete_already_occuped = false;
                QMessageBox::StandardButton reply;
                reply = QMessageBox::question (this, QString::fromUtf8("Подтверждение замены"),
                                               QString::fromUtf8("В расчёте уже используется другой образец в этом качестве.\n"
                                                                 " Использовать вместо него выбранный образец?"),
                                               QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
                delete_already_occuped = (reply == QMessageBox::Yes);

                // Использовать вместо?
                if (delete_already_occuped)
                {
                    // Удалить ранее использовавшийся образец из списка выбранных
                    ProcessData_Temp.UsedExperiments.removeAt (already_occuped_idx);
                }
                else
                {
                    // Признак "надо добавлять данный образец к выбранным для обработки" сбрасывается:
                    accept_to_used_flag = false;
                }
            }
        }
        else if (ProcessData_Temp.Scheme == scheme_COMBINED)
        {
            // Расчёт по "комбинированному" методу

            // Установка способа использования данного образца в расчёте.
            // как испытание с замачиванием в конце нагружения ("первая кривая")
            a.RoleApplied = TExperimentDataUsedInProcess::roleSoakCombined;

            // - Удалить признаки использования для всех ранее использовавшихся образцов
            ProcessData_Temp.UsedExperiments.clear ();
            idx_in_list_of_using = -1;
        }
        else if (ProcessData_Temp.Scheme == scheme_TWO_CURVE)
        {
            // Расчёт по методу "двух кривых"

            // - Запрос о способе использования данного образца в расчёте.
            // Варианты:
            // 1) как испытание с замачиванием в конце нагружения ("первая кривая")
            // 2) как испытание с полным предварительным замачиванием ("вторая кривая")
            // 3) как испытание с частичным предварительным замачиванием и полным
            //    водонасыщением в конце (указать процент предварительного увлажнения)
            DialogProcessSlump_CurveTypeSelect *p_dlg = new DialogProcessSlump_CurveTypeSelect (this);
            p_dlg->SetVariantEnabled_AtEnd    (true );
            p_dlg->SetVariantEnabled_AtBegin  (true );
            p_dlg->SetVariantEnabled_Combined (false);
            p_dlg->SetVariantEnabled_Partial  (true );
            int dlg_res = p_dlg->exec ();
            if (dlg_res != QDialog::Accepted) return;
            a.RoleApplied = p_dlg->GetRole ();

            // Проверка, используется ли уже другой эксперимент в этом качестве
            int already_occuped_idx = -1;
            for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
            {
                if (ProcessData_Temp.UsedExperiments.at(i).RoleApplied == a.RoleApplied) already_occuped_idx = i;
            }

            // Уже есть другой эксперимент, участвующий в расчёте в этом качестве
            if (already_occuped_idx >= 0)
            {
                // Запрос: использовать данный образец в расчёте вместо ранее выбранного?
                bool delete_already_occuped = false;
                QMessageBox::StandardButton reply;
                reply = QMessageBox::question (this, QString::fromUtf8("Подтверждение замены"),
                                               QString::fromUtf8("В расчёте уже используется другой образец в этом качестве.\n"
                                                                 " Использовать вместо него выбранный образец?"),
                                               QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
                delete_already_occuped = (reply == QMessageBox::Yes);

                // Использовать вместо?
                if (delete_already_occuped)
                {
                    // Удалить ранее использовавшийся образец из списка выбранных
                    ProcessData_Temp.UsedExperiments.removeAt (already_occuped_idx);
                }
                else
                {
                    // Признак "надо добавлять данный образец к выбранным для обработки" сбрасывается:
                    accept_to_used_flag = false;
                }
            }
        }

    } // endif если данный образец ещё не был ранее выбран для использования в обработке

    // надо ли добавлять данный образец к выбранным для обработки
    if (accept_to_used_flag)
    {
        // Запоминание цвета, которым данный образец представляется на графиках
        a.TrendColor = ui->tblObrazcy->item (Row, 0)->backgroundColor ();

        // дополнительные расчёты для исходных точек - проход по всем точкам
        // исходных данных чтобы заполнить возможно недостающие поля (может
        // потребоваться потом для отчётов)
        PreProcess_CalcMissingValuesInSrcData (a.Obrazec);

        // Добавить образец в список используемых при расчёте, при этом применить
        // его цвет графика и тип использования (а также процент начального
        // увлажнения, если тип использования - частично увлажненный)
        ProcessData_Temp.UsedExperiments.append (a);
    }

    /// \brief MakeProcess - собственно расчёт (обработка) в зависимости от
    ///     выбранного метода, а также отрисовка данных производящегося расчёта.
    MakeProcess ();

    // Переотрисовка таблицы со списком образцов чтобы отобразить признаки
    // использования экспериментов.
    ShowUsingSignsInObrazcyList ();


    return;
}

void DialogProcessSlump :: ShowUsingSignsInObrazcyList ()
{
    QTableWidget *p_tbl = ui->tblObrazcy;
    int column_chk  = 1; // столбец 1 - чекбокс, показывающий, используется ли данный
                      // образец в расчёте значений
    int column_name = 2; // столбец 2 - краткое обозначение образца

    QColor color_not_used              = Qt::white             ; // Qt::white;
    QColor color_used_as_soak_at_end   = QColor ( 50, 100,  50); // Qt::blue ;
    QColor color_used_as_soak_at_begin = QColor ( 50,  50, 100); // Qt::green;
    QColor color_used_as_soak_combined = QColor (100,  50,  50); // Qt::red  ;
    QColor color_used_as_soak_partial  = QColor ( 50,  50,  50); // Qt::black;

    for (int row = 0; row < p_tbl->rowCount(); row++)
    {
        // Считывание отмеченного образца
        TObrazecAndExperimentData obrazec = pObrazcy->at (row);
        int id = obrazec.ID;

        // проверка, используется ли образец в результирующей обработке
        bool used_in_result = false;
        for (int i=0; i<ProcessData_Result.UsedExperiments.count(); i++)
        {
            // доп. проверка, что образец действительно используется
            // в расчётев какой-то реальной роли
            TExperimentDataUsedInProcess::TRoleApplied role = ProcessData_Result.UsedExperiments.at(i).RoleApplied;
            if (role == TExperimentDataUsedInProcess::roleNotUsed) continue;
            if (role == TExperimentDataUsedInProcess::roleStub   ) continue;

            // если ID текущего отмеченного в общем списке образца встретился в
            // списке образцов, участвующих в расчёте - значит... он там участвует
            if (ProcessData_Result.UsedExperiments.at(i).Obrazec.ID == id) used_in_result = true ;
        }

        // проверка, используется ли образец (и как) в редактируемой сейчас обработке
        TExperimentDataUsedInProcess::TRoleApplied used_in_temp = TExperimentDataUsedInProcess::roleNotUsed;
        for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
        {
            if (ProcessData_Temp.UsedExperiments.at(i).Obrazec.ID == id) used_in_temp = ProcessData_Temp.UsedExperiments.at(i).RoleApplied;
        }

        // установка значков и цвета строк, показывающих использование образца в расчётах
        QWidget *p_wgt_chk = p_tbl->cellWidget (row, column_chk );
        if (p_wgt_chk)
        {
            QLabel *used_flag_label = qobject_cast <QLabel*> (p_wgt_chk->layout()->itemAt(0)->widget());
            if (used_flag_label)
            {
                used_flag_label->setText   (used_in_result ? "YES" : " - ");
                used_flag_label->setPixmap (used_in_result ? QPixmap(":/PICS/Ok_2.png").scaled(QSize(25,25)) : QPixmap(":/PICS/void_02_m.png").scaled(QSize(25,25)));
            }
        }
        // если сейчас находимся в подрежиме "идёт редактирование расчёта (обработки)", то
        // столбец с признаками использования в готовом расчёте скрывается
        if (ShowResult_MakeProcess_SubMode == submodeShowResult ) p_tbl->showColumn (column_chk);
        else                                                      p_tbl->hideColumn (column_chk);

        QTableWidgetItem *p_item_name = p_tbl->item (row, column_name);
        QColor color = QColor();
        if      (used_in_temp == TExperimentDataUsedInProcess::roleNotUsed     ) color = color_not_used             ;
        else if (used_in_temp == TExperimentDataUsedInProcess::roleSoakAtEnd   ) color = color_used_as_soak_at_end  ;
        else if (used_in_temp == TExperimentDataUsedInProcess::roleSoakAtBegin ) color = color_used_as_soak_at_begin;
        else if (used_in_temp == TExperimentDataUsedInProcess::roleSoakCombined) color = color_used_as_soak_combined;
        else if (used_in_temp == TExperimentDataUsedInProcess::roleSoakPartial ) color = color_used_as_soak_partial ;

        if (ShowResult_MakeProcess_SubMode == submodeShowResult )
        {
            p_item_name->setData (Qt::BackgroundRole, color_not_used);
        }
        else
        {
            p_item_name->setData (Qt::BackgroundRole, color);
        }

    }

    return;
}


/// <!-- ----------------------------------------------------- -->
/// \brief DialogProcessSlump::ShowValOnLabel - отображение числа
///     на текстовом поле окна. Если число имеет значение, оно
///     отобразится как обачно, а если значение пустое (NaN), то
///     вместо него будет выведено "???".
/// \param pLabel - текстовое поле, куда выводится число
/// \param Val - значение числа
/// <!-- ----------------------------------------------------- -->
void DialogProcessSlump :: ShowValOnLabel (QLabel *pLabel, double Val)
{
    if (TVoidValueWork :: HasValue (Val)) pLabel->setText (QString::number (Val));
    else                                  pLabel->setText ("???");
}

/// <!-- ----------------------------------------------------- -->
/// \brief MakeProcess - собственно расчёт (обработка) в зависимости от
///     выбранного метода, а также отрисовка данных производящегося расчёта.
/// <!-- ----------------------------------------------------- -->
void DialogProcessSlump :: MakeProcess ()
{
    // Проверка, что диалог (окно) находится в подсостоянии произведения расчёта
    if (ShowResult_MakeProcess_SubMode != submodeMakeProcess) return;

    // сброс всех текущих данных по расчёту
//  ProcessData_Temp.Clear ();

    // анализ текущего выбранного метода (схемы) расчёта
    // если не выбрано ни одного из доступных методов расчёта, то
    // переводимся в подсостояние просмотра результатов
    // (в смысле, уходим из подсостояния выполнения расчёта)
    if ((ProcessData_Temp.Scheme != scheme_ONE_CURVE) && (ProcessData_Temp.Scheme != scheme_TWO_CURVE      ) &&
        (ProcessData_Temp.Scheme != scheme_COMBINED ) && (ProcessData_Temp.Scheme != scheme_FOUR_FIVE_CURVE)  )
    {
        SetSubMode_ShowResult ();
        return;
    }

    // ----- Расчёт по методу "одной кривой" -----

    if (ProcessData_Temp.Scheme == scheme_ONE_CURVE)
    {
        // предварительно очищаем расчётные значения
        ProcessData_Temp.ClearResValues ();

        // проверка, что есть выбранные образцы
        if (ProcessData_Temp.UsedExperiments.count() > 0)
        {
            // если есть хотя бы один выбранный образец, то обрабатываем его
            // и обновляем отображение

            // выборка точек условной стабилизации (точек границ ступеней
            // нагружения). именно они, в основном, участвуют в дальнейших расчётах
//          MakeProcess_SelectStabilizationPoints (ProcessData_Temp.UsedExperiments.at(0).Obrazec.ExperimentData, ProcessData_Temp.UsedExperiments[0].DataForProc);
            MakeProcess_SelectStabilizationPoints ();

            // расчёт значений параметров на ступенях нагружения
            // - проход по всем точкам стабилизации и расчёт всех необходимых
            //   значений на этих точках и интервалах между ними
//          MakeProcess_CalcValuesInStabilizationPoints (ProcessData_Temp.UsedExperiments[0].DataForProc);
            MakeProcess_CalcValuesInStabilizationPoints ();
        }
        else
        {
            // если выбранных образцов нет, то очищаем отображение
        }

        // расчёт параметра Pset
        MakeProcess_OneCurve_Pset ();

        // расчёт параметра EpsylonSL
        MakeProcess_OneCurve_CalcEpsylonSl ();

        // отображение данных на графике расчёта
        MakeProcess_OneCurve_ShowDiagramm ();

        // заполнение таблицы текущих расчётных данных по ступеням нагружения
        MakeProcess_OneCurve_ShowTable ();

        // показ аременных результирующих данных (отдельных чисел, которые
        // не относятся к таблице)
        MakeProcess_OneCurve_ShowCurrValues ();

        return;
    }

    // ----- Расчёт по методу "двух кривых" -----

    if (ProcessData_Temp.Scheme == scheme_TWO_CURVE)
    {
        // предварительно очищаем расчётные значения
        ProcessData_Temp.ClearResValues ();

        // проверка, что есть выбранные образцы
        if (ProcessData_Temp.UsedExperiments.count() > 0)
        {
            // если есть хотя бы один выбранный образец, то обрабатываем его
            // и обновляем отображение

            // выборка точек условной стабилизации (точек границ ступеней
            // нагружения). именно они, в основном, участвуют в дальнейших расчётах
//          MakeProcess_SelectStabilizationPoints (ProcessData_Temp.UsedExperiments.at(0).Obrazec.ExperimentData, ProcessData_Temp.UsedExperiments[0].DataForProc);
            MakeProcess_SelectStabilizationPoints ();

            // расчёт значений параметров на ступенях нагружения
            // - проход по всем точкам стабилизации и расчёт всех необходимых
            //   значений на этих точках и интервалах между ними
//          MakeProcess_CalcValuesInStabilizationPoints (ProcessData_Temp.UsedExperiments[0].DataForProc);
            MakeProcess_CalcValuesInStabilizationPoints ();
        }
        else
        {
            // если выбранных образцов нет, то очищаем отображение
        }

        // расчёт параметра EpsylonSL
        MakeProcess_TwoCurve_Pset ();

        // расчёт параметра EpsylonSL
        MakeProcess_TwoCurve_CalcEpsylonSl ();

        // расчёт параметра Psl
        MakeProcess_TwoCurve_CalcPsl ();

        // отображение данных на графике расчёта
        MakeProcess_TwoCurve_ShowDiagramm ();

        // заполнение таблицы текущих расчётных данных по ступеням нагружения
        MakeProcess_TwoCurve_ShowTable ();

        // показ аременных результирующих данных (отдельных чисел, которые
        // не относятся к таблице)
        MakeProcess_TwoCurve_ShowCurrValues ();

        return;
    }

    // ----- Расчёт по "комбинированному" методу -----

    if (ProcessData_Temp.Scheme == scheme_COMBINED)
    {
        return;
    }

    // ----- Расчёт по методу "четырёх-пяти кривых" -----

    if (ProcessData_Temp.Scheme == scheme_FOUR_FIVE_CURVE)
    {
        return;
    }

    return;
}

/*------------------------------------------------------------------*/
// дополнительные расчёты для исходных точек
// - проход по всем точкам исходных данных чтобы заполнить возможно
//   недостающие поля (может потребоваться потом для отчётов)
void DialogProcessSlump :: PreProcess_CalcMissingValuesInSrcData (TObrazecAndExperimentData &ioObrazecAndExperimentData)
{
    // разбираемся с высотою образца
/* !!!ATT!!! попытка
    double h_begin_in_cdata = ioObrazecAndExperimentData.BEGIN_SIZE_H * 1000.0;
    // если начальная высота образца (в мм) не задана, то используем высоту из общих данных образца
    ioObrazecAndExperimentData.hN_mm = h_begin_in_cdata;
*/
    double h_0   = ioObrazecAndExperimentData.h0_mm ;
    double h_N   = ioObrazecAndExperimentData.hN_mm ;
    double d_h_e = ioObrazecAndExperimentData.dHe_mm;

    bool h_0_exist = false;

    if ( (!TVoidValueWork::HasValue (h_0)) && (!TVoidValueWork::HasValue (h_N)) )
    {
        // если высота образца не задана ни в каком виде, то она остаётся неизвестной
    }
    else if (TVoidValueWork::HasValue (h_0))
    {
        h_0_exist = true;

        // если значение h_0 уже есть, то оно и остаётся,
        // на параметры h_N и dHe внимания не обращаем
    }
    else if (TVoidValueWork::HasValue (h_N))
    {
        h_0_exist = true;

        // если значение h_0 не задано, то оно первоначально приравнивается h_N,
        // а если задан ещё и dHe, то h_0 = h_N - dHe (см. ГОСТ 23161-2012, п. 8.1)
        h_0 = h_N;
        if (TVoidValueWork::HasValue (d_h_e)) h_0 = h_N - d_h_e;
        // запоминаем новое значение h_0
        ioObrazecAndExperimentData.h0_mm = h_0;
    }

    // нахождение относительных/абсолютных деформаций если что-то из них не указано

    for (int i=0; i<ioObrazecAndExperimentData.ExperimentData.count(); i++)
    {
        double d_h = ioObrazecAndExperimentData.ExperimentData[i].dH_mm;
        double eps = ioObrazecAndExperimentData.ExperimentData[i].epsylon_d_ed;
        double r   = ioObrazecAndExperimentData.ExperimentData[i].r_mm;

        if (!TVoidValueWork::HasValue (r)) r = 0.0; // если поправка на упругую деформацию r не задана, то считаем её равной 0

        if      ( (!TVoidValueWork::HasValue (d_h)) && (!TVoidValueWork::HasValue (eps)) ); // если никаких данных нет, то что тут сделаешь
        else if ( ( TVoidValueWork::HasValue (d_h)) && ( TVoidValueWork::HasValue (eps)) ); // если все данные есть, то всё уже сделано до нас
        else if ((!h_0_exist) && (h_0 > 0.0))                                             ; // если неизвестная высота образца, то пересчитать не выйдет
        else if (TVoidValueWork::HasValue (eps))                                            // если известно только epsylon - рассчитываем d_h
        {
            ioObrazecAndExperimentData.ExperimentData[i].dH_mm = eps * h_0 + r;
        }
        else if (TVoidValueWork::HasValue (d_h))                                            // если известно только d_h - рассчитываем epsylon
        {
            ioObrazecAndExperimentData.ExperimentData[i].epsylon_d_ed = (d_h - r) / h_0;
        }
    }

    // контроль наличия необходимых общих параметров образца,
    // если они не указаны, то значения берутся из монолита

    // ## находится величина начального коэффициента пористости e0.
    //    Сначала пробуем взять это значение из данных конкретного
    //    образца, но если их нет, то берём значение из данных всей
    //    пробы целиком
    double e_0 = ioObrazecAndExperimentData.e0_d_ed;    // начальный коэффициент пористости
    if ((!TVoidValueWork::HasValue (e_0)) || (e_0 <= 0.0))
    {
        e_0 = pMonolithData->PORIST_E;
        ioObrazecAndExperimentData.e0_d_ed = e_0;
    }

    // ## расчёт коэффициента пористости

    for (int i=0; i<ioObrazecAndExperimentData.ExperimentData.count(); i++)
    {
        double e   = TVoidValueWork::GetValue ();    // первоначально задаём пустое значение
        double eps = ioObrazecAndExperimentData.ExperimentData[i].epsylon_d_ed;

        if ( (TVoidValueWork::HasValue (e_0)) && (TVoidValueWork::HasValue(eps)) )
        {
            e = e_0 - eps * (1 + e_0);    // формула 5.31 из ГОСТ 12248-2010
        }
        ioObrazecAndExperimentData.ExperimentData[i].e_d_ed = e;
    }

    // ## находится величина коэффициента Beta учитывающего отсутствие поперечного расширения
    //    грунта в компрессионном приборе
    //    Первоначально берётся значение Beta, указанное для образца при импорте данных эксперимента.
    //    Если оно отсутствует, то проверяется наличие для пробы рассчитанного значения коэффициента
    //    Пуассона (по данным трёхосного сжатия). Если такое значение есть, через него рассчитывается
    //    коэффициент Beta.
    //    Иначе используется значение 0, вместо которого пользователь позднее введёт число вручную.
    double beta = ioObrazecAndExperimentData.beta;  // значение Beta, указанное для образца при импорте данных эксперимента
#ifdef __DELETED_FRAGMENT__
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
#endif /*__DELETED_FRAGMENT__*/
    ioObrazecAndExperimentData.beta = beta;

    // определение заданного давления в эксперименте по давлению в крайней точке данных
    ioObrazecAndExperimentData.Pset_kPa = ioObrazecAndExperimentData.ExperimentData.last().P_kPa;
}

/*------------------------------------------------------------------*/
/// Нахождение в исходных данных эксперимента точек, соответствующих
/// условной стабилизации деформации (это точки границ ступеней
/// нагружения). Эти данные заносятся в отдельный массив точек для
/// дальнейшей обработки
//void DialogProcessSlump :: MakeProcess_SelectStabilizationPoints (QList <TExperimentOnePointData> inExperimentData, QList <TExperimentOnePointData> &ioSelectedData)
void DialogProcessSlump :: MakeProcess_SelectStabilizationPoints ()
{
    // цикл по всем образцам (экспериментам), выбранным для участия в расчёте
    for (int obr_idx=0; obr_idx<ProcessData_Temp.UsedExperiments.count(); obr_idx++)
    {

        SelectStabilizationPoints_ForUsedExperiment (ProcessData_Temp.UsedExperiments[obr_idx]);

#ifdef __DELETED_FRAGMENT__
        !!!ATT!!! когда убедимся, что функция SelectStabilizationPoints_ForUsedExperiment
                  работает правильно, этот фрагмент можно будет удалить

        // первоначальная очистка массива данных по интервалам
        ProcessData_Temp.UsedExperiments[obr_idx].DataForProc.clear ();

        TOneIntervalData one_interval_data;
        QList <TExperimentOnePointData> *p_src_points = &ProcessData_Temp.UsedExperiments[obr_idx].Obrazec.ExperimentData;
        int src_points_count = p_src_points->count ();

        // если массив исходных данных эксперимента пуст, то оставляем
        // массив интервалов этого эксперимента пустым и переходим к
        // следующему эксперименту (образцу)
        if  (src_points_count <= 0) continue;

        int step_curr = 0;
        int step_next = 0;

        // проход по всем точкам эксперимента и внесение в данные для обработки
        for (int i=0; i<src_points_count; i++)
        {
            // для обработки нужны не все точки данных эксперимента, а
            // только точки на границах ступеней нагружения (шагов).
            // Ну и ещё начало и завершение эксперимента
            bool store_point = false;
            if (i >= (src_points_count-1)) store_point = true ;
            else
            {
                step_curr = p_src_points->at(i  ).StepNo;
                step_next = p_src_points->at(i+1).StepNo;
                if (step_next != step_curr) store_point = true ;
            }
            if (!store_point) continue;

            // собственно запись данных для обработки
            if (ProcessData_Temp.UsedExperiments[obr_idx].DataForProc.count() == 0) // для первого интервала
            {
//              one_interval_data.Begin.SetAsBeginDataPoint ();
                one_interval_data.Begin = p_src_points->at(0);
            }
            else
            {
                one_interval_data.Begin = ProcessData_Temp.UsedExperiments[obr_idx].DataForProc.last().End;
            }
            one_interval_data.End = p_src_points->at(i);

            one_interval_data.StepNo = step_curr;

            ProcessData_Temp.UsedExperiments[obr_idx].DataForProc.append (one_interval_data);

        } // завешение цикла по всем точкам эксперимента текущего образца
#endif /*__DELETED_FRAGMENT__*/

    } // завешение цикла по всем образцам (экспериментам), выбранным для участия в расчёте

    return;
}
void DialogProcessSlump :: SelectStabilizationPoints_ForUsedExperiment (TExperimentDataUsedInProcess &ioUsedObrazecData)
{

    // первоначальная очистка массива данных по интервалам
    ioUsedObrazecData.DataForProc.clear ();

    TOneIntervalData one_interval_data;
    QList <TExperimentOnePointData> *p_src_points = &ioUsedObrazecData.Obrazec.ExperimentData;
    int src_points_count = p_src_points->count ();

    // если массив исходных данных эксперимента пуст, то оставляем
    // массив интервалов этого эксперимента пустым и переходим к
    // следующему эксперименту (образцу)
    if  (src_points_count <= 0) return;

    int step_curr = 0;
    int step_next = 0;

    // проход по всем точкам эксперимента и внесение в данные для обработки
    for (int i=0; i<src_points_count; i++)
    {
        // для обработки нужны не все точки данных эксперимента, а
        // только точки на границах ступеней нагружения (шагов).
        // Ну и ещё начало и завершение эксперимента
        bool store_point = false;
        if (i >= (src_points_count-1)) store_point = true ;
        else
        {
            step_curr = p_src_points->at(i  ).StepNo;
            step_next = p_src_points->at(i+1).StepNo;
            if (step_next != step_curr) store_point = true ;
        }
        if (!store_point) continue;

        // собственно запись данных для обработки
        if (ioUsedObrazecData.DataForProc.count() == 0) // для первого интервала
        {
            one_interval_data.Begin.SetAsBeginDataPoint ();
            one_interval_data.Begin = p_src_points->at(0);
        }
        else
        {
            one_interval_data.Begin = ioUsedObrazecData.DataForProc.last().End;
        }
        one_interval_data.End = p_src_points->at(i);

        one_interval_data.StepNo = step_curr;

        ioUsedObrazecData.DataForProc.append (one_interval_data);

    } // завешение цикла по всем точкам эксперимента текущего образца

}
/*------------------------------------------------------------------*/
// расчёт значений параметров на ступенях нагружения
// - проход по всем точкам стабилизации и расчёт всех необходимых
//   значений на этих точках и интервалах между ними
//void DialogProcessSlump :: MakeProcess_CalcValuesInStabilizationPoints (TObrazecAndExperimentData ioObrazecAndExperimentData)    //QList <spcExpType_SLUMP::TExperimentOnePointData> &ioSelectedData  );
//void DialogProcessSlump :: MakeProcess_CalcValuesInStabilizationPoints (spcExpType_SLUMP::TExperimentDataUsedInProcess &ioUsedExperiment)
void DialogProcessSlump :: MakeProcess_CalcValuesInStabilizationPoints ()
{
    /// \details
    /// вообще для интервалов и их границ (границ ступеней нагружения) желательно найти значения следующих параметров:
    /// - No      номер шага (интервала, ступени нагружения)
    /// - State   текстовое описание ступени (например, "идёт замачивание")
    /// - p i-1   давление в начале интервала
    /// - p i     давление в завершении интервала
    /// - dH i-1  абс. деформация в начале интервала
    /// - dH i    абс. деформация в завершении интервала
    /// - eps i-1 отн. деформация в начале интервала
    /// - eps i   отн. деформация в завершении интервала
    /// - e i-1   коэффициент пористости в начале интервала
    /// - e i     коэффициент пористости в завершении интервала
    /// - Eoed i  одометрический модуль деформации на интервале
    /// - Ek   i  компрессионный модуль деформации на интервале
    /// - m0   i  коэффициент сжимаемости
    /// <br />
    /// Значения, вычисляемые для начала и завершении интервала,
    /// находятся заранее, ещё при выборе образца для обработки
    /// (см. функцию PreProcess_CalcMissingValuesInSrcData).
    /// Там находятся значения для каждой точки данных. После
    /// того, как из общего количества будут выбраны только
    /// точки границ интервалов
    /// (см. функцию MakeProcess_SelectStabilizationPoints), то
    /// соответствующие значения автоматически попадут в эту
    /// выборку.
    /// Остальные парметры, относящиеся к интервалу в целом,
    /// рассчитываются здесь

    // цикл по всем образцам (экспериментам), выбранным для участия в расчёте
    for (int obr_idx=0; obr_idx<ProcessData_Temp.UsedExperiments.count(); obr_idx++)
    {

        CalcValuesInStabilizationPoints_ForUsedExperiment (ProcessData_Temp.UsedExperiments[obr_idx]);

#ifdef __DELETED_FRAGMENT__
        !!!ATT!!! когда убедимся, что функция CalcValuesInStabilizationPoints_ForUsedExperiment
                  работает правильно, этот фрагмент можно будет удалить

        double beta = ProcessData_Temp.UsedExperiments.at(obr_idx).Obrazec.beta;

        // цикл по интервалам текущего образца
        for (int i=0; i<ProcessData_Temp.UsedExperiments.at(obr_idx).DataForProc.count(); i++)
        {
            TExperimentOnePointData point_begin = ProcessData_Temp.UsedExperiments.at(obr_idx).DataForProc.at(i).Begin;
            TExperimentOnePointData point_end   = ProcessData_Temp.UsedExperiments.at(obr_idx).DataForProc.at(i).End  ;

            double e_oed = TVoidValueWork::GetValue ();
            double e_k   = TVoidValueWork::GetValue ();
            double m_0   = TVoidValueWork::GetValue ();

            if (i >= 1)    // если уже более одной точки данных было добавлено, то можно рассчитать Eoed, Ek и m0
            {
                double delta_pressure = point_end.P_kPa        - point_begin.P_kPa       ;
                double delta_epsylon  = point_end.epsylon_d_ed - point_begin.epsylon_d_ed;
                double delta_porist   = point_end.e_d_ed       - point_begin.e_d_ed      ;
                if ((TVoidValueWork::HasValue (delta_pressure)) && (TVoidValueWork::HasValue(delta_porist)) && (delta_pressure > 1.0e-7))
                {
                    m_0 = -delta_porist / delta_pressure;
                }
                if ((TVoidValueWork::HasValue (delta_pressure)) && (TVoidValueWork::HasValue(delta_epsylon)) && (delta_epsylon > 1.0e-7))
                {
                    e_oed = delta_pressure / delta_epsylon;
                }
                if ((TVoidValueWork::HasValue (e_oed)) && (TVoidValueWork::HasValue(beta)))
                {
                    e_k = e_oed * beta;
                }
            }

            ProcessData_Temp.UsedExperiments[obr_idx].DataForProc[i].Eoed_kPa = e_oed;
            ProcessData_Temp.UsedExperiments[obr_idx].DataForProc[i].Ek_kPa   = e_k  ;
            ProcessData_Temp.UsedExperiments[obr_idx].DataForProc[i].m0_d_ed  = m_0  ;

        } // завершение цикла по точкам границ интервалов
#endif /*__DELETED_FRAGMENT__*/

    } // завершение цикла по выбранным образцам

    return;
}

void DialogProcessSlump :: CalcValuesInStabilizationPoints_ForUsedExperiment (spcExpType_SLUMP::TExperimentDataUsedInProcess &ioUsedObrazecData)
{
    /// \details
    /// вообще для интервалов и их границ (границ ступеней нагружения) желательно найти значения следующих параметров:
    /// - No      номер шага (интервала, ступени нагружения)
    /// - State   текстовое описание ступени (например, "идёт замачивание")
    /// - p i-1   давление в начале интервала
    /// - p i     давление в завершении интервала
    /// - dH i-1  абс. деформация в начале интервала
    /// - dH i    абс. деформация в завершении интервала
    /// - eps i-1 отн. деформация в начале интервала
    /// - eps i   отн. деформация в завершении интервала
    /// - e i-1   коэффициент пористости в начале интервала
    /// - e i     коэффициент пористости в завершении интервала
    /// - Eoed i  одометрический модуль деформации на интервале
    /// - Ek   i  компрессионный модуль деформации на интервале
    /// - m0   i  коэффициент сжимаемости
    /// <br />
    /// Значения, вычисляемые для начала и завершении интервала,
    /// находятся заранее, ещё при выборе образца для обработки
    /// (см. функцию PreProcess_CalcMissingValuesInSrcData).
    /// Там находятся значения для каждой точки данных. После
    /// того, как из общего количества будут выбраны только
    /// точки границ интервалов
    /// (см. функцию MakeProcess_SelectStabilizationPoints), то
    /// соответствующие значения автоматически попадут в эту
    /// выборку.
    /// Остальные парметры, относящиеся к интервалу в целом,
    /// рассчитываются здесь

    double beta = ioUsedObrazecData.Obrazec.beta;

    // цикл по интервалам текущего образца
    for (int i=0; i<ioUsedObrazecData.DataForProc.count(); i++)
    {
        TExperimentOnePointData point_begin = ioUsedObrazecData.DataForProc.at(i).Begin;
        TExperimentOnePointData point_end   = ioUsedObrazecData.DataForProc.at(i).End  ;

        double e_oed = TVoidValueWork::GetValue ();
        double e_k   = TVoidValueWork::GetValue ();
        double m_0   = TVoidValueWork::GetValue ();

        if (i >= 1)    // если уже более одной точки данных было добавлено, то можно рассчитать Eoed, Ek и m0
        {
            double delta_pressure = point_end.P_kPa        - point_begin.P_kPa       ;
            double delta_epsylon  = point_end.epsylon_d_ed - point_begin.epsylon_d_ed;
            double delta_porist   = point_end.e_d_ed       - point_begin.e_d_ed      ;
            if ((TVoidValueWork::HasValue (delta_pressure)) && (TVoidValueWork::HasValue(delta_porist)) && (delta_pressure > 1.0e-7))
            {
                m_0 = -delta_porist / delta_pressure;
            }
            if ((TVoidValueWork::HasValue (delta_pressure)) && (TVoidValueWork::HasValue(delta_epsylon)) && (delta_epsylon > 1.0e-7))
            {
                e_oed = delta_pressure / delta_epsylon;
            }
            if ((TVoidValueWork::HasValue (e_oed)) && (TVoidValueWork::HasValue(beta)))
            {
                e_k = e_oed * beta;
            }
        }

        ioUsedObrazecData.DataForProc[i].Eoed_kPa = e_oed;
        ioUsedObrazecData.DataForProc[i].Ek_kPa   = e_k  ;
        ioUsedObrazecData.DataForProc[i].m0_d_ed  = m_0  ;

    } // завершение цикла по точкам границ интервалов

    return;
}

/*------------------------------------------------------------------*/
// нахождение параметра Pзаданное (Pз, оно же Pset)
void DialogProcessSlump :: MakeProcess_OneCurve_Pset ()
{
//  TVoidValueWork::SetNoValue (ProcessData_Temp.Pset_kPa); расчётные данные теперь очищаются перед расчётами вызовом ClearResValues

    // проверка того, что выбран образец для расчёта
    if (ProcessData_Temp.UsedExperiments.count() <= 0) return;

    int obrazec_idx = 0; // для расчёта "по одной кривой" берём только 1-ый (по-хорошему - единственный) используемый образец
    if (ProcessData_Temp.UsedExperiments.at(obrazec_idx).RoleApplied == TExperimentDataUsedInProcess::roleNotUsed) return;
    if (ProcessData_Temp.UsedExperiments.at(obrazec_idx).RoleApplied == TExperimentDataUsedInProcess::roleStub   ) return;

    ProcessData_Temp.Pset_kPa = ProcessData_Temp.UsedExperiments.at(obrazec_idx).Obrazec.Pset_kPa;
}

/*------------------------------------------------------------------*/
// нахождение параметра Pзаданное (Pз, оно же Pset)
void DialogProcessSlump :: MakeProcess_TwoCurve_Pset ()
{
//  TVoidValueWork::SetNoValue (ProcessData_Temp.Pset_kPa); расчётные данные теперь очищаются перед расчётами вызовом ClearResValues

    // проверка того, что выбран образец для расчёта
    if (ProcessData_Temp.UsedExperiments.count() <= 0) return;

    // !!!ATT!!! так как при расчёте по двум кривым используется
    //           больше одного эксперимента (образца), и у 
    //           каждого из них можеи быть своё значение Pзаданное,
    //           возникает вопрос, какое из них выбрать для показа.
    //           Сейчас принято такое правило: так как для расчёта
    //           Pзаданное имеет значение только при замачивании в
    //           конце, то берём значение, соответствующее эксперименту
    //           с замачиванием в конце нагружения.
    //           Если, вдруг, такого нет, то берём первый попавшийся.
    for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
    {
        if (ProcessData_Temp.UsedExperiments.at(i).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtEnd)
        {
            ProcessData_Temp.Pset_kPa = ProcessData_Temp.UsedExperiments.at(i).Obrazec.Pset_kPa;
            break;
        }
    }

    return;
}

/*------------------------------------------------------------------*/
void DialogProcessSlump :: MakeProcess_CalcEpsylonSl_ForSoakAtEnd (int inUsedExperimentIdx)
{

    SoakAtEnd_CalcEpsylonSl_ForProcess (ProcessData_Temp, inUsedExperimentIdx);

#ifdef __DELETED_FRAGMENT__

!!!ATT!!! Заменено на вызов SoakAtEnd_CalcEpsylonSl_ForProcess (ProcessData_Temp, inUsedExperimentIdx)
          если всё будет работать правильно, то этот фрагмент можно будет убрать
          17.02.2022

/* расчётные данные теперь очищаются перед расчётами вызовом ClearResValues
    // первоначальная очистка расчётных значений
//  TVoidValueWork::SetNoValue (ProcessData_Temp.Pset_kPa      );    // Этот параметр рассчитывается в MakeProcess_OneCurve_Pset
    TVoidValueWork::SetNoValue (ProcessData_Temp.EpsylonSl_d_ed);
    TVoidValueWork::SetNoValue (ProcessData_Temp.deltaHsl_mm   );
    TVoidValueWork::SetNoValue (ProcessData_Temp.EpsylonSW_d_ed);
    TVoidValueWork::SetNoValue (ProcessData_Temp.H0_mm         );
    TVoidValueWork::SetNoValue (ProcessData_Temp.Wsl_d_ed      );
    TVoidValueWork::SetNoValue (ProcessData_Temp.Psl_kPa       );
    ProcessData_Temp.EpsylonSl_P.clear ();
*/
    // проверка того, что d списке используемых экспериментов есть элемент с таким номером
    if (inUsedExperimentIdx < 0) return;
    if (inUsedExperimentIdx >= ProcessData_Temp.UsedExperiments.count()) return;

    // расчёт

    // h0 — высота образца грунта с природной влажностью при природном давлении (на глубине отбора образца)
    //      см. ГОСТ 23161-2012, п. 8.1
    ProcessData_Temp.H0_mm = ProcessData_Temp.UsedExperiments.at(inUsedExperimentIdx).Obrazec.h0_mm;

    // Δhsl — дополнительное сжатие (просадка) грунта в результате замачивания.
    //        Для схемы с замачиванием в конце ("по одной кривой"), рассчитывается
    //        как разница абсолютных деформаций на последней ступени
    //      см. ГОСТ 23161-2012, п. 8.2
    double delta_h_at_begin_of_last_interval = ProcessData_Temp.UsedExperiments[inUsedExperimentIdx].DataForProc.last().Begin.dH_mm;
    double delta_h_at_end_of_last_interval   = ProcessData_Temp.UsedExperiments[inUsedExperimentIdx].DataForProc.last().End  .dH_mm;
    double delta_h_at_last_interval          = delta_h_at_end_of_last_interval - delta_h_at_begin_of_last_interval;
    ProcessData_Temp.deltaHsl_mm = delta_h_at_last_interval;

    // epsylon sl - Относительную просадочность грунта εsl при заданном давлении рЗ
    //      см. ГОСТ 23161-2012, п. 8.3
    if (ProcessData_Temp.H0_mm < 1.0e-7) return;
    ProcessData_Temp.EpsylonSl_d_ed = ProcessData_Temp.deltaHsl_mm / ProcessData_Temp.H0_mm;

#endif /*__DELETED_FRAGMENT__*/

    return;
}
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SoakAtEnd_CalcEpsylonSl_ForProcess (spcExpType_SLUMP::TProcessData_Slump &ioProcessData, int inUsedExperimentIdx)
{
/* расчётные данные теперь очищаются перед расчётами вызовом ClearResValues
    // первоначальная очистка расчётных значений
//  TVoidValueWork::SetNoValue (ioProcessData.Pset_kPa      );    // Этот параметр рассчитывается в MakeProcess_OneCurve_Pset
    TVoidValueWork::SetNoValue (ioProcessData.EpsylonSl_d_ed);
    TVoidValueWork::SetNoValue (ioProcessData.deltaHsl_mm   );
    TVoidValueWork::SetNoValue (ioProcessData.EpsylonSW_d_ed);
    TVoidValueWork::SetNoValue (ioProcessData.H0_mm         );
    TVoidValueWork::SetNoValue (ioProcessData.Wsl_d_ed      );
    TVoidValueWork::SetNoValue (ioProcessData.Psl_kPa       );
    ioProcessData.EpsylonSl_P.clear ();
*/
    // проверка того, что d списке используемых экспериментов есть элемент с таким номером
    if (inUsedExperimentIdx < 0) return;
    if (inUsedExperimentIdx >= ioProcessData.UsedExperiments.count()) return;

    // расчёт

    // h0 — высота образца грунта с природной влажностью при природном давлении (на глубине отбора образца)
    //      см. ГОСТ 23161-2012, п. 8.1
    ioProcessData.SoakAtEnd_H0_mm = ioProcessData.UsedExperiments.at(inUsedExperimentIdx).Obrazec.h0_mm;

    // Δhsl — дополнительное сжатие (просадка) грунта в результате замачивания.
    //        Для схемы с замачиванием в конце ("по одной кривой"), рассчитывается
    //        как разница абсолютных деформаций на последней ступени
    //      см. ГОСТ 23161-2012, п. 8.2
    double delta_h_at_begin_of_last_interval = ioProcessData.UsedExperiments[inUsedExperimentIdx].DataForProc.last().Begin.dH_mm;
    double delta_h_at_end_of_last_interval   = ioProcessData.UsedExperiments[inUsedExperimentIdx].DataForProc.last().End  .dH_mm;
    double delta_h_at_last_interval          = delta_h_at_end_of_last_interval - delta_h_at_begin_of_last_interval;
    ioProcessData.SoakAtEnd_deltaHsl_mm = delta_h_at_last_interval;

    // epsylon sl - Относительную просадочность грунта εsl при заданном давлении рЗ
    //      см. ГОСТ 23161-2012, п. 8.3
    if (ioProcessData.SoakAtEnd_H0_mm < 1.0e-7) return;
    ioProcessData.EpsylonSl_d_ed = ioProcessData.SoakAtEnd_deltaHsl_mm / ioProcessData.SoakAtEnd_H0_mm;

    return;
}

/*------------------------------------------------------------------*/
// расчёт параметра EpsylonSL
void DialogProcessSlump :: MakeProcess_OneCurve_CalcEpsylonSl ()
{
    // для расчёта по схеме "одной кривой" используется только один
    // эксперимент, поэтому он всегда будет первым в списке используемых
    // (то есть, его индекс в списке равен нулю)
    int soak_at_end_experiment_idx = 0;

    if (soak_at_end_experiment_idx < ProcessData_Temp.UsedExperiments.count())
    {
        if (ProcessData_Temp.UsedExperiments.at(soak_at_end_experiment_idx).RoleApplied == TExperimentDataUsedInProcess::roleNotUsed) return;
        if (ProcessData_Temp.UsedExperiments.at(soak_at_end_experiment_idx).RoleApplied == TExperimentDataUsedInProcess::roleStub   ) return;
    }
    MakeProcess_CalcEpsylonSl_ForSoakAtEnd (soak_at_end_experiment_idx);

    return;
}

/*------------------------------------------------------------------*/
// вспомогательная функция для сортировки точек графика EpsylonSL по P
static bool EpsylonSlPointsCompareByP (const TProcessData_Slump::TEpsylonSL_P_OnePoint &first, const TProcessData_Slump::TEpsylonSL_P_OnePoint & second)
{
    if (first.P_kPa < second.P_kPa) return true ;
    else                            return false;
}
/*------------------------------------------------------------------*/
// расчёт параметра EpsylonSL
void DialogProcessSlump :: MakeProcess_TwoCurve_CalcEpsylonSl ()
{
    TwoCurve_CalcEpsylonSl_ForProcess (ProcessData_Temp);

#ifdef __DELETED_FRAGMENT__

!!!ATT!!! Заменено на вызов TwoCurve_CalcEpsylonSl_ForProcess (ProcessData_Temp)
          если всё будет работать правильно, то этот фрагмент можно будет убрать
          17.02.2022

    int soak_at_end_experiment_idx   = -1;
    int soak_at_begin_experiment_idx = -1;

    // проверка того, что выбрано достаточно образцов (экспериментов) для расчёта
    // (для метода "двух кривых" это один образец с водонасыщением в конце
    // нагружения и олин образец с замачиванием перед нагружением
    if (ProcessData_Temp.UsedExperiments.count() < 2) return;
    for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
    {
        TExperimentDataUsedInProcess::TRoleApplied role = ProcessData_Temp.UsedExperiments.at(i).RoleApplied;
        if ((soak_at_end_experiment_idx   < 0) && (role == TExperimentDataUsedInProcess::roleSoakAtEnd  )) soak_at_end_experiment_idx   = i;
        if ((soak_at_begin_experiment_idx < 0) && (role == TExperimentDataUsedInProcess::roleSoakAtBegin)) soak_at_begin_experiment_idx = i;
    }
    if (soak_at_end_experiment_idx   < 0) return;
    if (soak_at_begin_experiment_idx < 0) return;

    // расчёт одного значения EpsylonSL по эксперименту с замачиванием в
    // конце нагружения (как для схемы "одной кривой")
    MakeProcess_CalcEpsylonSl_ForSoakAtEnd (soak_at_end_experiment_idx);

    // расчёт зависимости EpsylonSL от P
    // Согласно GOST_23161-2012, 8.3, Значения относительной просадочности εsl
    // для различных давлений при испытаниях по схеме «двух кривых» надлежит
    // определять как
    // разность значений относительного сжатия образцов в водонасыщенном состоянии εw и
    // природной влажности εe
    // или разности ординат соответствующих кривых графика ε = f(p).
    // По значениям εsl следует строить график зависимости относительной просадочности от давления εsl = f(p)
    // Чтобы построить график нам нужно несколько точек.
    // Сколько?
    // Ну хорошо бы их было бы не меньше, чнм в данных эксперимента.
    // Имеются в виду только точки стабилизации, то есть, те, которые
    // участвуют в различных расчётах.
    // Экспериментов у нас несколько.
    // Тогда - не меньше чем в эксперименте с наибольшим числом
    // точек. Сейчас принята такая логика: берутся все точки всех экспериментов
    // и для каждой из них находится εsl.

    // Для получения такого списка:
    // - Поочерёдно добавляем точки всех используемых экспериментов в один список (только параметр P)
    // - Сортируем их по значению давления
    // - Для каждой точки вычисляем εsl

    //   первоначальная очистка массива точек
    ProcessData_Temp.EpsylonSl_P.clear ();
    //   поочерёдное добавление точек по всем используемым экспериментам
    for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
    {
        TProcessData_Slump::TEpsylonSL_P_OnePoint point;
        TVoidValueWork::SetNoValue (point.P_kPa         );
        TVoidValueWork::SetNoValue (point.EpsylonE_d_ed );
        TVoidValueWork::SetNoValue (point.EpsylonW_d_ed );
        TVoidValueWork::SetNoValue (point.EpsylonSl_d_ed);

        bool is_soak_at_begin = (ProcessData_Temp.UsedExperiments.at(i).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtBegin);
        bool is_soak_at_end   = (ProcessData_Temp.UsedExperiments.at(i).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtEnd  );

        int intervals_count = ProcessData_Temp.UsedExperiments.at(i).DataForProc.count();
        if (intervals_count <= 0) continue;

        // для первого интервала добавляем и начальную точку
        point.P_kPa = ProcessData_Temp.UsedExperiments.at(i).DataForProc.at(0).Begin.P_kPa;
        if (is_soak_at_begin) point.EpsylonW_d_ed = ProcessData_Temp.UsedExperiments.at(i).DataForProc.at(0).Begin.epsylon_d_ed;
        if (is_soak_at_end  ) point.EpsylonE_d_ed = ProcessData_Temp.UsedExperiments.at(i).DataForProc.at(0).Begin.epsylon_d_ed;
        ProcessData_Temp.EpsylonSl_P.append (point);
//      qDebug () << "эксп " << i << ",\tточка " << 0 << ",\tP=" << ProcessData_Temp.EpsylonSl_P.last().P_kPa;

        for (int j=0; j<intervals_count; j++)
        {
            // для всех интервалов лобавляем конечные точки
            point.P_kPa = ProcessData_Temp.UsedExperiments.at(i).DataForProc.at(j).End.P_kPa;
            if (is_soak_at_begin) point.EpsylonW_d_ed = ProcessData_Temp.UsedExperiments.at(i).DataForProc.at(j).End.epsylon_d_ed;
            if (is_soak_at_end  ) point.EpsylonE_d_ed = ProcessData_Temp.UsedExperiments.at(i).DataForProc.at(j).End.epsylon_d_ed;
            ProcessData_Temp.EpsylonSl_P.append (point);
//          qDebug () << "эксп " << i << ",\tточка " << j << ",\tP=" << ProcessData_Temp.EpsylonSl_P.last().P_kPa;
        }
    }
    //   здесь данные сортируются
    int points_count = ProcessData_Temp.EpsylonSl_P.count();
//  qDebug () << "общие данные до сортировки:";
//  for (int i=0; i<points_count; i++) qDebug () << "i=" << i << ",\tP=" << ProcessData_Temp.EpsylonSl_P.at(i).P_kPa;
    std::sort (ProcessData_Temp.EpsylonSl_P.begin(), ProcessData_Temp.EpsylonSl_P.end(), EpsylonSlPointsCompareByP);
//  qDebug () << "общие данные после сортировки";
//  for (int i=0; i<points_count; i++) qDebug () << "i=" << i << ",\tP=" << ProcessData_Temp.EpsylonSl_P.at(i).P_kPa;

    //   а тут для каждой точки вычисляется значение EpsylonSL
    //     подготовка для вызова функций линейной интерполяции, чтобы находить значения eps для любого p
    //         eps_w
    TMathMethods math_for_eps_w;
    int arr_size_w = ProcessData_Temp.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.count()+1;
    double *arr_p_w   = new double [arr_size_w];
    double *arr_eps_w = new double [arr_size_w];
    arr_p_w   [0] = ProcessData_Temp.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.at(0).Begin.P_kPa;
    arr_eps_w [0] = ProcessData_Temp.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.at(0).Begin.epsylon_d_ed;
    for (int i=1; i<arr_size_w; i++)
    {
        arr_p_w   [i] = ProcessData_Temp.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.at(i-1).End.P_kPa;
        arr_eps_w [i] = ProcessData_Temp.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.at(i-1).End.epsylon_d_ed;
    }
    math_for_eps_w.SetDataPointArray (arr_p_w, arr_eps_w, arr_size_w);
    //         eps_e
    TMathMethods math_for_eps_e;
    int arr_size_e = ProcessData_Temp.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.count()+1;
    double *arr_p_e   = new double [arr_size_e];
    double *arr_eps_e = new double [arr_size_e];
    arr_p_e   [0] = ProcessData_Temp.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.at(0).Begin.P_kPa;
    arr_eps_e [0] = ProcessData_Temp.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.at(0).Begin.epsylon_d_ed;
    for (int i=1; i<arr_size_e; i++)
    {
        arr_p_e   [i] = ProcessData_Temp.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.at(i-1).End.P_kPa;
        arr_eps_e [i] = ProcessData_Temp.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.at(i-1).End.epsylon_d_ed;
    }
    math_for_eps_e.SetDataPointArray (arr_p_e, arr_eps_e, arr_size_e);
    //   собственно нахождение eps в точках и заполнение данных
    for (int i=0; i<points_count; i++)
    {
        double p = ProcessData_Temp.EpsylonSl_P.at(i).P_kPa;
        double eps_w, eps_e;
        // нахождение значения eps -
        // сначала пробуем взять готовое значение, если там данных не оказалось, берём интерполированное значение
        eps_w = ProcessData_Temp.EpsylonSl_P.at(i).EpsylonW_d_ed;
        if (!TVoidValueWork::HasValue(eps_w)) eps_w = math_for_eps_w.LinInt_CalcFunction (p);
        eps_e = ProcessData_Temp.EpsylonSl_P.at(i).EpsylonE_d_ed;
        if (!TVoidValueWork::HasValue(eps_e)) eps_e = math_for_eps_e.LinInt_CalcFunction (p);
        // расчёт EpsylonSL как разницы eps_w и eps_e (см. ГОСТ 23161-2012, п. 8.3
        double eps_sl = eps_w - eps_e;
        // занесение значений в расчётные данные
        ProcessData_Temp.EpsylonSl_P[i].EpsylonSl_d_ed = eps_sl;
        ProcessData_Temp.EpsylonSl_P[i].EpsylonW_d_ed  = eps_w ;
        ProcessData_Temp.EpsylonSl_P[i].EpsylonE_d_ed  = eps_e ;
    }

    delete [] arr_p_w  ;
    delete [] arr_eps_w;
    delete [] arr_p_e  ;
    delete [] arr_eps_e;

#endif /*__DELETED_FRAGMENT__*/

    return;
}
/*------------------------------------------------------------------*/
void DialogProcessSlump :: TwoCurve_CalcEpsylonSl_ForProcess (spcExpType_SLUMP::TProcessData_Slump &ioProcessData)
{
    int soak_at_end_experiment_idx   = -1;
    int soak_at_begin_experiment_idx = -1;

    // проверка того, что выбрано достаточно образцов (экспериментов) для расчёта
    // (для метода "двух кривых" это один образец с водонасыщением в конце
    // нагружения и олин образец с замачиванием перед нагружением
    if (ioProcessData.UsedExperiments.count() < 2) return;
    for (int i=0; i<ioProcessData.UsedExperiments.count(); i++)
    {
        TExperimentDataUsedInProcess::TRoleApplied role = ioProcessData.UsedExperiments.at(i).RoleApplied;
        if ((soak_at_end_experiment_idx   < 0) && (role == TExperimentDataUsedInProcess::roleSoakAtEnd  )) soak_at_end_experiment_idx   = i;
        if ((soak_at_begin_experiment_idx < 0) && (role == TExperimentDataUsedInProcess::roleSoakAtBegin)) soak_at_begin_experiment_idx = i;
    }
    if (soak_at_end_experiment_idx   < 0) return;
    if (soak_at_begin_experiment_idx < 0) return;

    // расчёт одного значения EpsylonSL по эксперименту с замачиванием в
    // конце нагружения (как для схемы "одной кривой")
    SoakAtEnd_CalcEpsylonSl_ForProcess (ioProcessData, soak_at_end_experiment_idx);

    // расчёт зависимости EpsylonSL от P
    // Согласно GOST_23161-2012, 8.3, Значения относительной просадочности εsl
    // для различных давлений при испытаниях по схеме «двух кривых» надлежит
    // определять как
    // разность значений относительного сжатия образцов в водонасыщенном состоянии εw и
    // природной влажности εe
    // или разности ординат соответствующих кривых графика ε = f(p).
    // По значениям εsl следует строить график зависимости относительной просадочности от давления εsl = f(p)
    // Чтобы построить график нам нужно несколько точек.
    // Сколько?
    // Ну хорошо бы их было бы не меньше, чнм в данных эксперимента.
    // Имеются в виду только точки стабилизации, то есть, те, которые
    // участвуют в различных расчётах.
    // Экспериментов у нас несколько.
    // Тогда - не меньше чем в эксперименте с наибольшим числом
    // точек. Сейчас принята такая логика: берутся все точки всех экспериментов
    // и для каждой из них находится εsl.

    // Для получения такого списка:
    // - Поочерёдно добавляем точки всех используемых экспериментов в один список (только параметр P)
    // - Сортируем их по значению давления
    // - Для каждой точки вычисляем εsl

    //   первоначальная очистка массива точек
    ioProcessData.EpsylonSl_P.clear ();
    //   поочерёдное добавление точек по всем используемым экспериментам
    for (int i=0; i<ioProcessData.UsedExperiments.count(); i++)
    {
        TProcessData_Slump::TEpsylonSL_P_OnePoint point;
        TVoidValueWork::SetNoValue (point.P_kPa         );
        TVoidValueWork::SetNoValue (point.EpsylonE_d_ed );
        TVoidValueWork::SetNoValue (point.EpsylonW_d_ed );
        TVoidValueWork::SetNoValue (point.EpsylonSl_d_ed);

        bool is_soak_at_begin = (ioProcessData.UsedExperiments.at(i).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtBegin);
        bool is_soak_at_end   = (ioProcessData.UsedExperiments.at(i).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtEnd  );

        int intervals_count = ioProcessData.UsedExperiments.at(i).DataForProc.count();
        if (intervals_count <= 0) continue;

        // для первого интервала добавляем и начальную точку
        point.P_kPa = ioProcessData.UsedExperiments.at(i).DataForProc.at(0).Begin.P_kPa;
        if (is_soak_at_begin) point.EpsylonW_d_ed = ioProcessData.UsedExperiments.at(i).DataForProc.at(0).Begin.epsylon_d_ed;
        if (is_soak_at_end  ) point.EpsylonE_d_ed = ioProcessData.UsedExperiments.at(i).DataForProc.at(0).Begin.epsylon_d_ed;
        ioProcessData.EpsylonSl_P.append (point);
//      qDebug () << "эксп " << i << ",\tточка " << 0 << ",\tP=" << ioProcessData.EpsylonSl_P.last().P_kPa;

        for (int j=0; j<intervals_count; j++)
        {
            // для всех интервалов лобавляем конечные точки
            point.P_kPa = ioProcessData.UsedExperiments.at(i).DataForProc.at(j).End.P_kPa;
            if (is_soak_at_begin) point.EpsylonW_d_ed = ioProcessData.UsedExperiments.at(i).DataForProc.at(j).End.epsylon_d_ed;
            if (is_soak_at_end  ) point.EpsylonE_d_ed = ioProcessData.UsedExperiments.at(i).DataForProc.at(j).End.epsylon_d_ed;
            ioProcessData.EpsylonSl_P.append (point);
//          qDebug () << "эксп " << i << ",\tточка " << j << ",\tP=" << ioProcessData.EpsylonSl_P.last().P_kPa;
        }
    }
    //   здесь данные сортируются
    int points_count = ioProcessData.EpsylonSl_P.count();
//  qDebug () << "общие данные до сортировки:";
//  for (int i=0; i<points_count; i++) qDebug () << "i=" << i << ",\tP=" << ioProcessData.EpsylonSl_P.at(i).P_kPa;
    std::sort (ioProcessData.EpsylonSl_P.begin(), ioProcessData.EpsylonSl_P.end(), EpsylonSlPointsCompareByP);
//  qDebug () << "общие данные после сортировки";
//  for (int i=0; i<points_count; i++) qDebug () << "i=" << i << ",\tP=" << ioProcessData.EpsylonSl_P.at(i).P_kPa;

    //   а тут для каждой точки вычисляется значение EpsylonSL
    //     подготовка для вызова функций линейной интерполяции, чтобы находить значения eps для любого p
    //         eps_w
    TMathMethods math_for_eps_w;
    int arr_size_w = ioProcessData.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.count()+1;
    double *arr_p_w   = new double [arr_size_w];
    double *arr_eps_w = new double [arr_size_w];
    arr_p_w   [0] = ioProcessData.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.at(0).Begin.P_kPa;
    arr_eps_w [0] = ioProcessData.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.at(0).Begin.epsylon_d_ed;
    for (int i=1; i<arr_size_w; i++)
    {
        arr_p_w   [i] = ioProcessData.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.at(i-1).End.P_kPa;
        arr_eps_w [i] = ioProcessData.UsedExperiments.at(soak_at_begin_experiment_idx).DataForProc.at(i-1).End.epsylon_d_ed;
    }
    math_for_eps_w.SetDataPointArray (arr_p_w, arr_eps_w, arr_size_w);
    //         eps_e
    TMathMethods math_for_eps_e;
    int arr_size_e = ioProcessData.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.count()+1;
    double *arr_p_e   = new double [arr_size_e];
    double *arr_eps_e = new double [arr_size_e];
    arr_p_e   [0] = ioProcessData.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.at(0).Begin.P_kPa;
    arr_eps_e [0] = ioProcessData.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.at(0).Begin.epsylon_d_ed;
    for (int i=1; i<arr_size_e; i++)
    {
        arr_p_e   [i] = ioProcessData.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.at(i-1).End.P_kPa;
        arr_eps_e [i] = ioProcessData.UsedExperiments.at(soak_at_end_experiment_idx  ).DataForProc.at(i-1).End.epsylon_d_ed;
    }
    math_for_eps_e.SetDataPointArray (arr_p_e, arr_eps_e, arr_size_e);
    //   собственно нахождение eps в точках и заполнение данных
    for (int i=0; i<points_count; i++)
    {
        double p = ioProcessData.EpsylonSl_P.at(i).P_kPa;
        double eps_w, eps_e;
        // нахождение значения eps -
        // сначала пробуем взять готовое значение, если там данных не оказалось, берём интерполированное значение
        eps_w = ioProcessData.EpsylonSl_P.at(i).EpsylonW_d_ed;
        if (!TVoidValueWork::HasValue(eps_w)) eps_w = math_for_eps_w.LinInt_CalcFunction (p);
        eps_e = ioProcessData.EpsylonSl_P.at(i).EpsylonE_d_ed;
        if (!TVoidValueWork::HasValue(eps_e)) eps_e = math_for_eps_e.LinInt_CalcFunction (p);
        // расчёт EpsylonSL как разницы eps_w и eps_e (см. ГОСТ 23161-2012, п. 8.3
        double eps_sl = eps_w - eps_e;
        // занесение значений в расчётные данные
        ioProcessData.EpsylonSl_P[i].EpsylonSl_d_ed = eps_sl;
        ioProcessData.EpsylonSl_P[i].EpsylonW_d_ed  = eps_w ;
        ioProcessData.EpsylonSl_P[i].EpsylonE_d_ed  = eps_e ;
    }

    delete [] arr_p_w  ;
    delete [] arr_eps_w;
    delete [] arr_p_e  ;
    delete [] arr_eps_e;

    return;
}

/*------------------------------------------------------------------*/
// расчёт параметра Psl
void DialogProcessSlump :: MakeProcess_TwoCurve_CalcPsl ()
{
    // ГОСТ 23161-2012, п. 8.4
    // 8.4 Начальное просадочное давление psl следует определять по
    // графику зависимости относительной просадочности от давления
    // εsl = f(p), принимая за величину psl давление, при котором
    // относительная просадочность составляет 0,01

    // Чтобы найти значение p, при котором величина EpsylonSL бдет 0.01,
    // действуем следующим образом:
    // - проверяем, нет ли среди точек такой, где значение EpsylonSL прямо равно 0.01
    // - проверяем, что график EpsylonSL (P) вообще проходит через точку 0.01
    // - если такая точка есть, то загружаем в алгоритм линейной
    //   иньерполяции обратный график P (EpsylonSL) и находим значение для
    //   аргумента 0.01

    // Цикл прохода по всем точкам с одновременной проверкой того,
    // есть или нет EpsylonSL = 0.01 и
    // проверкой того, что график вообще проходит через точку EpsylonSL = 0.01
    bool has_eps_less_0_01    = false;
    bool has_eps_biggest_0_01 = false;
    for (int i=0; i<ProcessData_Temp.EpsylonSl_P.count(); i++)
    {
        double eps_sl = ProcessData_Temp.EpsylonSl_P.at(i).EpsylonSl_d_ed;
        // Есть ли уже готовая точка с EpsylonSL = 0.01 ?
        if ((eps_sl > (0.01 - 1.0e-5)) && (eps_sl < (0.01 + 1.0e-5)))
        {
            // Если да, то поиск завершён, выходим вообще из этой функции
            ProcessData_Temp.Psl_kPa = ProcessData_Temp.EpsylonSl_P.at(i).P_kPa;
            return;
        }
        //   Есть ли хоть одна точка, меньшая 0.01
        if (eps_sl <= 0.01) has_eps_less_0_01    = true ;
        //   Есть ли хоть одна точка, большая 0.01
        if (eps_sl >= 0.01) has_eps_biggest_0_01 = true ;
    }
    // график может проходить через значение 0.01 только если есть точки
    // ниже и точки выше чем 0.01
    if ((!has_eps_less_0_01) || (!has_eps_biggest_0_01))
    {
        ProcessData_Temp.Psl_kPa = TVoidValueWork::GetValue ();
        return;
    }
    // подготовка данных для расчёта по обратному графику
    TMathMethods math_for_p_sl;
    int arr_size = ProcessData_Temp.EpsylonSl_P.count();
    double *arr_p   = new double [arr_size];
    double *arr_eps = new double [arr_size];
    for (int i=0; i<arr_size; i++)
    {
        arr_p   [i] = ProcessData_Temp.EpsylonSl_P.at(i).P_kPa;
        arr_eps [i] = ProcessData_Temp.EpsylonSl_P.at(i).EpsylonSl_d_ed;
    }
    math_for_p_sl.SetDataPointArray (arr_eps, arr_p, arr_size);
    // собственно определение верличины P, соответствующей EpsylonSL
    ProcessData_Temp.Psl_kPa = math_for_p_sl.LinInt_CalcFunction (0.01);

    delete [] arr_p  ;
    delete [] arr_eps;

    return;
}


/*------------------------------------------------------------------*/
// отображение данных на графике расчёта
void DialogProcessSlump :: MakeProcess_OneCurve_ShowDiagramm ()
{
    QCustomPlot *p_plt = ui->pltCalc_OneCurve;

    // первоначальная очистка диаграммы (графика)
    p_plt->clearGraphs     ();
    p_plt->clearPlottables ();

    if (ProcessData_Temp.UsedExperiments.count() <= 0)
    {
        p_plt->replot ();
        return;
    }

     double p_max = 0.0, epsylon_max = 0.0;

   // проход по всем образцам (экспериментам), участыующим в расчёте
//  for (int used_exp_idx=0; used_exp_idx<ProcessData_Result.UsedExperiments.count(); used_exp_idx++)
    // !!!ATT!!! для метода олной кривой нужен только один график
    for (int used_exp_idx=0; used_exp_idx < 1/*ProcessData_Result.UsedExperiments.count()*/; used_exp_idx++)
    {
        if (ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.count() <= 0)
        {
            continue;
        }
        if (ProcessData_Temp.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleNotUsed) continue;
        if (ProcessData_Temp.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleStub   ) continue;

        QCPGraph *p_graph_p_epsylon;    // для отображения узловых точек графика в виде кружочков
        QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
        QVector <double> vec_p  ;
        QVector <double> vec_eps;
        QCPAxis *axis_p   = p_plt->xAxis;
        QCPAxis *axis_eps = p_plt->yAxis;
        p_graph_p_epsylon = p_plt->addGraph (axis_p, axis_eps);
        p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
        p_plt->addPlottable (p_curve_p_epsylon);

        vec_p  .clear ();
        vec_eps.clear ();
        vec_p  .append (ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.at(0).Begin.P_kPa       );
        vec_eps.append (ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.at(0).Begin.epsylon_d_ed);
        for (int j=0; j<ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.count(); j++)
        {
            double p       = ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.P_kPa       ;
            double epsylon = ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.epsylon_d_ed;
            vec_p  .append (p      );
            vec_eps.append (epsylon);

            if (p       > p_max      ) p_max       = p      ;
            if (epsylon > epsylon_max) epsylon_max = epsylon;
        }
        p_graph_p_epsylon->clearData ();
        p_graph_p_epsylon->setData (vec_p, vec_eps);
        p_curve_p_epsylon->clearData ();
        p_curve_p_epsylon->setData (vec_p, vec_eps);

        p_graph_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
        p_graph_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

        // установка цвета графикам текущего эксперимента на диаграммах
        QPen   pen (QBrush(), 2);
        QColor color = ProcessData_Temp.UsedExperiments.at(used_exp_idx).TrendColor;
        pen.setColor (color);
        p_graph_p_epsylon->setPen (pen);
        p_curve_p_epsylon->setPen (pen);
    }

    p_plt->xAxis->setRange (0.0, (p_max      *1.5));
    p_plt->yAxis->setRange (0.0, (epsylon_max*1.5));

    p_plt->xAxis->setLabel ("Давление P, кПа    ."  );
    p_plt->yAxis->setLabel ("Отн. деформация ε    .");

    p_plt->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom);
    p_plt->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom);

    p_plt->replot ();

    return;
}

/*------------------------------------------------------------------*/
// отображение данных на графике расчёта
void DialogProcessSlump :: MakeProcess_TwoCurve_ShowDiagramm ()
{

    QCustomPlot *p_plt = ui->pltCalc_TwoCurve;

    QCPAxis *axis_p    = p_plt->xAxis;
    QCPAxis *axis_eps  = p_plt->yAxis;

    // первоначальная очистка диаграммы (графика)
    p_plt->clearGraphs     ();
    p_plt->clearPlottables ();

    if (ProcessData_Temp.UsedExperiments.count() <= 0)
    {
        p_plt->replot ();
        return;
    }

     double p_max = 0.0, epsylon_max = 0.0;

    // проход по всем образцам (экспериментам), участвующим в расчёте
    for (int used_exp_idx=0; used_exp_idx<ProcessData_Temp.UsedExperiments.count(); used_exp_idx++)
    {
        if (ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.count() <= 0)
        {
            continue;
        }
        if (ProcessData_Temp.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleNotUsed) continue;
        if (ProcessData_Temp.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleStub   ) continue;

        QCPGraph *p_graph_p_epsylon;    // для отображения узловых точек графика в виде кружочков
        QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
        QVector <double> vec_p  ;
        QVector <double> vec_eps;
        p_graph_p_epsylon = p_plt->addGraph (axis_p, axis_eps);
        p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
        p_plt->addPlottable (p_curve_p_epsylon);

        vec_p  .clear ();
        vec_eps.clear ();
        vec_p  .append (ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.at(0).Begin.P_kPa       );
        vec_eps.append (ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.at(0).Begin.epsylon_d_ed);
        for (int j=0; j<ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.count(); j++)
        {
            double p       = ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.P_kPa       ;
            double epsylon = ProcessData_Temp.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.epsylon_d_ed;
            vec_p  .append (p      );
            vec_eps.append (epsylon);

            if (p       > p_max      ) p_max       = p      ;
            if (epsylon > epsylon_max) epsylon_max = epsylon;
        }
        p_graph_p_epsylon->clearData ();
        p_graph_p_epsylon->setData (vec_p, vec_eps);
        p_curve_p_epsylon->clearData ();
        p_curve_p_epsylon->setData (vec_p, vec_eps);

        p_graph_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
        p_graph_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

        // установка цвета графикам текущего эксперимента на диаграммах
        QPen   pen (QBrush(), 2);
        QColor color = ProcessData_Temp.UsedExperiments.at(used_exp_idx).TrendColor;
        pen.setColor (color);
        p_graph_p_epsylon->setPen (pen);
        p_curve_p_epsylon->setPen (pen);
    }

    // Отрисовка графика EpsylonSL от P

    if (ProcessData_Temp.EpsylonSl_P.count() > 0)
    {
        QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
        QVector <double> vec_p  ;
        QVector <double> vec_eps;
        p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
        p_plt->addPlottable (p_curve_p_epsylon);

        vec_p  .clear ();
        vec_eps.clear ();
        for (int i=0; i<ProcessData_Temp.EpsylonSl_P.count(); i++)
        {
            double p       = ProcessData_Temp.EpsylonSl_P.at(i).P_kPa;
            double epsylon = ProcessData_Temp.EpsylonSl_P.at(i).EpsylonSl_d_ed;
            vec_p  .append (p      );
            vec_eps.append (epsylon);

            if (p       > p_max      ) p_max       = p      ;
            if (epsylon > epsylon_max) epsylon_max = epsylon;
        }

        p_curve_p_epsylon->clearData ();
        p_curve_p_epsylon->setData (vec_p, vec_eps);

        // установка цвета графикам текущего эксперимента на диаграммах
        QPen   pen (QBrush(), 2);
        QColor color = QColor (Qt::red);
        pen.setColor (color);
        p_curve_p_epsylon->setPen (pen);
    }

    // Отрисовка линий расчёта Psl

    if (TVoidValueWork :: HasValue (ProcessData_Temp.Psl_kPa))
    {
        QCPGraph *p_graph_p_sl_vertical  ;    // вертикальная   линия от 0 до графика EpsylonSL в точке   P = Psl
        QCPGraph *p_graph_p_sl_horizontal;    // горизонтальная линия от 0 до графика EpsylonSL на высоте EpsylonSL = 0.01

        QVector <double> x;
        QVector <double> y;

        // создание вертикальной линии
        x.clear ();    y.clear ();
        x.append (ProcessData_Temp.Psl_kPa); y.append (0.0 );
        x.append (ProcessData_Temp.Psl_kPa); y.append (0.01);
        p_graph_p_sl_vertical = p_plt->addGraph (axis_p, axis_eps);
        p_graph_p_sl_vertical->clearData ();
        p_graph_p_sl_vertical->setData (x, y);

        // создание горизонтальной линии
        x.clear ();    y.clear ();
        x.append (0.0                     ); y.append (0.01);
        x.append (ProcessData_Temp.Psl_kPa); y.append (0.01);
        p_graph_p_sl_horizontal = p_plt->addGraph (axis_p, axis_eps);
        p_graph_p_sl_horizontal->clearData ();
        p_graph_p_sl_horizontal->setData (x, y);

        // установка цвета графикам текущего эксперимента на диаграммах
        QPen   pen (QBrush(), 2);
        QColor color = QColor (Qt::red);
        pen.setColor (color);
        pen.setStyle (Qt::DashLine);
        p_graph_p_sl_vertical->setPen (pen);
        p_graph_p_sl_horizontal->setPen (pen);
    }

    p_plt->xAxis->setRange (0.0, (p_max      *1.5));
    p_plt->yAxis->setRange (0.0, (epsylon_max*1.5));

    p_plt->xAxis->setLabel ("Давление P, кПа    ."  );
    p_plt->yAxis->setLabel ("Отн. деформация ε    .");

    p_plt->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom);
    p_plt->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom);

    p_plt->replot ();

    return;
}

/*------------------------------------------------------------------*/
// отображение данных на графике расчёта
void DialogProcessSlump :: MakeProcess_Combined_ShowDiagramm ()
{


    return;
}

/*------------------------------------------------------------------*/
// отображение данных на графике расчёта
void DialogProcessSlump :: MakeProcess_FourFiveCurve_ShowDiagramm ()
{


    return;
}

/*------------------------------------------------------------------*/
void DialogProcessSlump :: MakeProcess_ShowTable (QTableWidget *inPTable, int inObrazecIdxInUsedList)
{
    QTableWidget *p_tbl = inPTable;
    int obr_idx = inObrazecIdxInUsedList; // индекс (в списке выбранных) отображаемого в таблице образца

    // Заполнение таблицы данных по интервалам
//  p_tbl->setSelectionMode (QAbstractItemView::NoSelection);
//  p_tbl->setSelectionMode (QAbstractItemView::SingleSelection);
    p_tbl->setSelectionMode (QAbstractItemView::NoSelection);
    p_tbl->resizeColumnsToContents ();
    p_tbl->setEditTriggers (QAbstractItemView::NoEditTriggers);
    p_tbl->horizontalHeader()->setStretchLastSection (true);
    // создание столбцов в таблице данных
    p_tbl->setColumnCount (calctablecolCOUNT);
    // формирование заголовков таблицы данных
    QTableWidgetItem *newItem0 = new QTableWidgetItem(QString("№"));
    p_tbl->setHorizontalHeaderItem (calctablecolNo        , newItem0);
    QTableWidgetItem *newItem1 = new QTableWidgetItem(QString("P i-1 (кПа)"));
    p_tbl->setHorizontalHeaderItem (calctablecolPI_1      , newItem1);
    QTableWidgetItem *newItem2 = new QTableWidgetItem(QString("P i (кПа)"));
    p_tbl->setHorizontalHeaderItem (calctablecolPI        , newItem2);
    QTableWidgetItem *newItem3 = new QTableWidgetItem(QString("ε i-1 (д.е.)"));
    p_tbl->setHorizontalHeaderItem (calctablecolEPSYLONI_1, newItem3);
    QTableWidgetItem *newItem4 = new QTableWidgetItem(QString("ε i (д.е.)"));
    p_tbl->setHorizontalHeaderItem (calctablecolEPSYLONI  , newItem4);
    QTableWidgetItem *newItem5 = new QTableWidgetItem(QString("e i-1 (д.е.)"));
    p_tbl->setHorizontalHeaderItem (calctablecolKPORISTI_1, newItem5);
    QTableWidgetItem *newItem6 = new QTableWidgetItem(QString("e i (д.е.)"));
    p_tbl->setHorizontalHeaderItem (calctablecolKPORISTI  , newItem6);
    QTableWidgetItem *newItem7 = new QTableWidgetItem(QString("Eoed (кПа)"));
    p_tbl->setHorizontalHeaderItem (calctablecolEOED      , newItem7);
    QTableWidgetItem *newItem8 = new QTableWidgetItem(QString("Ek (кПа)"));
    p_tbl->setHorizontalHeaderItem (calctablecolEK        , newItem8);
    QTableWidgetItem *newItem9 = new QTableWidgetItem(QString("m0 (кПа-1)"));
    p_tbl->setHorizontalHeaderItem (calctablecolM0        , newItem9);
    QTableWidgetItem *newItem10= new QTableWidgetItem(QString("Δh i-1 (кПа)"));
    p_tbl->setHorizontalHeaderItem (calctablecolDELTA_H_1 , newItem10);
    QTableWidgetItem *newItem11= new QTableWidgetItem(QString("Δh i (кПа)"));
    p_tbl->setHorizontalHeaderItem (calctablecolDELTA_H   , newItem11);

    // скрываем вертикальный заголовок
    p_tbl->verticalHeader()->setHidden (true);
    // делаем первые три столбца минимальной ширины
    p_tbl->horizontalHeader()->resizeSection (0, 40);
//  p_tbl->horizontalHeader()->resizeSection (1, 40);
//  p_tbl->horizontalHeader()->resizeSection (2, 40);
    // первоначально очищаем таблицу данных
//  p_tbl->clear ();
    p_tbl->setRowCount (0);


    // номер образца, который нужно отобразить в таблице, недопустимый
    // (нет такого элемента в списке выбранных образцов), то выход
    if (obr_idx < 0) return;
    if (obr_idx >= ProcessData_Temp.UsedExperiments.count()) return;

    // проверка, что данный образец действительно используется
    if (ProcessData_Temp.UsedExperiments.at(obr_idx).RoleApplied == TExperimentDataUsedInProcess::roleNotUsed) return;
    if (ProcessData_Temp.UsedExperiments.at(obr_idx).RoleApplied == TExperimentDataUsedInProcess::roleStub   ) return;

    // заполнение таблицы данными по образцам
    for (int i=0; i<ProcessData_Temp.UsedExperiments.at(obr_idx).DataForProc.count(); i++)
    {
        TOneIntervalData interval = ProcessData_Temp.UsedExperiments.at(obr_idx).DataForProc.at(i);

        QString val;
        QTableWidgetItem *p_item[calctablecolCOUNT];
        int col;

        // добавление новой строки в таблицу
        p_tbl->insertRow (i);
        col = 0;

        for (col=0; col<calctablecolCOUNT; col++)
        {
            if (false); // просто для удобства форматирования

            // столбец 0 - порядковый номер строки в таблице и индикатор цвета,
            //             которым будет выводиться график соответствующего образца
            else if (col == calctablecolNo        ) val = QString::number (i);
            // столбец 1 - P i-1
            else if (col == calctablecolPI_1      ) val = QString::number (interval.Begin.P_kPa);
            // столбец 2 - P i
            else if (col == calctablecolPI        ) val = QString::number (interval.End  .P_kPa);
            // столбец 3 - Epsylon i-1
            else if (col == calctablecolEPSYLONI_1) val = QString::number (interval.Begin.epsylon_d_ed);
            // столбец 4 - Epsylon i
            else if (col == calctablecolEPSYLONI  ) val = QString::number (interval.End  .epsylon_d_ed);
            // столбец 5 - Eoed
            else if (col == calctablecolEOED      ) val = QString::number (interval.Eoed_kPa);
/*          // столбец 6 - e (коэффициент пористости)
            else if (col == 6                     ) val = QString::number (interval.e_d_ed);*/
            // столбец e i-1 (коэффициент пористости)
            else if (col == calctablecolKPORISTI_1) val = QString::number (interval.Begin.e_d_ed);
            // столбец e i (коэффициент пористости)
            else if (col == calctablecolKPORISTI  ) val = QString::number (interval.End  .e_d_ed);
            // столбец 7 - Ek (компрессионный модуль деформации)
            else if (col == calctablecolEK        ) val = QString::number (interval.Ek_kPa);
            // столбец 8 - m0 (коэффициент сжимаемости)
            else if (col == calctablecolM0        ) val = QString::number (interval.m0_d_ed);
            // столбец 10 - Δh i-1
            else if (col == calctablecolDELTA_H_1 ) val = QString::number (interval.Begin.dH_mm);
            // столбец 11 - Δh i
            else if (col == calctablecolDELTA_H   ) val = QString::number (interval.End  .dH_mm);

            else continue;

            p_item[col] = new QTableWidgetItem (val);
            p_tbl->setItem (i-1, col, p_item[col]);

        } // end for col

    } // end for row

    return;
}

/*------------------------------------------------------------------*/
// заполнение таблицы текущих расчётных данных по ступеням нагружения
void DialogProcessSlump :: MakeProcess_OneCurve_ShowTable ()
{
    // индекс (в списке выбранных) отображаемого в таблице образца
    // для метода "одной кривой" всегда равен 0, так как используется
    // только один образец
    MakeProcess_ShowTable (ui->tblCalc_OneCurve, 0);

    return;
}

/*------------------------------------------------------------------*/
// заполнение таблицы текущих расчётных данных по ступеням нагружения
void DialogProcessSlump :: MakeProcess_TwoCurve_ShowTable ()
{
    // заполнение таблицы для образца с замачиванием в конце нагружения
    int idx_soak_at_end = -1;
    for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
    {
        if (ProcessData_Temp.UsedExperiments.at(i).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtEnd)
        {
            idx_soak_at_end = i;
            break;
        }
    }
    MakeProcess_ShowTable (ui->tblCalc_TwoCurve_SoakAtEnd, idx_soak_at_end);

    // заполнение таблицы для образца с замачиванием перед нагружением
    int idx_soak_at_begin = -1;
    for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
    {
        if (ProcessData_Temp.UsedExperiments.at(i).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtBegin)
        {
            idx_soak_at_begin = i;
            break;
        }
    }
    MakeProcess_ShowTable (ui->tblCalc_TwoCurve_SoakAtBegin, idx_soak_at_begin);

    return;
}
/*------------------------------------------------------------------*/
// показ аременных результирующих данных (отдельных чисео, которые
// не относятся к таблице)
void DialogProcessSlump :: MakeProcess_OneCurve_ShowCurrValues ()
{
    ShowValOnLabel (ui->lblProcess_OneCurve_EpsylonSL, ProcessData_Temp.EpsylonSl_d_ed       );
    ShowValOnLabel (ui->lblProcess_OneCurve_DeltaHSL , ProcessData_Temp.SoakAtEnd_deltaHsl_mm);
    ShowValOnLabel (ui->lblProcess_OneCurve_H0       , ProcessData_Temp.SoakAtEnd_H0_mm      );
}

/*------------------------------------------------------------------*/
// показ аременных результирующих данных (отдельных чисео, которые
// не относятся к таблице)
void DialogProcessSlump :: MakeProcess_TwoCurve_ShowCurrValues ()
{
    ShowValOnLabel (ui->lblProcess_TwoCurve_EpsylonSL, ProcessData_Temp.EpsylonSl_d_ed       );
    ShowValOnLabel (ui->lblProcess_TwoCurve_DeltaHSL , ProcessData_Temp.SoakAtEnd_deltaHsl_mm);
    ShowValOnLabel (ui->lblProcess_TwoCurve_H0       , ProcessData_Temp.SoakAtEnd_H0_mm      );
    ShowValOnLabel (ui->lblProcess_TwoCurve_Psl      , ProcessData_Temp.Psl_kPa              );
}

/*------------------------------------------------------------------*/
/// \brief DialogProcessSlump::SlotOnOpenDialog - функция,
///        срабатывающая при открытии диалога
void DialogProcessSlump :: SlotOnOpenDialog ()
{
//  qDebug () << "SlotOnOpenDialog";

    // показ основного заголовка
    ShowMainTitle ();

    // Отображение данных монолита
    ShowMonolithData ();

    // Если текущей обработки не задано, то поступаем так,
    // как будто явно указан режим создания новой обработки
    TProcessData_Slump void_process_data;
    if (ProcessData_Result == void_process_data) SetModeNew ();

    // Если включен режим создания новой обработки, то
    // создаём пустую обработку
    if (MainMode == mainmodeNew) SetProcessData (void_process_data);

    // комплексный показ текущих ланных
    // обработки (без показа деталей расчёта).
    // устанавливается подрежим просмотра
    // (см. @ref SetSubMode_ShowResult ), после чего вызывается
    // отрисовка всех необходимых элементов отображения
    ShowResult ();
#ifdef __DELETED_FRAGMENT__
    // установка подрежима просмотра результатов имеющейся обработки
    SetSubMode_ShowResult ();

    // отрисовка результирующего расчёта

    // показ значений текущего расчёта:
    // - в панели численных результатов
    ShowResultProcessData_InValuePanel ();
    // - в обобщённом графике результата
    ShowResultProcessData_InDiagramm ();

    // показа блока с кнопками "произвести расчёт"
    // или "просмотреть подробности расчёта", то есть,
    // с кнопками входа в режим расчёта
    ShowOrHideProceesEnterButtonPanel ();

    // показ общих кнопок  диалога Ok и Cancel или Close
    // (в зависимости от того, в каком режиме открыт диалог в целом -
    // с возможностью проведения и сохранения расчёта или только
    // просмотра расчёта, без его применения)
    // Если никаких изменений обработки ещё не было сделано, то
    // кнопки Ok и Cancel тоже прячем, а показываем Close
    ShowOrHideMainDialogButtons ();

    // скрытие кнопок Process_Apply, Process_Cancel и Process_Close
    ShowOrHideProcessExitButtons ();

    // скрытие индикаторов того, что производится расчёт
    ShowOrHideProcessSchemeIndicators ();

    // Переотрисовка таблицы со списком образцов чтобы отобразить
    // признаки использования экспериментов.
    ShowUsingSignsInObrazcyList ();
#endif /*__DELETED_FRAGMENT__*/

    return;
}
/*------------------------------------------------------------------*/
/*                          ShowMainTitle                           */
/* ShowMainTitle - показ текста основного заголовка в               */
/* зависимости от того, какой режим работы окна выбран              */
/* (New, Edit, View)                                                */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowMainTitle ()
{
    if (0);
    else if (MainMode == mainmodeNew ) SetMainTitle ("Обработка данных экспериментов определения свойств просадочности"                     );
    else if (MainMode == mainmodeEdit) SetMainTitle ("Обработка данных экспериментов определения свойств просадочности"                     );
    else if (MainMode == mainmodeView) SetMainTitle ("Просмотр результатов обработки данных экспериментов определения свойств просадочности");
    return;
}
/*------------------------------------------------------------------*/
/*                         ShowMonolithData                         */
/* ShowMonolithData - отображение общих данных монолита             */
/* (для сведения)                                                   */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowMonolithData ()
{
    if (pMonolithData == 0)
    {
        ui->lblProbaID  ->setText ("??");
        ui->lblProbaDeep->setText ("---");
        ui->lblProbaName->setText ("----------");

        ui->lblSkvazhinaID  ->setText ("??");
        ui->lblSkvazhinaName->setText ("----------");

        ui->lblObjectID         ->setText ("??");
        ui->lblObjectName       ->setText ("----------");
        ui->lblObjectDescription->setText ("----------");
//      ui->lblDescription      ->setText ("----------");

        return;
    }

    // заполнение шапки (заголовка) окна данными по объекту/скважине/пробе
//  ui->lblID       ->setText (QString::number (Proba.ID));
    ui->lblProbaID  ->setText (QString::number (pMonolithData->ID));
    ui->lblProbaDeep->setText (QString::number (pMonolithData->DEEP));
    ui->lblProbaName->setText (pMonolithData->PROBA_NAME);

    ui->lblSkvazhinaID  ->setText (QString::number (pMonolithData->SKVAZHINA_DATA.ID));
    ui->lblSkvazhinaName->setText (pMonolithData->SKVAZHINA_DATA.NAME);

    ui->lblObjectID         ->setText (QString::number (pMonolithData->SKVAZHINA_DATA.OBJECT_DATA.ID));
    ui->lblObjectName       ->setText (pMonolithData->SKVAZHINA_DATA.OBJECT_DATA.NAME);
    ui->lblObjectDescription->setText (pMonolithData->SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION);
//  ui->lblDescription      ->setText (pMonolithData->DESCRIPTION);

    return;
}
/*------------------------------------------------------------------*/
/*                      SetSubMode_ShowResult                       */
/* SetSubMode_ShowResult - установка подрежима (состояния)          */
/* отображения данных текущего имеющегося расчёта.                  */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetSubMode_ShowResult ()
{
    // устанавливается подрежим "показ результатов расчёта"
    ShowResult_MakeProcess_SubMode = submodeShowResult;
}
#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/*                     SetSubMode_MakeProcess                       */
/* \brief SetSubMode_MakeProcess - установка подрежима (состояния)  */
/* проведения расчёта по соответствующей схеме                      */
/* \param inScheme - схема, по которой должен проводиться расчёт    */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetSubMode_MakeProcess (TScheme inScheme)
{
    // если заданный режим - "расчёт не производится", то
    // никаких действий не производится, кроме аосстановления
    // отображения блока с кнопками "произвести расчёт"
    if ((inScheme == scheme_NONE) || (inScheme == scheme_UNKNOWN) || (inScheme == scheme_Stub))
    {
        // устанавливается подрежим "показ результатов расчёта"
        ShowResult_MakeProcess_SubMode = submodeShowResult;
        return;
    }

    // устанавливается подрежим "производится расчёт"
    ShowResult_MakeProcess_SubMode = submodeMakeProcess;

    // копируем текущий готовый расчёт (если он уже есть) во
    // временный, для правки
//  ProcessData_Temp = ProcessData_Result;

    // устанавливаем в обработке выбранную схему расчёта
    ProcessData_Temp.Scheme = inScheme;

    // доп. текущего расчёта, учитывающие выбранную схему

    //   удаление лишних используемых образцов, если в выбранной
    //   схеме обработки они не могут быть использованы
    {
        int i = 0;
        int iter_max = ProcessData_Temp.UsedExperiments.count();

        bool already_used_soak_at_end   = false;
        bool already_used_soak_at_begin = false;
        bool already_used_soak_combined = false;

        for (int iter=0; iter<iter_max; iter++)
        {
            if (i >= ProcessData_Temp.UsedExperiments.count()) break;

            TExperimentDataUsedInProcess val = ProcessData_Temp.UsedExperiments.at(i);
            bool remove_it = false;

            // - если выбрана схема "по одной кривой", то оставляем используемым
            //   только максимум один образец, эксперимент по которому проходил
            //   с замачиванием в конце
            if (inScheme == scheme_ONE_CURVE)
            {
                if (val.RoleApplied == TExperimentDataUsedInProcess::roleSoakAtEnd)
                {
                    if (already_used_soak_at_end) remove_it = true ;
                    else                          already_used_soak_at_end = true ;
                }
                else remove_it = true ;
            }
            // - если выбрана схема "по двум кривым", то оставляем используемым
            //   только максимум один образец, эксперимент по которому проходил
            //   с замачиванием в конце и максимум олин с замачиванием в начале
            else if (inScheme == scheme_TWO_CURVE)
            {
                if (val.RoleApplied == TExperimentDataUsedInProcess::roleSoakAtEnd)
                {
                    if (already_used_soak_at_end) remove_it = true ;
                    else                          already_used_soak_at_end = true ;
                }
                else if (val.RoleApplied == TExperimentDataUsedInProcess::roleSoakAtBegin)
                {
                    if (already_used_soak_at_begin) remove_it = true ;
                    else                            already_used_soak_at_begin = true ;
                }
                else remove_it = true ;
            }
            // - если выбрана "комбинированная" схема, то оставляем используемым
            //   только максимум один образец, эксперимент по которому проходил
            //   с коминированным замачиванием
            else if (inScheme == scheme_COMBINED)
            {
                if (val.RoleApplied == TExperimentDataUsedInProcess::roleSoakCombined)
                {
                    if (already_used_soak_combined) remove_it = true ;
                    else                            already_used_soak_combined = true ;
                }
                else remove_it = true ;
            }
            // - если выбрана схема "по четырём-пяти кривым", то оставляем используемым
            //   только максимум один образец, эксперимент по которому проходил
            //   с замачиванием в конце, максимум олин с замачиванием в начале и
            //   образцы с частичным замачиванием
            else if (inScheme == scheme_FOUR_FIVE_CURVE)
            {
                if (val.RoleApplied == TExperimentDataUsedInProcess::roleSoakAtEnd)
                {
                    if (already_used_soak_at_end) remove_it = true ;
                    else                          already_used_soak_at_end = true ;
                }
                else if (val.RoleApplied == TExperimentDataUsedInProcess::roleSoakAtBegin)
                {
                    if (already_used_soak_at_begin) remove_it = true ;
                    else                            already_used_soak_at_begin = true ;
                }
                else if (val.RoleApplied == TExperimentDataUsedInProcess::roleSoakPartial)
                {
                }
                else remove_it = true ;
            }


            if (remove_it) ProcessData_Temp.UsedExperiments.removeAt (i);
            else           i++;
        }
    }

    // открываем панель соответствующей схемы и отображаем
    // в ней данные редактируемого расчёта
    SetProcessScheme (inScheme);

    // скрытие общих кнопок  диалога Ok, Cancel и Close
    ui->btnOk    ->hide ();
    ui->btnCancel->hide ();
    ui->btnClose ->hide ();

    // показ кнопок Process_Apply и Process_Cancel или Process_Close
    // (в зависимости от того, d каком режиме открыт диалог в целом -
    // с возможностью проведения и сохранения расчёта или только
    // просмотра расчёта, без его применения)
    if ((MainMode == mainmodeNew) || (MainMode == mainmodeEdit))
    {
        ui->btnProcessAll_Apply ->show ();
        ui->btnProcessAll_Cancel->show ();
        ui->btnProcessAll_Close ->hide ();
    }
    else
    {
        ui->btnProcessAll_Apply ->hide ();
        ui->btnProcessAll_Cancel->hide ();
        ui->btnProcessAll_Close ->show ();
    }

    // показ индикатора того, что производится расчёт (в соответствии со схемой)
    ui->picIsProcessing_OneCurve     ->hide ();
    ui->picIsProcessing_TwoCurve     ->hide ();
    ui->picIsProcessing_Combined     ->hide ();
    ui->picIsProcessing_FourFiveCurve->hide ();
    if (0) ;
    else if (inScheme == scheme_ONE_CURVE      ) ui->picIsProcessing_OneCurve     ->show ();
    else if (inScheme == scheme_TWO_CURVE      ) ui->picIsProcessing_TwoCurve     ->show ();
    else if (inScheme == scheme_COMBINED       ) ui->picIsProcessing_Combined     ->show ();
    else if (inScheme == scheme_FOUR_FIVE_CURVE) ui->picIsProcessing_FourFiveCurve->show ();

    // Переотрисовка таблицы со списком образцов чтобы отобразить
    // признаки использования экспериментов.
    ShowUsingSignsInObrazcyList ();


}
#endif /*__DELETED_FRAGMENT__*/
/*------------------------------------------------------------------*/
/*                     SetSubMode_MakeProcess                       */
/* \brief SetSubMode_MakeProcess - установка подрежима (состояния)  */
/* проведения расчёта                                               */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SetSubMode_MakeProcess ()
{
    // устанавливается подрежим "производится расчёт"
    ShowResult_MakeProcess_SubMode = submodeMakeProcess;
}
/*------------------------------------------------------------------*/
/* \brief ShowResultProcessData_OnValuePanel - отображение          */
/* числовых (и текстовых) результирующих данных в панели            */
/* числовых значений                                                */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowResultProcessData_InValuePanel ()
{
    // отображение данных в панелях результатов

    ShowValOnLabel (ui->lblResultVal_Pset, ProcessData_Result.Pset_kPa);

    ShowValOnLabel (ui->lblResultVal_EpsylonSl  , ProcessData_Result.EpsylonSl_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSl_2, ProcessData_Result.EpsylonSl_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSl_3, ProcessData_Result.EpsylonSl_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSl_4, ProcessData_Result.EpsylonSl_d_ed);

    ShowValOnLabel (ui->lblResultVal_Psl  , ProcessData_Result.Psl_kPa);
    ShowValOnLabel (ui->lblResultVal_Psl_3, ProcessData_Result.Psl_kPa);
    ShowValOnLabel (ui->lblResultVal_Psl_4, ProcessData_Result.Psl_kPa);

    ShowValOnLabel (ui->lblResultVal_EpsylonSW  , ProcessData_Result.EpsylonSW_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSW_3, ProcessData_Result.EpsylonSW_d_ed);
    ShowValOnLabel (ui->lblResultVal_EpsylonSW_4, ProcessData_Result.EpsylonSW_d_ed);

    ShowValOnLabel (ui->lblResultVal_Wsl, ProcessData_Result.Wsl_d_ed);

    // показ нужной панели результирующих данных,
    // в зависимости от схемы расчёта (эксперимента)
    ShowResultProcessData_InValuePanel_OpenSchemePanel ();

    return;
}
/*------------------------------------------------------------------*/
/* \brief ShowResultProcessData_InValuePanel_OpenSchemePanel -      */
/* составная часть ShowResultProcessData_InValuePanel,              */
/* отвечает за открытие нужной вкладки в панели числовых            */
/* значений в зависимости от схемы результирующего расчёта          */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowResultProcessData_InValuePanel_OpenSchemePanel ()
{
    // текст в заголовке групп - серый, чтобы не путался с данными
    ui->grpResultOneCurve     ->setStyleSheet ("QGroupBox {color : gray;}");
    ui->grpResultTwoCurve     ->setStyleSheet ("QGroupBox {color : gray;}");
    ui->grpResultCombined     ->setStyleSheet ("QGroupBox {color : gray;}");
    ui->grpResultFourFiveCurve->setStyleSheet ("QGroupBox {color : gray;}");

    // по умолчанию схема не указана ...
    ui->lblResultValScheme->setText       ("не указана");
    ui->lblResultValScheme->setStyleSheet ("QLabel {color : red;}");
    ui->stkResultGroups->setCurrentIndex (0);

    // ... и все группы расчётных данных скрыты
    ui->grpResultOneCurve     ->hide ();
    ui->grpResultTwoCurve     ->hide ();
    ui->grpResultCombined     ->hide ();
    ui->grpResultFourFiveCurve->hide ();

    // собственно отображение данных в зависимости от схемы
    switch (ProcessData_Result.Scheme)
    {
        case scheme_ONE_CURVE:
            ui->lblResultValScheme->setText       ("по одной кривой");
            ui->lblResultValScheme->setStyleSheet ("QLabel {color : blue;}");
            ui->grpResultOneCurve->setVisible (true );
            ui->stkResultGroups->setCurrentIndex (1);
            break;
        case scheme_TWO_CURVE:
            ui->lblResultValScheme->setText       ("по двум кривым");
            ui->lblResultValScheme->setStyleSheet ("QLabel {color : blue;}");
            ui->grpResultTwoCurve->setVisible (true );
            ui->stkResultGroups->setCurrentIndex (2);
            break;
        case scheme_COMBINED:
            ui->lblResultValScheme->setText       ("комбинированная");
            ui->lblResultValScheme->setStyleSheet ("QLabel {color : blue;}");
            ui->grpResultCombined->setVisible (true );
            ui->stkResultGroups->setCurrentIndex (3);
            break;
        case scheme_FOUR_FIVE_CURVE:
            ui->lblResultValScheme->setText       ("по четырём-пяти кривым");
            ui->lblResultValScheme->setStyleSheet ("QLabel {color : blue;}");
            ui->grpResultFourFiveCurve->setVisible (true );
            ui->stkResultGroups->setCurrentIndex (4);
            break;
        default:
            // это сделано чтобы пустая панель нормально перерисовалась
            ui->grpResultOneCurve->setVisible (true );
            ui->stkResultGroups->setCurrentIndex (1);
            ui->grpResultOneCurve->hide ();
            ui->stkResultGroups->setCurrentIndex (0);
            break;
    }
}
/*------------------------------------------------------------------*/
/* \brief ShowResultProcessData_InDiagramm - отображение            */
/* результирующих данных в панели обобщённого                       */
/* графика результатов                                              */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowResultProcessData_InDiagramm ()
{
    // отображение данных в панели графиков
    {
        // первоначальная очистка графиков отображения результирующих данных
        ui->pltResult_OneCurve     ->clearGraphs ();
        ui->pltResult_TwoCurve     ->clearGraphs ();
        ui->pltResult_Combined     ->clearGraphs ();
        ui->pltResult_FourFiveCurve->clearGraphs ();

        ui->pltResult_OneCurve     ->clearPlottables ();
        ui->pltResult_TwoCurve     ->clearPlottables ();
        ui->pltResult_Combined     ->clearPlottables ();
        ui->pltResult_FourFiveCurve->clearPlottables ();

        // если расчитано по схеме одной крвой, то отображение линий на соответствующем графике
        if (ProcessData_Result.Scheme == scheme_ONE_CURVE)
        {
            double p_max = 0.0, epsylon_max = 0.0;

            QCustomPlot *p_plt = ui->pltResult_OneCurve;

            // проход по всем образцам (экспериментам), участвующим в расчёте

            // для расчёта по методу "одной кривой" отображаются только графики
            // экспериментов (вернее даже, только один график эксперимента) с
            // замачиванием после нагружения
            bool found_experiment_soak_at_end = false;
            for (int used_exp_idx=0; used_exp_idx<ProcessData_Result.UsedExperiments.count(); used_exp_idx++)
            {
                // для расчёта "по одной кривой" используется только один
                // эксперимент, поэтому отображается только один график
                if (found_experiment_soak_at_end) break;

                if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied != TExperimentDataUsedInProcess::roleSoakAtEnd) continue;

                found_experiment_soak_at_end = true;

                QCPGraph *p_graph_p_epsylon;    // для отображения узловых точек графика в виде кружочков
                QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
                QVector <double> vec_p  ;
                QVector <double> vec_eps;
                QCPAxis *axis_p   = p_plt->xAxis;
                QCPAxis *axis_eps = p_plt->yAxis;
                p_graph_p_epsylon = p_plt->addGraph (axis_p, axis_eps);
                p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
                p_plt->addPlottable (p_curve_p_epsylon);

                vec_p  .clear ();
                vec_eps.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.count(); j++)
                {
                    if (j == 0)
                    {
                        vec_p  .append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.P_kPa       );
                        vec_eps.append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.epsylon_d_ed);
                    }

                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.P_kPa       ;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.epsylon_d_ed;
                    vec_p  .append (p      );
                    vec_eps.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_graph_p_epsylon->clearData ();
                p_graph_p_epsylon->setData (vec_p, vec_eps);
                p_curve_p_epsylon->clearData ();
                p_curve_p_epsylon->setData (vec_p, vec_eps);

                p_graph_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                p_graph_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

                // установка цвета графикам текущего эксперимента на диаграммах
                QPen   pen (QBrush(), 2);
                QColor color = ProcessData_Result.UsedExperiments.at(used_exp_idx).TrendColor;
                pen.setColor (color);
                p_graph_p_epsylon->setPen (pen);
                p_curve_p_epsylon->setPen (pen);

                // график исходных данных (для наглядности)
/*
                !!!ATT!!! - сейчас график исходных данных эксперимента не выводится, но
                            если потребуется, то этот фрагмент нужно будет раскомментировать

                QCPCurve *p_curve_p_epsylon_src;// для отображения линии графика исходных данных
                QVector <double> vec_p_src  ;
                QVector <double> vec_eps_src;
                p_curve_p_epsylon_src = new QCPCurve (axis_p, axis_eps);
                p_plt->addPlottable (p_curve_p_epsylon_src);

                vec_p_src  .clear ();
                vec_eps_src.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.count(); j++)
                {
                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).P_kPa       ;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).epsylon_d_ed;
                    vec_p_src  .append (p      );
                    vec_eps_src.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_curve_p_epsylon_src->clearData ();
                p_curve_p_epsylon_src->setData (vec_p_src, vec_eps_src);

                // установка цвета графику исходных данных текущего эксперимента
                QPen   pen_src (QBrush(), 2);
                QColor color_src = QColor (Qt::lightGray);
                pen_src.setColor (color_src);
                p_curve_p_epsylon_src->setPen (pen_src);
*/
            }

            p_plt->xAxis ->setRange (0.0, (p_max      *1.5));
            p_plt->yAxis ->setRange (0.0, (epsylon_max*1.5));

            p_plt->xAxis->setLabel ("Давление P, кПа    ."  );
            p_plt->yAxis->setLabel ("Отн. деформация ε    .");

            p_plt->replot ();
        }

        // если расчитано по схеме двух кривых, то отображение линий на соответствующем графике
        else if (ProcessData_Result.Scheme == scheme_TWO_CURVE)
        {
            double p_max = 0.0, epsylon_max = 0.0;

            QCustomPlot *p_plt = ui->pltResult_TwoCurve;

            // проход по всем образцам (экспериментам), участыующим в расчёте
            // для расчёта по методу "двух кривых" отображаются только графики
            // экспериментов с замачиванием после нагружения и с замачиванием
            // перед нагружением (по одному графику каждого типа)
            bool found_experiment_soak_at_end   = false;
            bool found_experiment_soak_at_begin = false;
            for (int used_exp_idx=0; used_exp_idx<ProcessData_Result.UsedExperiments.count(); used_exp_idx++)
            {
                if (found_experiment_soak_at_end && found_experiment_soak_at_begin) break;

                if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtEnd)
                {
                    if (found_experiment_soak_at_end) continue;
                    found_experiment_soak_at_end = true;
                }
                else if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtBegin)
                {
                    if (found_experiment_soak_at_begin) continue;
                    found_experiment_soak_at_begin = true;
                }
                else continue;
                if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleNotUsed) continue;
                if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleStub   ) continue;

                QCPGraph *p_graph_p_epsylon;    // для отображения узловых точек графика в виде кружочков
                QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
                QVector <double> vec_p  ;
                QVector <double> vec_eps;
                QCPAxis *axis_p   = p_plt->xAxis;
                QCPAxis *axis_eps = p_plt->yAxis;
                p_graph_p_epsylon = p_plt->addGraph (axis_p, axis_eps);
                p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
                p_plt->addPlottable (p_curve_p_epsylon);

                vec_p  .clear ();
                vec_eps.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.count(); j++)
                {
                    if (j == 0)
                    {
                        vec_p  .append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.P_kPa       );
                        vec_eps.append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.epsylon_d_ed);
                    }

                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.P_kPa       ;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.epsylon_d_ed;
                    vec_p  .append (p      );
                    vec_eps.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_graph_p_epsylon->clearData ();
                p_graph_p_epsylon->setData (vec_p, vec_eps);
                p_curve_p_epsylon->clearData ();
                p_curve_p_epsylon->setData (vec_p, vec_eps);

                p_graph_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                p_graph_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

                // установка цвета графикам текущего эксперимента на диаграммах
                QPen   pen (QBrush(), 2);
                QColor color = ProcessData_Result.UsedExperiments.at(used_exp_idx).TrendColor;
                pen.setColor (color);
                p_graph_p_epsylon->setPen (pen);
                p_curve_p_epsylon->setPen (pen);

                // график исходных данных (для наглядности)
/*
                !!!ATT!!! - сейчас график исходных данных эксперимента не выводится, но
                            если потребуется, то этот фрагмент нужно будет раскомментировать

                QCPCurve *p_curve_p_epsylon_src;// для отображения линии графика исходных данных
                QVector <double> vec_p_src  ;
                QVector <double> vec_eps_src;
                p_curve_p_epsylon_src = new QCPCurve (axis_p, axis_eps);
                p_plt->addPlottable (p_curve_p_epsylon_src);

                vec_p_src  .clear ();
                vec_eps_src.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.count(); j++)
                {
                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).P_kPa       ;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).epsylon_d_ed;
                    vec_p_src  .append (p      );
                    vec_eps_src.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_curve_p_epsylon_src->clearData ();
                p_curve_p_epsylon_src->setData (vec_p_src, vec_eps_src);

                // установка цвета графикау исходных данных текущего эксперимента
                QPen   pen_src (QBrush(), 2);
                QColor color_src = QColor (Qt::lightGray);
                pen_src.setColor (color_src);
                p_curve_p_epsylon_src->setPen (pen_src);
*/

                // Отрисовка графика EpsylonSL от P

                if (ProcessData_Result.EpsylonSl_P.count() > 0)
                {
                    QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
                    QVector <double> vec_p  ;
                    QVector <double> vec_eps;
                    p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
                    p_plt->addPlottable (p_curve_p_epsylon);

                    vec_p  .clear ();
                    vec_eps.clear ();
                    for (int i=0; i<ProcessData_Result.EpsylonSl_P.count(); i++)
                    {
                        double p       = ProcessData_Result.EpsylonSl_P.at(i).P_kPa;
                        double epsylon = ProcessData_Result.EpsylonSl_P.at(i).EpsylonSl_d_ed;
                        vec_p  .append (p      );
                        vec_eps.append (epsylon);

                        if (p       > p_max      ) p_max       = p      ;
                        if (epsylon > epsylon_max) epsylon_max = epsylon;
                    }

                    p_curve_p_epsylon->clearData ();
                    p_curve_p_epsylon->setData (vec_p, vec_eps);

                    // установка цвета графикам текущего эксперимента на диаграммах
                    QPen   pen (QBrush(), 2);
                    QColor color = QColor (Qt::red);
                    pen.setColor (color);
                    p_curve_p_epsylon->setPen (pen);
                }

                // Отрисовка линий расчёта Psl

                if (TVoidValueWork :: HasValue (ProcessData_Result.Psl_kPa))
                {
                    QCPGraph *p_graph_p_sl_vertical  ;    // вертикальная   линия от 0 до графика EpsylonSL в точке   P = Psl
                    QCPGraph *p_graph_p_sl_horizontal;    // горизонтальная линия от 0 до графика EpsylonSL на высоте EpsylonSL = 0.01

                    QVector <double> x;
                    QVector <double> y;

                    // создание вертикальной линии
                    x.clear ();    y.clear ();
                    x.append (ProcessData_Result.Psl_kPa); y.append (0.0 );
                    x.append (ProcessData_Result.Psl_kPa); y.append (0.01);
                    p_graph_p_sl_vertical = p_plt->addGraph (axis_p, axis_eps);
                    p_graph_p_sl_vertical->clearData ();
                    p_graph_p_sl_vertical->setData (x, y);

                    // создание горизонтальной линии
                    x.clear ();    y.clear ();
                    x.append (0.0                       ); y.append (0.01);
                    x.append (ProcessData_Result.Psl_kPa); y.append (0.01);
                    p_graph_p_sl_horizontal = p_plt->addGraph (axis_p, axis_eps);
                    p_graph_p_sl_horizontal->clearData ();
                    p_graph_p_sl_horizontal->setData (x, y);

                    // установка цвета графикам текущего эксперимента на диаграммах
                    QPen   pen (QBrush(), 2);
                    QColor color = QColor (Qt::red);
                    pen.setColor (color);
                    pen.setStyle (Qt::DashLine);
                    p_graph_p_sl_vertical->setPen (pen);
                    p_graph_p_sl_horizontal->setPen (pen);
                }

            }

            p_plt->xAxis ->setRange (0.0, (p_max      *1.5));
            p_plt->yAxis ->setRange (0.0, (epsylon_max*1.5));

            p_plt->xAxis->setLabel ("Давление P, кПа    ."  );
            p_plt->yAxis->setLabel ("Отн. деформация ε    .");

            p_plt->replot ();
        }

        // если расчитано по комбинированной схеме, то отображение линий на соответствующем графике
        // если расчитано по схеме четырёх-пяти кривых, то отображение линий на соответствующем графике
    }

    // открытие нужной вкладки в панели обобщённого
    // графика результатов в зависимости от схемы результирующего расчёта
    ShowResultProcessData_InDiagramm_OpenSchemePanel ();

    return;
}
/*------------------------------------------------------------------*/
/* \brief ShowResultProcessData_InDiagramm_OpenSchemePanel -        */
/* составная часть ShowResultProcessData_InDiagramm,                */
/* отвечает за открытие нужной вкладки в панели обобщённого         */
/* графика результатов в зависимости от схемы результирующего расчёта */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowResultProcessData_InDiagramm_OpenSchemePanel ()
{
    // по умолчанию схема не указана ...
    ui->stkDiagramms   ->setCurrentIndex (0);

    // собственно отображение данных в зависимости от схемы
    switch (ProcessData_Result.Scheme)
    {
        case scheme_ONE_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (1);
            break;
        case scheme_TWO_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (2);
            break;
        case scheme_COMBINED:
            ui->stkDiagramms   ->setCurrentIndex (3);
            break;
        case scheme_FOUR_FIVE_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (4);
            break;
        default:
            break;
    }
}
/*------------------------------------------------------------------*/
/* \brief ShowResultProcessData_InDiagramm_ForReport - отображение  */
/* результирующих данных в панели, предназначенной для              */
/* экспорта графика результатов в отчёт                             */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowResultProcessData_InDiagramm_ForReport ()
{
    // отображение данных в панели графиков
    {
        // первоначальная очистка графиков отображения результирующих данных
        ui->pltReport_OneCurve     ->clearGraphs ();
        ui->pltReport_TwoCurve     ->clearGraphs ();
        ui->pltReport_Combined     ->clearGraphs ();
        ui->pltReport_FourFiveCurve->clearGraphs ();

        ui->pltReport_OneCurve     ->clearPlottables ();
        ui->pltReport_TwoCurve     ->clearPlottables ();
        ui->pltReport_Combined     ->clearPlottables ();
        ui->pltReport_FourFiveCurve->clearPlottables ();

        QString report_pressure_unit_str  = "кПа";
        double  report_pressure_unit_coef =   1.0;
        if (Report_Plot_Format.Pressure_Unit_MPa)
        {
            report_pressure_unit_str  = "МПа";
            report_pressure_unit_coef = 0.001;
        }

        // включение/скрытие легенды в зависимости от выбранных настроек отчёта
        bool          legend_is_on = Report_Plot_Format.Legend;
        Qt::Alignment legend_align = Qt::AlignLeft |Qt::AlignTop;
        if (legend_is_on)
        {
            // Устанавливаем Легенду в нужный угол графика
            switch (Report_Plot_Format.LegendPos)
            {
                case reppltlegendposUpLeft   : legend_align = Qt::AlignLeft |Qt::AlignTop   ;    break;
                case reppltlegendposUpRight  : legend_align = Qt::AlignRight|Qt::AlignTop   ;    break;
                case reppltlegendposDownLeft : legend_align = Qt::AlignLeft |Qt::AlignBottom;    break;
                case reppltlegendposDownRight: legend_align = Qt::AlignRight|Qt::AlignBottom;    break;
                default                      : legend_align = Qt::AlignLeft |Qt::AlignTop   ;    break;
            }
        }

        // если рассчитано по схеме одной кривой, то отображение линий на соответствующем графике
        if (ProcessData_Result.Scheme == scheme_ONE_CURVE)
        {
            double p_max = 0.0, epsylon_max = 0.0;

            QCustomPlot *p_plt = ui->pltReport_OneCurve;

            QCPAxis *axis_p   = p_plt->xAxis;
            QCPAxis *axis_eps = p_plt->yAxis;
            p_plt->yAxis ->setRangeReversed (false);
            p_plt->xAxis ->setVisible (true );
            p_plt->xAxis2->setVisible (false);

            // проход по всем образцам (экспериментам), участвующим в расчёте

            // для расчёта по методу "одной кривой" отображаются только графики
            // экспериментов (вернее даже, только один график эксперимента) с
            // замачиванием после нагружения
            bool found_experiment_soak_at_end = false;
            for (int used_exp_idx=0; used_exp_idx<ProcessData_Result.UsedExperiments.count(); used_exp_idx++)
            {
                // для расчёта "по одной кривой" используется только один
                // эксперимент, поэтому отображается только один график
                if (found_experiment_soak_at_end) break;

                if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied != TExperimentDataUsedInProcess::roleSoakAtEnd) continue;

                found_experiment_soak_at_end = true;

                if (Report_Plot_Format.EpsylonDirection_Down)
                {
                    axis_p   = p_plt->xAxis2;
                    axis_eps = p_plt->yAxis;
                    p_plt->yAxis ->setRangeReversed (true);
                    p_plt->xAxis ->setVisible (false);
                    p_plt->xAxis2->setVisible (true );
                }

                QCPGraph *p_graph_p_epsylon;    // для отображения узловых точек графика в виде кружочков
                QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
                QVector <double> vec_p  ;
                QVector <double> vec_eps;

                p_graph_p_epsylon = p_plt->addGraph (axis_p, axis_eps);
                p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
                p_plt->addPlottable (p_curve_p_epsylon);

                p_graph_p_epsylon->removeFromLegend ();
                p_curve_p_epsylon->setName ("ε(p)");

                vec_p  .clear ();
                vec_eps.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.count(); j++)
                {
                    if (j == 0)
                    {
                        vec_p  .append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.P_kPa * report_pressure_unit_coef);
                        vec_eps.append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.epsylon_d_ed);
                    }

                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.P_kPa * report_pressure_unit_coef;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.epsylon_d_ed;
                    vec_p  .append (p      );
                    vec_eps.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_graph_p_epsylon->clearData ();
                p_graph_p_epsylon->setData (vec_p, vec_eps);
                p_curve_p_epsylon->clearData ();
                p_curve_p_epsylon->setData (vec_p, vec_eps);

                p_graph_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                p_graph_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

                // установка цвета графикам текущего эксперимента на диаграммах
                QPen   pen (QBrush(), 2);
                QColor color = ProcessData_Result.UsedExperiments.at(used_exp_idx).TrendColor;
                pen.setColor (color);
                p_graph_p_epsylon->setPen (pen);
                p_curve_p_epsylon->setPen (pen);

                // график исходных данных (для наглядности)
/*
                !!!ATT!!! - сейчас график исходных данных эксперимента не выводится, но
                            если потребуется, то этот фрагмент нужно будет раскомментировать

                QCPCurve *p_curve_p_epsylon_src;// для отображения линии графика исходных данных
                QVector <double> vec_p_src  ;
                QVector <double> vec_eps_src;
                p_curve_p_epsylon_src = new QCPCurve (axis_p, axis_eps);
                p_plt->addPlottable (p_curve_p_epsylon_src);

                vec_p_src  .clear ();
                vec_eps_src.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.count(); j++)
                {
                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).P_kPa       ;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).epsylon_d_ed;
                    vec_p_src  .append (p      );
                    vec_eps_src.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_curve_p_epsylon_src->clearData ();
                p_curve_p_epsylon_src->setData (vec_p_src, vec_eps_src);

                // установка цвета графику исходных данных текущего эксперимента
                QPen   pen_src (QBrush(), 2);
                QColor color_src = QColor (Qt::lightGray);
                pen_src.setColor (color_src);
                p_curve_p_epsylon_src->setPen (pen_src);
*/
            }

            axis_p  ->setRange (0.0, (p_max      *1.5));
            axis_eps->setRange (0.0, (epsylon_max*1.5));

//          axis_p  ->setLabel ("Давление P, кПа    ."  );
            axis_p  ->setLabel ("Давление P, " + report_pressure_unit_str  + "    ."  );
            axis_eps->setLabel ("Отн. деформация ε    .");

            p_plt->legend->setVisible (legend_is_on);
            if (legend_is_on) p_plt->axisRect()->insetLayout()->setInsetAlignment (0, legend_align);

            p_plt->replot ();
        }

        // если расчитано по схеме двух кривых, то отображение линий на соответствующем графике
        else if (ProcessData_Result.Scheme == scheme_TWO_CURVE)
        {
            double p_max = 0.0, epsylon_max = 0.0;

            QCustomPlot *p_plt = ui->pltReport_TwoCurve;

            QCPAxis *axis_p   = p_plt->xAxis;
            QCPAxis *axis_eps = p_plt->yAxis;
            p_plt->yAxis ->setRangeReversed (false);
            p_plt->xAxis ->setVisible (true );
            p_plt->xAxis2->setVisible (false);

            // проход по всем образцам (экспериментам), участвующим в расчёте
            // для расчёта по методу "двух кривых" отображаются только графики
            // экспериментов с замачиванием после нагружения и с замачиванием
            // перед нагружением (по одному графику каждого типа)
            bool found_experiment_soak_at_end   = false;
            bool found_experiment_soak_at_begin = false;
            for (int used_exp_idx=0; used_exp_idx<ProcessData_Result.UsedExperiments.count(); used_exp_idx++)
            {
                if (found_experiment_soak_at_end && found_experiment_soak_at_begin) break;

                bool it_is_experiment_soak_at_end   = false;
                bool it_is_experiment_soak_at_begin = false;

                if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtEnd)
                {
                    if (found_experiment_soak_at_end) continue;
                    found_experiment_soak_at_end = true;
                    it_is_experiment_soak_at_end = true;
                }
                else if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleSoakAtBegin)
                {
                    if (found_experiment_soak_at_begin) continue;
                    found_experiment_soak_at_begin = true;
                    it_is_experiment_soak_at_begin = true;
                }
                else continue;
                if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleNotUsed) continue;
                if (ProcessData_Result.UsedExperiments.at(used_exp_idx).RoleApplied == TExperimentDataUsedInProcess::roleStub   ) continue;

                if (Report_Plot_Format.EpsylonDirection_Down)
                {
                    axis_p   = p_plt->xAxis2;
                    axis_eps = p_plt->yAxis;
                    p_plt->yAxis ->setRangeReversed (true);
                    p_plt->xAxis ->setVisible (false);
                    p_plt->xAxis2->setVisible (true );
                }

                QCPGraph *p_graph_p_epsylon;    // для отображения узловых точек графика в виде кружочков
                QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
                QVector <double> vec_p  ;
                QVector <double> vec_eps;

                p_graph_p_epsylon = p_plt->addGraph (axis_p, axis_eps);
                p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
                p_plt->addPlottable (p_curve_p_epsylon);

                p_graph_p_epsylon->removeFromLegend ();
                if (it_is_experiment_soak_at_end  ) p_curve_p_epsylon->setName ("ε(p) замач. в конце");
                if (it_is_experiment_soak_at_begin) p_curve_p_epsylon->setName ("ε(p) предв. замач.");

                vec_p  .clear ();
                vec_eps.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.count(); j++)
                {
                    if (j == 0)
                    {
                        vec_p  .append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.P_kPa * report_pressure_unit_coef);
                        vec_eps.append (ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).Begin.epsylon_d_ed);
                    }

                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.P_kPa * report_pressure_unit_coef;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).DataForProc.at(j).End.epsylon_d_ed;
                    vec_p  .append (p      );
                    vec_eps.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_graph_p_epsylon->clearData ();
                p_graph_p_epsylon->setData (vec_p, vec_eps);
                p_curve_p_epsylon->clearData ();
                p_curve_p_epsylon->setData (vec_p, vec_eps);

                p_graph_p_epsylon->setLineStyle (QCPGraph::lsNone);    // убираем линии
                p_graph_p_epsylon->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, 4));    // формируем вид точек

                // установка цвета графикам текущего эксперимента на диаграммах
                QPen   pen (QBrush(), 2);
                QColor color = ProcessData_Result.UsedExperiments.at(used_exp_idx).TrendColor;
                pen.setColor (color);
                p_graph_p_epsylon->setPen (pen);
                p_curve_p_epsylon->setPen (pen);

                // график исходных данных (для наглядности)
/*
                !!!ATT!!! - сейчас график исходных данных эксперимента не выводится, но
                            если потребуется, то этот фрагмент нужно будет раскомментировать

                QCPCurve *p_curve_p_epsylon_src;// для отображения линии графика исходных данных
                QVector <double> vec_p_src  ;
                QVector <double> vec_eps_src;
                p_curve_p_epsylon_src = new QCPCurve (axis_p, axis_eps);
                p_plt->addPlottable (p_curve_p_epsylon_src);

                vec_p_src  .clear ();
                vec_eps_src.clear ();
                for (int j=0; j<ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.count(); j++)
                {
                    double p       = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).P_kPa       ;
                    double epsylon = ProcessData_Result.UsedExperiments.at(used_exp_idx).Obrazec.ExperimentData.at(j).epsylon_d_ed;
                    vec_p_src  .append (p      );
                    vec_eps_src.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }
                p_curve_p_epsylon_src->clearData ();
                p_curve_p_epsylon_src->setData (vec_p_src, vec_eps_src);

                // установка цвета графикау исходных данных текущего эксперимента
                QPen   pen_src (QBrush(), 2);
                QColor color_src = QColor (Qt::lightGray);
                pen_src.setColor (color_src);
                p_curve_p_epsylon_src->setPen (pen_src);
*/
            }
            // Отрисовка графика EpsylonSL от P

            if (ProcessData_Result.EpsylonSl_P.count() > 0)
            {
                QCPCurve *p_curve_p_epsylon;    // для отображения собственно линии графика
                QVector <double> vec_p  ;
                QVector <double> vec_eps;
                p_curve_p_epsylon = new QCPCurve (axis_p, axis_eps);
                p_plt->addPlottable (p_curve_p_epsylon);

                p_curve_p_epsylon->setName ("εsl(p)");

                vec_p  .clear ();
                vec_eps.clear ();
                for (int i=0; i<ProcessData_Result.EpsylonSl_P.count(); i++)
                {
                    double p       = ProcessData_Result.EpsylonSl_P.at(i).P_kPa * report_pressure_unit_coef;
                    double epsylon = ProcessData_Result.EpsylonSl_P.at(i).EpsylonSl_d_ed;
                    vec_p  .append (p      );
                    vec_eps.append (epsylon);

                    if (p       > p_max      ) p_max       = p      ;
                    if (epsylon > epsylon_max) epsylon_max = epsylon;
                }

                p_curve_p_epsylon->clearData ();
                p_curve_p_epsylon->setData (vec_p, vec_eps);

                // установка цвета графикам текущего эксперимента на диаграммах
                QPen   pen (QBrush(), 2);
                QColor color = QColor (Qt::red);
                pen.setColor (color);
                p_curve_p_epsylon->setPen (pen);
            }

            // Отрисовка линий расчёта Psl

            if (TVoidValueWork :: HasValue (ProcessData_Result.Psl_kPa))
            {
                QCPGraph *p_graph_p_sl_vertical  ;    // вертикальная   линия от 0 до графика EpsylonSL в точке   P = Psl
                QCPGraph *p_graph_p_sl_horizontal;    // горизонтальная линия от 0 до графика EpsylonSL на высоте EpsylonSL = 0.01

                QVector <double> x;
                QVector <double> y;

                // создание вертикальной линии
                x.clear ();    y.clear ();
                x.append (ProcessData_Result.Psl_kPa * report_pressure_unit_coef); y.append (0.0 );
                x.append (ProcessData_Result.Psl_kPa * report_pressure_unit_coef); y.append (0.01);
                p_graph_p_sl_vertical = p_plt->addGraph (axis_p, axis_eps);
                p_graph_p_sl_vertical->setName ("Psl");
                p_graph_p_sl_vertical->clearData ();
                p_graph_p_sl_vertical->setData (x, y);

                // создание горизонтальной линии
                x.clear ();    y.clear ();
                x.append (0.0                        * report_pressure_unit_coef); y.append (0.01);
                x.append (ProcessData_Result.Psl_kPa * report_pressure_unit_coef); y.append (0.01);
                p_graph_p_sl_horizontal = p_plt->addGraph (axis_p, axis_eps);
                p_graph_p_sl_horizontal->setName ("εsl = 0.01");
                p_graph_p_sl_horizontal->clearData ();
                p_graph_p_sl_horizontal->setData (x, y);

                // установка цвета графикам текущего эксперимента на диаграммах
                QPen   pen (QBrush(), 2);
                pen.setStyle (Qt::DashLine);
                QColor color;
                color = QColor::fromRgb (255, 69, 001);
                pen.setColor (color);
                p_graph_p_sl_vertical->setPen (pen);
                color = QColor::fromRgb (255, 21, 148);
                pen.setColor (color);
                p_graph_p_sl_horizontal->setPen (pen);
            }


            axis_p  ->setRange (0.0, (p_max      *1.5));
            axis_eps->setRange (0.0, (epsylon_max*1.5));

            axis_p  ->setLabel ("Давление P, кПа    ."  );
            axis_p  ->setLabel ("Давление P, " + report_pressure_unit_str + "    ."  );
            axis_eps->setLabel ("Отн. деформация ε    .");

            p_plt->legend->setVisible (legend_is_on);
            if (legend_is_on) p_plt->axisRect()->insetLayout()->setInsetAlignment (0, legend_align);

            p_plt->replot ();
        }

        // если расчитано по комбинированной схеме, то отображение линий на соответствующем графике
        // если расчитано по схеме четырёх-пяти кривых, то отображение линий на соответствующем графике
    }

/*
    // включение/скрытие легенды в зависимости от выбранных настроек отчёта
    if (Report_Plot_Format.Legend)
    {
        // Включаем Легенду графика (вариант без оттаивания)
        ui->pltReport_KPoristSigma->legend->setVisible (true );
        ui->pltReport_EpsylonMfP  ->legend->setVisible (true );
        ui->pltReport_EpsylonThP  ->legend->setVisible (true );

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
*/


    // открытие нужной вкладки в панели обобщённого
    // графика результатов в зависимости от схемы результирующего расчёта
    ShowResultProcessData_InDiagramm_OpenSchemePanel_ForReport ();

    return;
}
/*------------------------------------------------------------------*/
/* \brief ShowResultProcessData_InDiagramm_OpenSchemePanel_ForReport*/
/* это составная часть ShowResultProcessData_InDiagramm_ForReport,  */
/* отвечает за открытие нужной вкладки в панели экспорта обобщённого*/
/* графика результатов в отчёт (в зависимости от схемы              */
/* результирующего расчёта)                                         */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowResultProcessData_InDiagramm_OpenSchemePanel_ForReport ()
{
    // по умолчанию схема не указана ...
    ui->stkDiagramms   ->setCurrentIndex (0);

    // собственно отображение данных в зависимости от схемы
    switch (ProcessData_Result.Scheme)
    {
        case scheme_ONE_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (9);
            break;
        case scheme_TWO_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (10);
            break;
        case scheme_COMBINED:
            ui->stkDiagramms   ->setCurrentIndex (11);
            break;
        case scheme_FOUR_FIVE_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (12);
            break;
        default:
            break;
    }
}

/*------------------------------------------------------------------*/
/* \brief ShowOrHideProceesButtonPanel - показ/скрытие              */
/* панелей с кнопками перехода к расчётам                           */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowOrHideProceesEnterButtonPanel ()
{
    ui->grpMakeProcessButtons->hide ();
    ui->grpViewProcessButtons->hide ();

    if (ShowResult_MakeProcess_SubMode != submodeShowResult) return;

    if ((MainMode == mainmodeEdit) || (MainMode == mainmodeNew)) ui->grpMakeProcessButtons->setVisible (true );
    else                                                         ui->grpViewProcessButtons->setVisible (true );

    return;
}
/*------------------------------------------------------------------*/
/* показ общих кнопок  диалога Ok и Cancel или Close                */
/* (в зависимости от того, в каком режиме открыт диалог в целом -   */
/* с возможностью проведения и сохранения расчёта или только        */
/* просмотра расчёта, без его применения)                           */
/* Если никаких изменений обработки ещё не было сделано, то         */
/* кнопки Ok и Cancel тоже прячем, а показываем Close               */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowOrHideMainDialogButtons ()
{
    // первоначально скрываем кнопки
    ui->btnOk    ->hide ();
    ui->btnCancel->hide ();
    ui->btnClose ->hide ();

    // если окно находится в состоянии (подрежиме) показа
    // текущих результатов, то общие кнопки диалога отображаются
    if (ShowResult_MakeProcess_SubMode == submodeShowResult)
    {
        if (((MainMode == mainmodeNew) || (MainMode == mainmodeEdit)) && (ProcessData_Result != ProcessData_AtStart))
        {
            ui->btnOk    ->show ();
            ui->btnCancel->show ();
            ui->btnClose ->hide ();
        }
        else
        {
            ui->btnOk    ->hide ();
            ui->btnCancel->hide ();
            ui->btnClose ->show ();
        }
    }

    return;
}
/*------------------------------------------------------------------*/
/* \brief показ/скрытие кнопок Process_Apply, Process_Cancel и Process_Close, */
/* то есть, кнопок выхода из подрежима расчёта                      */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowOrHideProcessExitButtons ()
{
    // первоначально скрываем кнопки
    ui->btnProcessAll_Apply ->hide ();
    ui->btnProcessAll_Cancel->hide ();
    ui->btnProcessAll_Close ->hide ();

    // если окно находится в состоянии (подрежиме) расчёта
    // (или просмотра деталей существующего расчёта), то
    // кнопки отображаются
    if (0);
    else if (ShowResult_MakeProcess_SubMode == submodeMakeProcess)
    {
        ui->btnProcessAll_Apply ->show ();
        ui->btnProcessAll_Cancel->show ();
    }
    else if (ShowResult_MakeProcess_SubMode == submodeShowProcessDetails)
    {
        ui->btnProcessAll_Close ->show ();
    }

    return;
}
/*------------------------------------------------------------------*/
/* \brief показ/скрытие индикаторов того, что производится расчёт   */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowOrHideProcessSchemeIndicators ()
{
    // первоначально скрываем кнопки
    ui->picIsProcessing_OneCurve     ->hide ();
    ui->picIsProcessing_TwoCurve     ->hide ();
    ui->picIsProcessing_Combined     ->hide ();
    ui->picIsProcessing_FourFiveCurve->hide ();

    // если окно находится в соответствующем состоянии (подрежиме) расчёта
    // (или просмотра деталей существующего расчёта), то
    // кнопки отображаются
    if ((ShowResult_MakeProcess_SubMode == submodeMakeProcess       ) ||
        (ShowResult_MakeProcess_SubMode == submodeShowProcessDetails)  )
    {
        if (0);
        else if (ProcessData_Temp.Scheme == scheme_ONE_CURVE      ) ui->picIsProcessing_OneCurve     ->show ();
        else if (ProcessData_Temp.Scheme == scheme_TWO_CURVE      ) ui->picIsProcessing_TwoCurve     ->show ();
        else if (ProcessData_Temp.Scheme == scheme_COMBINED       ) ui->picIsProcessing_Combined     ->show ();
        else if (ProcessData_Temp.Scheme == scheme_FOUR_FIVE_CURVE) ui->picIsProcessing_FourFiveCurve->show ();
    }

    return;
}
/*------------------------------------------------------------------*/
/* \brief показ требуемой вкладки в панели диаграмм в               */
/* соответствии со схемой расчёта                                   */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: OpenProcessDiagramm ()
{
    // если текущее подсостояние - отображение
    // результирующих данных в панели обобщённого
    // графика результатов, то вместо открытия
    // вкладки расчёта, показывается текущий результат
    if (ShowResult_MakeProcess_SubMode == submodeShowResult)
    {
        ShowResultProcessData_InDiagramm ();
        return;
    }

    // открытие вкладки расчёта в соответствии со схемой
    switch (ProcessData_Temp.Scheme)
    {
        case scheme_ONE_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (5);
            break;
        case scheme_TWO_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (6);
            break;
        case scheme_COMBINED:
            ui->stkDiagramms   ->setCurrentIndex (7);
            break;
        case scheme_FOUR_FIVE_CURVE:
            ui->stkDiagramms   ->setCurrentIndex (8);
            break;
        default:
            ShowResultProcessData_InDiagramm ();    // если не выбран ни один из допустиых вариантов,
                                                    // возврат в просмотр результатов
            break;
    }
}
/*------------------------------------------------------------------*/
/* \brief SelectTrendColor - установка цвета графику выбранного образца */
/* \param inRowInObrazcyList - номер строки выбранного образца в списке */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: SelectTrendColor (int inRowInObrazcyList)
{
    // если окно находится в режиме только просмотра, то
    // замена цвета невозможна
    if (MainMode == mainmodeView) return;

    const int color_column = 0; // номер столбца в списке, где показан цвет

    bool color_is_changed = false;

    // выбирается новый цвет (с помощью вызова стандартного диалога
    // выбора цвета)
    QColor curr_color = ui->tblObrazcy->item(inRowInObrazcyList, color_column)->backgroundColor();
    QColor new_color  = QColorDialog::getColor (curr_color,this);
    if (new_color.isValid() && (new_color != curr_color)) color_is_changed = true ;

    if (color_is_changed)
    {
        ui->tblObrazcy->item(inRowInObrazcyList, color_column)->setBackgroundColor (new_color);

        QColor text_color = ContrastTextColor (new_color);
        ui->tblObrazcy->item(inRowInObrazcyList, color_column)->setForeground (QBrush(text_color));
    }
    else return;

    // если включен подрежим (состояние) просиотра текцщего расчёта,
    // то цвет меняется в текущем расчёте (если выбранный образец
    // используется (участвует в расчёте)
    if (ShowResult_MakeProcess_SubMode == submodeShowResult)
    {
        bool is_used = false;
        int  obrazec_id = pObrazcy->at(inRowInObrazcyList).ID;
        for (int i=0; i<ProcessData_Result.UsedExperiments.count(); i++)
        {
            if (ProcessData_Result.UsedExperiments.at(i).Obrazec.ID == obrazec_id)
            {
                is_used = true ;
                // установка нового цвета графику
                ProcessData_Result.UsedExperiments[i].TrendColor = new_color;
            }
        }
        // если установлен новый цвет, график нужно перерисовать
        if (is_used)
        {
            ShowResultProcessData_InDiagramm ();
            ShowOrHideMainDialogButtons      ();
        }
    }

    // если включен другой подрежим (состояние),
    // то цвет меняется в рабочем расчёте
    else
    {
        bool is_used = false;
        int  obrazec_id = pObrazcy->at(inRowInObrazcyList).ID;
        for (int i=0; i<ProcessData_Temp.UsedExperiments.count(); i++)
        {
            if (ProcessData_Temp.UsedExperiments.at(i).Obrazec.ID == obrazec_id)
            {
                is_used = true ;
                // установка нового цвета графику
                ProcessData_Temp.UsedExperiments[i].TrendColor = new_color;
            }
        }
        // если установлен новый цвет, график нужно перерисовать
        if (is_used)
        {
            switch (ProcessData_Temp.Scheme)
            {
                case scheme_ONE_CURVE      : MakeProcess_OneCurve_ShowDiagramm      (); break;
                case scheme_TWO_CURVE      : MakeProcess_TwoCurve_ShowDiagramm      (); break;
                case scheme_COMBINED       : MakeProcess_Combined_ShowDiagramm      (); break;
                case scheme_FOUR_FIVE_CURVE: MakeProcess_FourFiveCurve_ShowDiagramm (); break;
                default: break;
            }
        }
    }

    return;
}
/*------------------------------------------------------------------*/
/* \brief Отобразить сохранённые цвета графиков в списке образцов для     */
/* тех из них, которые используются в эксперименте                        */
/* \details По умолчанию в списке образцов задаются цвета, можно          */
/* сказать, случайным образом. Однако, впоследствии пользователь может    */
/* выбрать другие цвета. Эти изменения сохраняются в данных обработки.    */
/* Чтобы в следующий раз при показе данных обработки отобразить выбранные */
/* цвета и нужна эта функция.                                             */
/*------------------------------------------------------------------*/
void DialogProcessSlump :: ShowSavedColorsForUsedObrazcy ()
{
    // если список образцов ещё не был задан, выходим
    if (pObrazcy == 0) return;

    // если таблица со списком образцов почему-то вдруг не заполнена, то выход
    if (ui->tblObrazcy->rowCount() != pObrazcy->count()) return;

    const int color_column = 0; // номер столбца в списке, где показан цвет

    // данные обработки, из которой будут браться сохранённые цвета,
    // зависят от того, в каком подрежиме (состоянии) находится окно
    TProcessData_Slump *p_proc = 0;
    if (ShowResult_MakeProcess_SubMode == submodeShowResult) p_proc = &ProcessData_Result;
    else                                                     p_proc = &ProcessData_Temp  ;

    // проход по всем образцам в списке и, если они участвуют в обработке,
    // раскраска соответствующей ячейки списка. Раскрашиваться будет в тот цвет,
    // который знвчится в обработке как цвет графика этого образца
    for (int obr_idx=0; obr_idx<ui->tblObrazcy->rowCount(); obr_idx++)
    {
        int  obrazec_id = pObrazcy->at(obr_idx).ID;
        for (int i=0; i<ProcessData_Result.UsedExperiments.count(); i++)
        {
            if (p_proc->UsedExperiments.at(i).Obrazec.ID == obrazec_id)
            {
                // установка нового цвета
                QColor new_color = p_proc->UsedExperiments[i].TrendColor;
                ui->tblObrazcy->item(obr_idx, color_column)->setBackgroundColor (new_color);

                QColor text_color = ContrastTextColor (new_color);
                ui->tblObrazcy->item(obr_idx, color_column)->setForeground (QBrush(text_color));
            }
        }
    }

    return;
}
/*------------------------------------------------------------------*/
void DialogProcessSlump :: on_btnViewProc_clicked ()
{
    if (ProcessData_Temp.Scheme == scheme_ONE_CURVE)
    {
        // устанавливается подрежим "производится просмотр деталей расчёта"
        ShowResult_MakeProcess_SubMode = submodeShowProcessDetails;

        // показ требуемой вкладки в панели диаграмм в
        // соответствии со схемой расчёта
        OpenProcessDiagramm ();

        // показа блока с кнопками "произвести расчёт"
        // или "просмотреть подробности расчёта", то есть,
        // с кнопками входа в режим расчёта
        ShowOrHideProceesEnterButtonPanel ();

        // показ общих кнопок  диалога Ok и Cancel или Close
        // (в зависимости от того, в каком режиме открыт диалог в целом -
        // с возможностью проведения и сохранения расчёта или только
        // просмотра расчёта, без его применения)
        // Если никаких изменений обработки ещё не было сделано, то
        // кнопки Ok и Cancel тоже прячем, а показываем Close
        ShowOrHideMainDialogButtons ();

        // скрытие кнопок Process_Apply, Process_Cancel и Process_Close
        ShowOrHideProcessExitButtons ();

        // скрытие индикаторов того, что производится расчёт
        ShowOrHideProcessSchemeIndicators ();

        // Переотрисовка таблицы со списком образцов чтобы отобразить
        // признаки использования экспериментов.
        ShowUsingSignsInObrazcyList ();

        // отображение данных на графике расчёта
        MakeProcess_OneCurve_ShowDiagramm ();

        // заполнение таблицы текущих расчётных данных по ступеням нагружения
        MakeProcess_OneCurve_ShowTable ();

        // показ аременных результирующих данных (отдельных чисел, которые
        // не относятся к таблице)
        MakeProcess_OneCurve_ShowCurrValues ();

        return;
    }
    else if (ProcessData_Temp.Scheme == scheme_TWO_CURVE)
    {
        // устанавливается подрежим "производится просмотр деталей расчёта"
        ShowResult_MakeProcess_SubMode = submodeShowProcessDetails;

        // показ требуемой вкладки в панели диаграмм в
        // соответствии со схемой расчёта
        OpenProcessDiagramm ();

        // показа блока с кнопками "произвести расчёт"
        // или "просмотреть подробности расчёта", то есть,
        // с кнопками входа в режим расчёта
        ShowOrHideProceesEnterButtonPanel ();

        // показ общих кнопок  диалога Ok и Cancel или Close
        // (в зависимости от того, в каком режиме открыт диалог в целом -
        // с возможностью проведения и сохранения расчёта или только
        // просмотра расчёта, без его применения)
        // Если никаких изменений обработки ещё не было сделано, то
        // кнопки Ok и Cancel тоже прячем, а показываем Close
        ShowOrHideMainDialogButtons ();

        // скрытие кнопок Process_Apply, Process_Cancel и Process_Close
        ShowOrHideProcessExitButtons ();

        // скрытие индикаторов того, что производится расчёт
        ShowOrHideProcessSchemeIndicators ();

        // Переотрисовка таблицы со списком образцов чтобы отобразить
        // признаки использования экспериментов.
        ShowUsingSignsInObrazcyList ();

        // отображение данных на графике расчёта
        MakeProcess_TwoCurve_ShowDiagramm ();

        // заполнение таблицы текущих расчётных данных по ступеням нагружения
        MakeProcess_TwoCurve_ShowTable ();

        // показ аременных результирующих данных (отдельных чисел, которые
        // не относятся к таблице)
        MakeProcess_TwoCurve_ShowCurrValues ();

        return;
    }
}
/*------------------------------------------------------------------*/
