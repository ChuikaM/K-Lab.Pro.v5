/**
  ******************************************************************
  * @file    dlg_processslump.cpp
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 16.11.2021
  * @date    last update : 22.02.2022
  * @brief   K-Lab.Pro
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
/*------------------------------------------------------------------*/
void DialogProcessSlump :: on_spnCalcIntervalFrom_editingFinished ()
{
}
/*------------------------------------------------------------------*/
void DialogProcessSlump::on_spnCalcIntervalTo_editingFinished()
{
}
/*------------------------------------------------------------------*/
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

    argReportSlump.ProcessData = ProcessData_Result;
}
/*------------------------------------------------------------------*/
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

/*------------------------------------------------------------------*/

void DialogProcessSlump :: on_btnCalcAllOk_clicked ()
{
}
void DialogProcessSlump :: on_btnCalcAllOkTh_clicked ()
{
}

void DialogProcessSlump :: on_btnCalcAllCancel_clicked ()
{
}

void DialogProcessSlump :: on_btnCalcAllClose_clicked ()
{
}

void DialogProcessSlump::on_btnCalcAllCancelTh_clicked()
{
}
void DialogProcessSlump::on_btnCalcAllCloseTh_clicked()
{
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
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
