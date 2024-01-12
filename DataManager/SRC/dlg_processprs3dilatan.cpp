/**
  ******************************************************************
  * @file    dlg_processprs3dilatan.cpp
  * @author  ProgressGeo
  * @version 0.2
  * @date    first commit: ??.??.2021
  * @date    last update : 21.07.2021
  * @brief   LigaProc, plugin DataManager: диалог расчёта
  *          угла дилатансии при трёхосном сжатии
  * @details Реализация методов класса диалога
  *          DialogProcessPrs3DILATAN
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#include "dlg_processprs3dilatan.h"
#include "ui_dlg_processprs3dilatan.h"

#include "math_methods.h"
//#include "reportparamsdialog.h

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL

/*==================================================================*/
/*             методы класса DialogProcessPrs3DILATAN               */
/*==================================================================*/

/*------------------------------------------------------------------*/
/*                           конструктор                            */
/*------------------------------------------------------------------*/
DialogProcessPrs3DILATAN::DialogProcessPrs3DILATAN (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogProcessPrs3DILATAN)
{
    ui->setupUi(this);

    setWindowTitle ("Обработка данных эксперимента6");

    pMainObject = 0;
    pProbaDataModel = 0;
    Obrazcy.clear ();
    ExperimentDataOfObrazcyForUseInProcessing.clear ();
    pExperimentData = 0;
    ColorSelectCounter = -1;
    SelectedGraphForCalc = -1;

    GraphCalcTangentLine = 0;
    GraphCalcBasePoint_EpsylonV   = 0;
    GraphCalcBasePoint_Deviator [0] = 0;
    GraphCalcBasePoint_Deviator [1] = 0;

    GraphViewTangentLine = 0;
    GraphViewBasePoint_EpsylonV = 0;
//  GraphViewBasePoint_Deviator = 0;
    GraphViewBasePoint_Deviator [0] = 0;
    GraphViewBasePoint_Deviator [1] = 0;

    GraphReportTangentLine = 0;
    GraphReportBasePoint_EpsylonV = 0;
//  GraphReportBasePoint_Deviator = 0;
    GraphReportBasePoint_Deviator [0] = 0;
    GraphReportBasePoint_Deviator [1] = 0;

    MainMode = mainmodeView;
    CalcMode = calcmodeNoActive;

    UsingForProcess.clear ();

//  ReportFileName = "";

    QObject :: connect (ui->btnOk, SIGNAL(clicked()), this, SLOT(SlotApply()));

    // задаются названия осей графиков
    ui->pltViewEpsylon1Deviator->xAxis->setLabel ("Отн. вертикальная деформация ε1    .");
    ui->pltViewEpsylon1Deviator->yAxis->setLabel ("Девиатор напряжений Ϭ1-Ϭ3, кПа    ." );
    ui->pltViewEpsylon1EpsylonV->xAxis->setLabel ("Отн. вертикальная деформация ε1    .");
    ui->pltViewEpsylon1EpsylonV->yAxis->setLabel ("Отн. объёмная деформация εv    ."    );

    ui->pltReportEpsylon1Deviator->xAxis->setLabel ("Отн. вертикальная деформация ε1    .");
    ui->pltReportEpsylon1Deviator->yAxis->setLabel ("Девиатор напряжений Ϭ1-Ϭ3, кПа    ." );
    ui->pltReportEpsylon1EpsylonV->xAxis->setLabel ("Отн. вертикальная деформация ε1    .");
    ui->pltReportEpsylon1EpsylonV->yAxis->setLabel ("Отн. объёмная деформация εv    ."    );

    ui->pltCalcEpsylon1EpsylonVDeviator->xAxis ->setLabel ("Отн. вертикальная деформация ε1    .");
    ui->pltCalcEpsylon1EpsylonVDeviator->yAxis ->setLabel ("Отн. объёмная деформация εv    ." );
    ui->pltCalcEpsylon1EpsylonVDeviator->yAxis2->setLabel ("Девиатор напряжений Ϭ1-Ϭ3, кПа    .");
    ui->pltCalcEpsylon1EpsylonVDeviator->yAxis2->setVisible (true );


    // Управление разрешением выделения строк в списке образцов.
    // Изначально устанавливаем запрет на выделение ячеек таблицы
    // разрешение устанавливается позже, при переходе в режим расчёта.
    ui->tableWidget->setSelectionMode (QAbstractItemView::NoSelection);
    // Устанавливаем размер колонок по содержимому
    ui->tableWidget->resizeColumnsToContents ();
//  ui->tableWidget->setItemDelegate (new QSqlRelationalDelegate (ui->tableView));
    ui->tableWidget->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tableWidget->horizontalHeader()->setStretchLastSection (true);

    QObject :: connect (ui->tableWidget->selectionModel(), SIGNAL(selectionChanged(const QItemSelection, const QItemSelection)), this, SLOT(SlotSelectionChanged()));
    QObject :: connect (ui->tableWidget, SIGNAL(cellClicked(int,int)), this, SLOT(SlotOnTableClicked(int,int)));
    QObject :: connect (ui->pltCalcEpsylon1EpsylonVDeviator, SIGNAL(mousePress (QMouseEvent*)), this, SLOT(SlotPlotCalcMouseClick (QMouseEvent*)));
//  QObject :: connect (ui->pltCalcEpsylon1EpsylonVDeviator, SIGNAL(selectionChangedByUser ()), this, SLOT(SlotPlotCalcESelectChanged ()));

//  SetFCE_FC_E (fce_fc_eMODE_FCE);
    SomePrepare ();

//  ui->spnDilatan->setEnabled (false);
//  ui->spnPuasson->setEnabled (false);

    ui->btnTest1->setVisible (false);

    // первоначальная установка параметров расчёта
    CalcManAutoMode = macalcmodeAUTO;
/*
    CalcManual_Point1_Sigma1   = 0.0;
    CalcManual_Point2_Sigma1   = 0.0;
    CalcManual_Point1_Deviator = 0.0;
    CalcManual_Point2_Deviator = 0.0;
    CalcManual_Point1_Epsylon1 = 0.0;
    CalcManual_Point2_Epsylon1 = 0.0;
    CalcManual_Point1_EpsylonV = 0.0;
    CalcManual_Point2_EpsylonV = 0.0;
*/
    CalcPointsP1P2Clear ();

    FlagTangentLineParams_IsUnknown            = true ;
    FlagBasePointLineParams_EpsylonV_IsUnknown = true ;
    FlagBasePointLineParams_Deviator_IsUnknown = true ;

    // первоначальное скрытие параметров расчёта
    HideCalcParams ();

    // режим использования нажатия мышки на графике обычный - выбор кривой для расчёта
    MouseClickOnGraphMode = 0;
    // для возможности отмечать мышью точки на графике:
    pGraphTracer = new QCPItemTracer (ui->pltCalcEpsylon1EpsylonVDeviator);
    QPen crosshair_pen;
    crosshair_pen.setColor (Qt::black);
    crosshair_pen.setStyle (Qt::DashDotLine);
    pGraphTracer->setPen (crosshair_pen);

    // снятие признаков "отображать линии, иллюстрирующие расчёты"
    ui->chkShowCalcLines->setChecked (false);

    ui->rbtCalcParams_Auto  ->setChecked (true );
    ui->rbtCalcParams_Manual->setChecked (false);

    flagIn_on_rbtCalcParams_Auto_clicked   = false;
    flagIn_on_rbtCalcParams_Manual_clicked = false;

    CFG_FillUnloadParts_HiRatio = 0.60;
    CFG_FillUnloadParts_LoRatio = 0.35;
    CFG_UnReloadCross_FindStartRatio = 0.20;

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);

    // настройка вывода графиков для отчёта
    Report_Plot_Format.Pressure_Unit_MPa     = false;
    Report_Plot_Format.Pressure_Precision    = 0;
    Report_Plot_Format.EpsylonDirection_Down = false;

    // !!!ATT!!!
    // Панель работы с отчётами скрыта, все её функции теперь
    // перенесены из этого диалога обработки данных в главноe
    // окно, в контекстноe меню.
    // Следующим шагом будет полное удаление панели из этого
    // диалога, а также всего, что на неё ссылается
    ui->grpReport->setVisible (false);
}

/*------------------------------------------------------------------*/
/*                            деструктор                            */
/*------------------------------------------------------------------*/
DialogProcessPrs3DILATAN::~DialogProcessPrs3DILATAN()
{
    delete ui;
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SetMainObject (TDataManager *argpMainObject)
{
    // инициализируется ссылка на DataManager (она пригодится много раз)
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    // инициализируется элемент, предназначенный для считывания данных экспериментов из хранилища
    pExperimentData = new TExperimentData_Prs3 (0);
//  pExperimentData->SetDBDirName (pMainObject->GetDBDirPath());
    pExperimentData->SetFileArchieveDirName (pMainObject->GetFileArchieveDirPath());
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SomePrepare ()
{
    ui->lblTitleDilatan->setVisible (true );
//  ui->spnDilatan->setVisible (true );
    ui->lblDilatan->setVisible (true );
    ui->lblUnitsDilatan->setVisible (true );
    ui->lblUnitsDilatan->setVisible (true );

    ui->grpSigmaEpsylon_3->setVisible (true );

    if (ui->tableWidget->columnCount() > 3)
    {
        ui->tableWidget->setColumnHidden (1, true );
        ui->tableWidget->setColumnHidden (2, false);
    }
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SetProbaDataModel (QAbstractItemModel *pModel)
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
    ExperimentDataOfObrazcyForUseInProcessing.clear ();
    int obrazcy_count = pProbaDataModel->data (QModelIndex(), pdrltypeGET_OBRAZCY_COUNT).toInt();

//  UsingForFiC.clear ();
    UsingForProcess.clear ();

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
        TExperimentDataOfOneObrazecForUseInProcessing process_data_for_obrazec;
        ClearProcessDataForOneObrazec (&process_data_for_obrazec);
        GetExperimentDataForObrazec (i, &process_data_for_obrazec);
        ExperimentDataOfObrazcyForUseInProcessing.append (process_data_for_obrazec);

        UsingForProcess.append (false);
    }

    // создание столбцов в таблице данных
    ui->tableWidget->setColumnCount (4);
    // формирование заголовков таблицы данных
    QTableWidgetItem *newItem0 = new QTableWidgetItem(QString("№"));
    ui->tableWidget->setHorizontalHeaderItem (0, newItem0);
    QTableWidgetItem *newItem1 = new QTableWidgetItem(QString("φ, c"));
    ui->tableWidget->setHorizontalHeaderItem (1, newItem1);
    QTableWidgetItem *newItem2 = new QTableWidgetItem(QString("e"));
    ui->tableWidget->setHorizontalHeaderItem (2, newItem2);
    QTableWidgetItem *newItem3 = new QTableWidgetItem(QString("Образец"));
    ui->tableWidget->setHorizontalHeaderItem (3, newItem3);

    // скрываем вертикальный заголовок
    ui->tableWidget->verticalHeader()->setHidden (true);
    // делаем первые три столбца минимальной ширины
    ui->tableWidget->horizontalHeader()->resizeSection (0, 40);
    ui->tableWidget->horizontalHeader()->resizeSection (1, 40);
    ui->tableWidget->horizontalHeader()->resizeSection (2, 40);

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
                p_item[col] = new QTableWidgetItem (val);
                QColor backcolor = AutoColorForTrend ();
                QColor textcolor = ContrastTextColor (backcolor);
                p_item[col]->setBackground (QBrush(backcolor));
                p_item[col]->setForeground (QBrush(textcolor));
                ui->tableWidget->setItem (i, col, p_item[col]);
                ui->tableWidget->item(i, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
            }

            // столбец 1 - чекбокс, показывающий, используется ли данный
            //             образец в расчёте значений φ, c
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

            // столбец 3 - краткое обозначение образца
            else if (col == 3)
            {
                val = QString::number (Obrazcy.at(i).OBRAZEC_NO) + ": " +
                      "Ϭ3 = " + QString::number (ExperimentDataOfObrazcyForUseInProcessing.at(i).Sigma3) +
                      "    " + Obrazcy.at(i).DESCRIPTION;
                p_item[col] = new QTableWidgetItem (val);
                TDBTableRecordObrazec obr = Obrazcy.at(i);
                bool is_experiment_data = obr.PRS3_IS_EXPERIMENT_DATA ();
//              if (Obrazcy.at(i).PRS3_IS_EXPERIMENT_DATA)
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
    SetActiveCalcMode (calcmodeNoActive);
}
/*------------------------------------------------------------------*/
//void DialogProcessPrs3EUR :: GetProbaDataModel (QAbstractItemModel *pModel)
QAbstractItemModel * DialogProcessPrs3DILATAN :: GetProbaDataModel ()
{
    return pProbaDataModel;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SetData (TDBTableProcess_Prs3 &argProcessData)
{
    ProcessData = argProcessData;
//  if (ProcessData == 0) return;

    NewCalcVal_Dilatan = argProcessData.Dilatan;

    // # Если расчёт уже был сделан и для него известны точки для построения
    //   расчётных линий, то считываем их и находим по ним координаты графика
    double p1_sigma1, p1_deviator, p1_eps1, p1_epsv;
    double p2_sigma1, p2_deviator, p2_eps1, p2_epsv;

    p1_sigma1   = argProcessData.Get_DilatanRangeP1_Sigma1   ();
    p2_sigma1   = argProcessData.Get_DilatanRangeP2_Sigma1   ();
    p1_deviator = argProcessData.Get_DilatanRangeP1_Deviator ();
    p2_deviator = argProcessData.Get_DilatanRangeP2_Deviator ();
    p1_eps1     = argProcessData.Get_DilatanRangeP1_Epsylon1 ();
    p2_eps1     = argProcessData.Get_DilatanRangeP2_Epsylon1 ();
    p1_epsv     = argProcessData.Get_DilatanRangeP1_EpsylonV ();
    p2_epsv     = argProcessData.Get_DilatanRangeP2_EpsylonV ();

    CalcPointsP1P2Clear ();

    // первоначально устанавливаем признак отсутствия достаточной
    // информации для построения линий, иллюстрирующих расчёт
    FlagTangentLineParams_IsUnknown            = true ;    // признак того, имеется ли существующий расчёт и достаточно ли в нем данных для отображения касательной к графику
    FlagBasePointLineParams_EpsylonV_IsUnknown = true ;    // признак того, имеется ли существующий расчёт и достаточно ли в нем данных для отображения базовой точки на графике EpsylonV от Epsylon1
    FlagBasePointLineParams_Deviator_IsUnknown = true ;    // признак того, имеется ли существующий расчёт и достаточно ли в нем данных для отображения базовой точки на графике Deviator от Epsylon1

    // ## Определение наличия параметров для отображения базовой
    // (опорной) точки на диаграмме EpsylonV от Epsylon1

    // Для этого отображения достаточно знать значения EpsylonV и Epsylon1
    // в точке расчёта (для дилатансии она хранится в базе как точка 1)
    if ((TVoidValueWork::HasValue(p1_eps1)) && (TVoidValueWork::HasValue(p1_epsv)))
    {
        CalcManual_Point1_Epsylon1 = p1_eps1  ;
        CalcManual_Point1_EpsylonV = p1_epsv  ;
        // сбрасываем признак отсутствия достаточной
        // информации для построения
        FlagBasePointLineParams_EpsylonV_IsUnknown = false;
    }

    // ## Определение наличия параметров для отображения базовой
    // (опорной) точки на диаграмме Deviator от Epsylon1.

    // Для этого отображения достаточно знать значения EpsylonV и Deviator
    // в точке расчёта (для дилатансии она хранится в базе как точка 1)
    if ((TVoidValueWork::HasValue(p1_eps1)) && (TVoidValueWork::HasValue(p1_deviator)))
    {
        CalcManual_Point1_Sigma1   = p1_sigma1  ;
        CalcManual_Point1_Deviator = p1_deviator;
        // сбрасываем признак отсутствия достаточной
        // информации для построения
        FlagBasePointLineParams_Deviator_IsUnknown = false;
    }

    // ## Расчёт k_a, k_b и из них CalcEtangentCoefB по значениям
    // CalcEtangentManual_Point1_Epsylon1,  CalcEtangentManual_Point1_EpsylonV
    // CalcEtangentManual_Point2_Epsylon1 и CalcEtangentManual_Point2_EpsylonV
    if (!FlagBasePointLineParams_EpsylonV_IsUnknown && (TVoidValueWork::HasValue(p2_eps1)) && (TVoidValueWork::HasValue(p2_epsv)))
    {
        double dx = (p2_eps1 - p1_eps1);
//      double dy = (p2_epsv - p1_epsv);

        // если точки не отличаются по координате x (epsylon1), то
        // расчёт невозможен
        if (fabs (dx) > 1.0e-5)
        {
            CalcManual_Point2_Sigma1   = p2_sigma1;
            CalcManual_Point2_Deviator = p2_deviator;
            CalcManual_Point2_Epsylon1 = p2_eps1  ;
            CalcManual_Point2_EpsylonV = p2_epsv  ;

            // сбрасываем признак отсутствия достаточной
            // информации для построения касательной линии
            FlagTangentLineParams_IsUnknown = false;
        }
    }

    // отображение введённых расчётных данных
    SlotShowProcessedData ();

    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: GetData (TDBTableProcess_Prs3 &argProcessData)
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
void DialogProcessPrs3DILATAN :: SlotShowProcessedData ()
{   /*
VAR: */
    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;

    // графика параметров для использования их на графиках
    double deviator_0 = 0.0, deviator_k = 0.0; // граниуы девиатора
    double sigma1_0   = 0.0, sigma1_k   = 0.0; // границы Sigma1
    double epsylon1_0 = 0.0, epsylon1_k = 0.0; // границы параметра Epsylon1
    double epsylonv_0 = 0.0, epsylonv_k = 0.0; // границы параметра EpsylonV

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

    bool used_flag;
    int  used_count = 0;

    QCPCurve *p_view_curve_epsylon1_deviator = 0;
    QCPCurve *p_view_curve_epsylon1_epsylonv = 0;
    QCPCurve *p_rep_curve_epsylon1_deviator  = 0;
    QCPCurve *p_rep_curve_epsylon1_epsylonv  = 0;

    QVector <double> gr_scaled_data_deviator;
    QVector <double> gr_scaled_data_sigma1  ;
/*
    double for_gr_rep_deveps_epsylon1_min = 0.0;
    double for_gr_rep_deveps_epsylon1_max = 0.0;
    double for_gr_rep_deveps_epsylonv_min = 0.0;
    double for_gr_rep_deveps_epsylonv_max = 0.0;
    double for_gr_rep_deveps_deviator_min = 0.0;
    double for_gr_rep_deveps_deviator_max = 0.0;
*/
    double  report_pressure_unit_coef = 1.0;
    QString report_pressure_unit_str  = "кПа";

BEGIN:

//  if (ProcessData == 0) return;

    if (Report_Plot_Format.Pressure_Unit_MPa)
    {
        report_pressure_unit_str  = "МПа";
        report_pressure_unit_coef = 0.001;
    }

    // отображение рассчитанных значений
//  ui->spnDilatan->setValue (ProcessData.Eur);
    ui->lblDilatan->setText (QString::number(ProcessData.Dilatan));

    // первоначально очищаем графики
    ui->pltViewEpsylon1Deviator->clearGraphs     ();
    ui->pltViewEpsylon1Deviator->clearPlottables ();

    ui->pltReportEpsylon1Deviator->clearGraphs     ();
    ui->pltReportEpsylon1Deviator->clearPlottables ();

    ui->pltViewEpsylon1EpsylonV->clearGraphs     ();
    ui->pltViewEpsylon1EpsylonV->clearPlottables ();

    ui->pltReportEpsylon1EpsylonV->clearGraphs     ();
    ui->pltReportEpsylon1EpsylonV->clearPlottables ();

    ui->pltCalcEpsylon1EpsylonVDeviator->clearGraphs     ();
    ui->pltCalcEpsylon1EpsylonVDeviator->clearPlottables ();

    // первоначальноe очищение признаков образцов "используется для расчёта"
    for (int i=0; (i<Obrazcy.count()) && (i<UsingForProcess.count()); i++) {UsingForProcess [i] = false;}

    // проход по всем образцам (экспериментам)
    for (int i=0; i<Obrazcy.count(); i++)
    {
        // простановка образцам галочек "использован при расчёте"

        used_flag = false;
        int  obrazec_idx = Obrazcy.at(i).ID;
        // проверка, используется ли данный образец при расчёте
    // !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
//      if (obrazec_idx == ProcessData.USED_EXP_ID_DILATAN) used_flag = true;
        if (obrazec_idx == ProcessData.USED_EXP_DILATAN.ExpID) used_flag = true;
        // заполнение признака использования данного образца в расчёте
        ExperimentDataOfObrazcyForUseInProcessing[i].UsedInProcFlag = used_flag;
        // Отображения на чекбоксе признака использования в расчёте
        QWidget *e_item = ui->tableWidget->cellWidget (i, 2);
        if (!e_item) continue;
        QLabel *e_label = qobject_cast <QLabel*> (e_item->layout()->itemAt(0)->widget());
        if (!e_label) continue;
        e_label->setText (used_flag ? "YES" : " - ");
        e_label->setPixmap (used_flag ? QPixmap(":/PICS/Ok_2.png").scaled(QSize(25,25)) : QPixmap(":/PICS/void_02_m.png").scaled(QSize(25,25)));
        if ((!used_flag)) continue;

        // масштабирование данных графиков, попадающих в отчёт в соответствии c имеющимися настройками
        gr_scaled_data_sigma1  .clear ();
        gr_scaled_data_deviator.clear ();
        for (int j=0; j<ExperimentDataOfObrazcyForUseInProcessing.at(i).Deviator.count(); j++) gr_scaled_data_deviator.append (ExperimentDataOfObrazcyForUseInProcessing.at(i).Deviator [j] * report_pressure_unit_coef);
        for (int j=0; j<ExperimentDataOfObrazcyForUseInProcessing.at(i).Sigma1  .count(); j++) gr_scaled_data_sigma1  .append (ExperimentDataOfObrazcyForUseInProcessing.at(i).Sigma1   [j] * report_pressure_unit_coef);

        if (used_flag) used_count ++ ;

        // создание графиков диаграмм
        if (used_flag)
        {
            // Панель просмотра: график девиатора от отн. вертикальной деформации
            p_view_curve_epsylon1_deviator = new QCPCurve (ui->pltViewEpsylon1Deviator->xAxis, ui->pltViewEpsylon1Deviator->yAxis);
            ui->pltViewEpsylon1Deviator->addPlottable (p_view_curve_epsylon1_deviator);
            p_view_curve_epsylon1_deviator->clearData ();
            p_view_curve_epsylon1_deviator->setData (ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1, gr_scaled_data_deviator);

            // Панель просмотра: график отн. объёмной деформации от отн. вертикальной деформации
            p_view_curve_epsylon1_epsylonv = new QCPCurve (ui->pltViewEpsylon1EpsylonV->xAxis, ui->pltViewEpsylon1EpsylonV->yAxis);
            ui->pltViewEpsylon1EpsylonV->addPlottable (p_view_curve_epsylon1_epsylonv);
            p_view_curve_epsylon1_epsylonv->clearData ();
            p_view_curve_epsylon1_epsylonv->setData (ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1, ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonV);
            ui->pltViewEpsylon1EpsylonV->yAxis->setRangeReversed (true );

//          if (!Report_Plot_Format.EpsylonDirection_Down) Это условие оставлено здесь для примера, в других видах расчёта оно может использоваться
            if (true) // Для расчёта дилатансии (в отличии от других) направление осей в ГОСТ такое жа, как при просмотре в нашей программе, то есть,
                      // девиатор направлен вверх, деформация вправо, поэтому при формировании отчёта график так и выводится, без поворота
            {
                // Панель отчёта: график девиатора от отн. вертикальной деформации
                p_rep_curve_epsylon1_deviator = new QCPCurve (ui->pltReportEpsylon1Deviator->xAxis, ui->pltReportEpsylon1Deviator->yAxis);
                ui->pltReportEpsylon1Deviator->addPlottable (p_rep_curve_epsylon1_deviator);
                p_rep_curve_epsylon1_deviator->clearData ();
                p_rep_curve_epsylon1_deviator->setData (ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1, gr_scaled_data_deviator);

                ui->pltReportEpsylon1Deviator->yAxis ->setRangeReversed (false);
                ui->pltReportEpsylon1Deviator->xAxis ->setVisible (true );
                ui->pltReportEpsylon1Deviator->xAxis2->setVisible (false);
            }
            else
            {
                // Панель отчёта: график девиатора от отн. вертикальной деформации
                p_rep_curve_epsylon1_deviator = new QCPCurve (ui->pltReportEpsylon1Deviator->xAxis2, ui->pltReportEpsylon1Deviator->yAxis);
                ui->pltReportEpsylon1Deviator->addPlottable (p_rep_curve_epsylon1_deviator);
                p_rep_curve_epsylon1_deviator->clearData ();
                p_rep_curve_epsylon1_deviator->setData (gr_scaled_data_deviator, ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1);

                ui->pltReportEpsylon1Deviator->yAxis ->setRangeReversed (true);
                ui->pltReportEpsylon1Deviator->xAxis ->setVisible (false);
                ui->pltReportEpsylon1Deviator->xAxis2->setVisible (true );
            }

            // Панель отчёта: график отн. объёмной деформации от отн. вертикальной деформации
            p_rep_curve_epsylon1_epsylonv = new QCPCurve (ui->pltReportEpsylon1EpsylonV->xAxis, ui->pltReportEpsylon1EpsylonV->yAxis);
            ui->pltReportEpsylon1EpsylonV->addPlottable (p_rep_curve_epsylon1_epsylonv);
            p_rep_curve_epsylon1_epsylonv->clearData ();
            p_rep_curve_epsylon1_epsylonv->setData (ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1, ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonV);
            ui->pltReportEpsylon1EpsylonV->yAxis->setRangeReversed (true );
        }

        // уточнение границ графика диаграммы Напряжение-Деформация
        if (used_flag)
        {
            if (ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1Max > epsylon1_k) epsylon1_k = ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1Max;
            if (ExperimentDataOfObrazcyForUseInProcessing.at(i).DeviatorMax > deviator_k) deviator_k = ExperimentDataOfObrazcyForUseInProcessing.at(i).DeviatorMax;
            if (ExperimentDataOfObrazcyForUseInProcessing.at(i).Sigma1Max   > sigma1_k  ) sigma1_k   = ExperimentDataOfObrazcyForUseInProcessing.at(i).Sigma1Max  ;
            if (ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonVMax > epsylonv_k) epsylonv_k = ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonVMax;
            if (ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonVMin < epsylonv_0) epsylonv_0 = ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonVMin;
        }

        // установка цвета графикам текущего эксперимента на диаграммах Кулона-Мора и Напряжение-Деформация
        QPen   pen (QBrush(), 2);
        QColor color = ui->tableWidget->item (i, 0)->backgroundColor ();
        pen.setColor (color);

        if (/*used_flag     &&*/ (p_view_curve_epsylon1_deviator != 0)) p_view_curve_epsylon1_deviator->setPen (pen);
        if (/*true          &&*/ (p_rep_curve_epsylon1_deviator  != 0)) p_rep_curve_epsylon1_deviator ->setPen (pen);
        if (/*used_flag     &&*/ (p_view_curve_epsylon1_epsylonv != 0)) p_view_curve_epsylon1_epsylonv->setPen (pen);
        if (/*true          &&*/ (p_rep_curve_epsylon1_epsylonv  != 0)) p_rep_curve_epsylon1_epsylonv ->setPen (pen);

        if (UsingForProcess.count() < (i-1)) UsingForProcess.append (used_flag);
        else                                 UsingForProcess [i] = used_flag;

    } // конец цикла по всем выбранным экспериментам

    // Панель просмотра: график девиатора от отн. вертикальной деформации
    ui->pltViewEpsylon1Deviator->xAxis->setRange (epsylon1_0, (epsylon1_k*1.5));
    ui->pltViewEpsylon1Deviator->yAxis->setRange (deviator_0, (deviator_k*1.5));
    ui->pltViewEpsylon1Deviator->replot ();

    // Панель просмотра: график отн. объёмной деформации от отн. вертикальной деформации
    ui->pltViewEpsylon1EpsylonV->xAxis->setRange (epsylon1_0, (epsylon1_k*1.5));
    ui->pltViewEpsylon1EpsylonV->yAxis->setRange (epsylonv_0, (epsylonv_k*1.5));
    ui->pltViewEpsylon1EpsylonV->replot ();

//  if (!Report_Plot_Format.EpsylonDirection_Down) Это условие оставлено здесь для примера, в других видах расчёта оно может использоваться
    if (true) // Для расчёта дилатансии (в отличии от других) направление осей в ГОСТ такое жа, как при просмотре в нашей программе, то есть,
              // девиатор направлен вверх, деформация вправо, поэтому при формировании отчёта график так и выводится, без поворота
    {
        // Панель отчёта: график девиатора от отн. вертикальной деформации
        ui->pltReportEpsylon1Deviator->xAxis ->setRange (epsylon1_0, (epsylon1_k*1.5));
        ui->pltReportEpsylon1Deviator->yAxis ->setRange ((deviator_0 * report_pressure_unit_coef     ),
                                                         (deviator_k * report_pressure_unit_coef*1.05));
        ui->pltReportEpsylon1Deviator->xAxis ->setLabel (".    Отн. вертикальная деформация ε1    .");
        ui->pltReportEpsylon1Deviator->yAxis ->setLabel (QString(". Девиатор напряж. Ϭ1-Ϭ3, ") + report_pressure_unit_str + QString(" ."));
    }
    else
    {
        // Панель отчёта: график девиатора от отн. вертикальной деформации
        ui->pltReportEpsylon1Deviator->yAxis ->setRange (epsylon1_0, (epsylon1_k*1.5));
        ui->pltReportEpsylon1Deviator->xAxis2->setRange ((deviator_0 * report_pressure_unit_coef     ),
                                                         (deviator_k * report_pressure_unit_coef*1.05));
        ui->pltReportEpsylon1Deviator->yAxis ->setLabel (".    Отн. верт. деформация ε1    .");
        ui->pltReportEpsylon1Deviator->xAxis2->setLabel (QString(".    Девиатор напряжений Ϭ1-Ϭ3, ") + report_pressure_unit_str + QString("    ."));
    }
    ui->pltReportEpsylon1Deviator->replot ();

    // Панель отчёта: график отн. объёмной деформации от отн. вертикальной деформации
    ui->pltReportEpsylon1EpsylonV->xAxis->setRange (epsylon1_0, (epsylon1_k*1.5));
    ui->pltReportEpsylon1EpsylonV->yAxis->setRange (epsylonv_0, (epsylonv_k*1.5));
    ui->pltReportEpsylon1EpsylonV->replot ();

    // # отрисовка линий вспомогательных построений, отображающих
    //   ход расчёта (если расчёт уже был сделан)
    if (used_count >= 1)
    {
        // ## отрисовка для отображения базовой точки на графике EpsylonV от Epsylon1
        if (!FlagBasePointLineParams_EpsylonV_IsUnknown)
        {
            // вертикальная линия от горизонтальной оси к опорной точке
            QVector <double> e_x(2), e_y(2);
            e_x[0] = CalcManual_Point1_Epsylon1;
            e_x[1] = e_x[0];
            e_y[0] = 0.0;
            e_y[1] = CalcManual_Point1_EpsylonV;

            if (GraphViewBasePoint_EpsylonV) ui->pltViewEpsylon1EpsylonV->removeGraph (GraphViewBasePoint_EpsylonV);
            GraphViewBasePoint_EpsylonV = ui->pltViewEpsylon1EpsylonV->addGraph ();
            GraphViewBasePoint_EpsylonV->setData (e_x, e_y);
            GraphViewBasePoint_EpsylonV->setPen (QColor(Qt::darkGray));
            ui->pltViewEpsylon1EpsylonV->replot ();

            if (GraphReportBasePoint_EpsylonV) ui->pltReportEpsylon1EpsylonV->removeGraph (GraphReportBasePoint_EpsylonV);
            GraphReportBasePoint_EpsylonV = ui->pltReportEpsylon1EpsylonV->addGraph ();
            GraphReportBasePoint_EpsylonV->setData (e_x, e_y);
            GraphReportBasePoint_EpsylonV->setPen (QColor(Qt::darkGray));
            ui->pltReportEpsylon1EpsylonV->replot ();
        }

        // ## отрисовка для отображения базовой точки на графике Deviator от Epsylon1
        if (!FlagBasePointLineParams_Deviator_IsUnknown)
        {
            QVector <double> e_x(2), e_y(2);

            // вертикальная линия от горизонтальной оси к опорной точке
            e_x[0] = CalcManual_Point1_Epsylon1;
            e_x[1] = e_x[0];
            e_y[0] = 0.0;
            e_y[1] = CalcManual_Point1_Deviator * report_pressure_unit_coef;

            if (GraphViewBasePoint_Deviator[0]) ui->pltViewEpsylon1Deviator->removeGraph (GraphViewBasePoint_Deviator[0]);
            GraphViewBasePoint_Deviator[0] = ui->pltViewEpsylon1Deviator->addGraph ();
            GraphViewBasePoint_Deviator[0]->setData (e_x, e_y);
            GraphViewBasePoint_Deviator[0]->setPen (QColor(Qt::darkGray));
            ui->pltViewEpsylon1Deviator->replot ();

            if (GraphReportBasePoint_Deviator[0]) ui->pltReportEpsylon1Deviator->removeGraph (GraphReportBasePoint_Deviator[0]);
            GraphReportBasePoint_Deviator[0] = ui->pltReportEpsylon1Deviator->addGraph ();
            GraphReportBasePoint_Deviator[0]->setData (e_x, e_y);
            GraphReportBasePoint_Deviator[0]->setPen (QColor(Qt::darkGray));
            ui->pltReportEpsylon1Deviator->replot ();

            // горизонтальная линия от вертикальной оси к опорной точке
            e_x[0] = 0.0;
            e_x[1] = CalcManual_Point1_Epsylon1;
            e_y[0] = CalcManual_Point1_Deviator * report_pressure_unit_coef;
            e_y[1] = CalcManual_Point1_Deviator * report_pressure_unit_coef;

            if (GraphViewBasePoint_Deviator[1]) ui->pltViewEpsylon1Deviator->removeGraph (GraphViewBasePoint_Deviator[1]);
            GraphViewBasePoint_Deviator[1] = ui->pltViewEpsylon1Deviator->addGraph ();
            GraphViewBasePoint_Deviator[1]->setData (e_x, e_y);
            GraphViewBasePoint_Deviator[1]->setPen (QColor(Qt::darkGray));
            ui->pltViewEpsylon1Deviator->replot ();

            if (GraphReportBasePoint_Deviator[1]) ui->pltReportEpsylon1Deviator->removeGraph (GraphReportBasePoint_Deviator[1]);
            GraphReportBasePoint_Deviator[1] = ui->pltReportEpsylon1Deviator->addGraph ();
            GraphReportBasePoint_Deviator[1]->setData (e_x, e_y);
            GraphReportBasePoint_Deviator[1]->setPen (QColor(Qt::darkGray));
            ui->pltReportEpsylon1Deviator->replot ();
        }

        // ## отрисовка касательной к графику EpsylonV от Epsylon1
        if (!FlagTangentLineParams_IsUnknown)
        {
            double dx = (CalcManual_Point2_Epsylon1 - CalcManual_Point1_Epsylon1);
            double dy = (CalcManual_Point2_EpsylonV - CalcManual_Point1_EpsylonV);
            if (fabs (dx) > 1.0e-5)
            {
                double k_a =  dy / dx;
                double k_b = CalcManual_Point1_EpsylonV - CalcManual_Point1_Epsylon1 * k_a;
                double epsylon1_min = ui->pltViewEpsylon1EpsylonV->xAxis->range ().lower;
                double epsylon1_max = ui->pltViewEpsylon1EpsylonV->xAxis->range ().upper / 1.5;
                QVector <double> e_x;
                QVector <double> e_y;
                int j_max = 20;
                double d_epsylon1 = (epsylon1_max - epsylon1_min) / j_max;
                for (int j=0; j<j_max; j++)
                {
                    double curr_epsylon1 = epsylon1_min + d_epsylon1 * j;
                    double curr_epsylonv = curr_epsylon1 * k_a + k_b;
                    e_x.append (curr_epsylon1);
                    e_y.append (curr_epsylonv);
                }
                if (GraphViewTangentLine) ui->pltViewEpsylon1EpsylonV->removeGraph (GraphViewTangentLine);
                GraphViewTangentLine = ui->pltViewEpsylon1EpsylonV->addGraph (ui->pltViewEpsylon1EpsylonV->xAxis, ui->pltViewEpsylon1EpsylonV->yAxis);
                GraphViewTangentLine->setData (e_x, e_y);
                GraphViewTangentLine->setPen (QColor(Qt::darkRed));

                ui->pltViewEpsylon1EpsylonV->replot ();

                if (GraphReportTangentLine) ui->pltReportEpsylon1EpsylonV->removeGraph (GraphReportTangentLine);
                GraphReportTangentLine = ui->pltReportEpsylon1EpsylonV->addGraph (ui->pltReportEpsylon1EpsylonV->xAxis, ui->pltReportEpsylon1EpsylonV->yAxis);
                GraphReportTangentLine->setData (e_x, e_y);
                GraphReportTangentLine->setPen (QColor(Qt::darkRed));

                ui->pltReportEpsylon1EpsylonV->replot ();
            }
        }

        // ## отрисовка базовой точки на графике EpsylonV от Epsylon1
    }

    ui->pltCalcEpsylon1EpsylonVDeviator->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
}
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/*    реакция на выбор пользователем экспериментов для отрисовки    */
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SlotSelectionChanged ()
{
    SlotRepaintAndRecalc ();
}
/*------------------------------------------------------------------*/
/*    метод для перерасчёта значений и отображения построений на    */
/*    графиках расчётов                                             */
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SlotRepaintAndRecalc ()
{   /*
VAR: */
    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;

    double epsylon1_0 = 0.0, epsylon1_k = 0.0, deviator_0 = 0.0, deviator_k = 0.0; // границы графика диаграммы Напряжение-Деформация
    double epsylonv_0 = 0.0, epsylonv_k = 0.0; // границы оси Y графика диаграммы Вертикальная деформация - Объёмная деформация
    double sigma1_0   = 0.0, sigma1_k   = 0.0; // границы графика диаграммы Напряжение-Деформация для расчёта E

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

BEGIN:

    // первоначально очищаем графики
    ui->pltCalcEpsylon1EpsylonVDeviator->clearGraphs     ();
    ui->pltCalcEpsylon1EpsylonVDeviator->clearPlottables ();

    GparhsForCalc.clear   ();
    GparhsForCalc.squeeze ();

    // сбрасываем новые значения рассчитанных переменных
    TVoidValueWork :: SetNoValue (NewCalcVal_Dilatan);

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

        // создание графиков диаграмм

        // Панель расчёта: совмещённый график девиатора и отн. объёмной деформации от отн. вертикальной деформации
        QCPGraph *gr_epsylon1_epsylonv = ui->pltCalcEpsylon1EpsylonVDeviator->addGraph ();
        gr_epsylon1_epsylonv->setData (ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1, ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonV);

        QCPCurve *curve_gr_epsylon1_deviator = new QCPCurve (ui->pltCalcEpsylon1EpsylonVDeviator->xAxis, ui->pltCalcEpsylon1EpsylonVDeviator->yAxis2);
        ui->pltCalcEpsylon1EpsylonVDeviator->addPlottable (curve_gr_epsylon1_deviator);
        curve_gr_epsylon1_deviator->setData (ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1, ExperimentDataOfObrazcyForUseInProcessing.at(i).Deviator);
        QCPCurve *curve_gr_epsylon1_epsylonv = new QCPCurve (ui->pltCalcEpsylon1EpsylonVDeviator->xAxis, ui->pltCalcEpsylon1EpsylonVDeviator->yAxis);
        ui->pltCalcEpsylon1EpsylonVDeviator->addPlottable (curve_gr_epsylon1_epsylonv);
        curve_gr_epsylon1_epsylonv->setData (ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1, ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonV);

        // уточнение границ графиков
        if (ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1Max > epsylon1_k) epsylon1_k = ExperimentDataOfObrazcyForUseInProcessing.at(i).Epsylon1Max;
        if (ExperimentDataOfObrazcyForUseInProcessing.at(i).DeviatorMax > deviator_k) deviator_k = ExperimentDataOfObrazcyForUseInProcessing.at(i).DeviatorMax;
        if (ExperimentDataOfObrazcyForUseInProcessing.at(i).Sigma1Max   > sigma1_k  ) sigma1_k   = ExperimentDataOfObrazcyForUseInProcessing.at(i).Sigma1Max  ;
        if (ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonVMax > epsylonv_k) epsylonv_k = ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonVMax;
        if (ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonVMin < epsylonv_0) epsylonv_0 = ExperimentDataOfObrazcyForUseInProcessing.at(i).EpsylonVMin;

        // установка цвета графикам текущего эксперимента на диаграммах Кулона-Мора и Напряжение-Деформация
        QPen   pen (QBrush(), 1);
        QColor color = ui->tableWidget->item (i, 0)->backgroundColor ();
        pen.setColor (color);
        int original_pen_width = pen.width ();
        pen.setWidth (original_pen_width + 2);
        curve_gr_epsylon1_epsylonv->setPen (pen);
        curve_gr_epsylon1_epsylonv->setSelectable (false);
        pen.setWidth (original_pen_width);
        pen.setStyle(Qt::DashLine);
        curve_gr_epsylon1_deviator->setPen (pen);
        curve_gr_epsylon1_deviator->setSelectable (false);

        gr_epsylon1_epsylonv->setPen (QPen(Qt::lightGray));
        gr_epsylon1_epsylonv->setLineStyle (QCPGraph::lsNone);
        gr_epsylon1_epsylonv->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));
        gr_epsylon1_epsylonv->setSelectable (true );

        // установка названий для графиков (чтобы отображать их в легенде)
        curve_gr_epsylon1_deviator->setName (QString ("σ1-σ3"));
        curve_gr_epsylon1_epsylonv->setName (QString ("εv"   ));
        gr_epsylon1_epsylonv->removeFromLegend ();

        // сохранение ссылок на графики, по которым будет вестись расчёт.
        // сохранение самих данных эксперимента для участия в расчёте
        // здесь НЕ происходит.
        TGraphForCalcParam gr_for_calc;
        gr_for_calc.ObrazecIdxInList = i;
        gr_for_calc.pGraph = gr_epsylon1_epsylonv;
        gr_for_calc.pGraphCurve = curve_gr_epsylon1_epsylonv;
        GparhsForCalc.append (gr_for_calc);

    } // конец цикла по всем экспериментам

    // Включаем Легенду графика
    ui->pltCalcEpsylon1EpsylonVDeviator->legend->setVisible (true );
    // Устанавливаем Легенду в левый верхний угол графика
    ui->pltCalcEpsylon1EpsylonVDeviator->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignLeft|Qt::AlignTop);

    ui->pltCalcEpsylon1EpsylonVDeviator->xAxis ->setRange (epsylon1_0, (epsylon1_k*1.5));
    ui->pltCalcEpsylon1EpsylonVDeviator->yAxis ->setRange (epsylonv_0, (epsylonv_k*1.5));
    ui->pltCalcEpsylon1EpsylonVDeviator->yAxis2->setRange (deviator_0, (deviator_k*1.5));
    ui->pltCalcEpsylon1EpsylonVDeviator->yAxis->setRangeReversed (true );
    ui->pltCalcEpsylon1EpsylonVDeviator->replot ();

    QCPItemTracer *tr_epsylon1_deviator_2;
    Q_UNUSED (tr_epsylon1_deviator_2)
//  tr_epsylon1_deviator_2 = new QCPItemTracer (ui->pltSigmaEpsylon_2);
//  ui->pltSigmaEpsylon_2->setInteraction (QCP::iSelectPlottables, true);
//  ui->pltSigmaEpsylon_2->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
    ui->pltCalcEpsylon1EpsylonVDeviator->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    /* расчёт угла дилатансии */
    bool calc_result = false;
    calc_result = CalcDILATAN ();

    // # отрисовка/скрытие линий построений для расчётов на графике

    // подготовительные действия для отрисовки графика касательной
    double dx = (CalcManual_Point2_Epsylon1 - CalcManual_Point1_Epsylon1);
    double dy = (CalcManual_Point2_EpsylonV - CalcManual_Point1_EpsylonV);

    // отрисовка графика производной - прямой, касательной к диаграмме EpsylonV от Epsylon1
    if (calc_result && ui->chkShowCalcLines->isChecked () && (fabs(dx) > 1.0e-5))
    {
        double k_a, k_b;
        k_a =  dy / dx;
//      NewCalcVal_Dilatan = (k_a) / 1000.0; // значение переводится из кПа в МПа
        k_b = CalcManual_Point1_EpsylonV - CalcManual_Point1_Epsylon1 * k_a;
//      CalcECoefB = k_b;
//      FlagTangentLineParams_IsUnknown = false;

        // если стоит галочка "отображать построения для расчёта", то
        // находим координаты и отрисовываем касательную линию

        double x_min = ui->pltCalcEpsylon1EpsylonVDeviator->xAxis->range ().lower;
        double x_max = ui->pltCalcEpsylon1EpsylonVDeviator->xAxis->range ().upper / 1.5;
        QVector <double> e_x;
        QVector <double> e_y;
        int j_max = 20; // прямая строится здесь по 20 точкам, хотя, в общем-то, достаточно двух
        double d_x = (x_max - x_min) / j_max;
        for (int j=0; j<j_max; j++)
        {
            double curr_x = x_min + d_x * j;
            double curr_y = curr_x * k_a + k_b;
            e_x.append (curr_x);
            e_y.append (curr_y);
        }
        if (GraphCalcTangentLine) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcTangentLine);
        GraphCalcTangentLine = ui->pltCalcEpsylon1EpsylonVDeviator->addGraph ();
        GraphCalcTangentLine->setData (e_x, e_y);
        GraphCalcTangentLine->setPen (QColor(Qt::darkRed));
        GraphCalcTangentLine->setSelectable (false);
    }
    else
    {
        // если галочка "отобразить построения для расчёта E" снята
        // или если расчёт не был проведён, то
        // график касательной убирается
        if (GraphCalcTangentLine) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcTangentLine);
        GraphCalcTangentLine = 0;
    }
    if (GraphCalcTangentLine) GraphCalcTangentLine->removeFromLegend ();

    // отрисовка базовой опорной точки на кривой EpsylonV от Epsylon1
    if (calc_result)
    {
        QPen pen;
        pen.setColor (Qt::darkRed  );
        pen.setStyle (Qt::DashLine );
        QVector <double> base_point_x;
        QVector <double> base_point_y;
        base_point_x.append (CalcManual_Point1_Epsylon1);
        base_point_y.append (0.0                       );
        base_point_x.append (CalcManual_Point1_Epsylon1);
        base_point_y.append (CalcManual_Point1_EpsylonV);
        if (GraphCalcBasePoint_EpsylonV) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcBasePoint_EpsylonV);
        GraphCalcBasePoint_EpsylonV = ui->pltCalcEpsylon1EpsylonVDeviator->addGraph ();
        GraphCalcBasePoint_EpsylonV->setData (base_point_x, base_point_y);
        GraphCalcBasePoint_EpsylonV->setPen (pen);
        GraphCalcBasePoint_EpsylonV->setSelectable (false);
    }
    else
    {
        // если расчёт не был проведён, то
        // график базовой опорной точки на кривой EpsylonV от Epsylon1 убирается
        if (GraphCalcBasePoint_EpsylonV) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcBasePoint_EpsylonV);
        GraphCalcBasePoint_EpsylonV = 0;
    }
    if (GraphCalcBasePoint_EpsylonV) GraphCalcBasePoint_EpsylonV->removeFromLegend ();

    // отрисовка базовой опорной точки на кривой Deviator от Epsylon1
    if (calc_result)
    {
        QPen pen;
        pen.setColor (Qt::lightGray);
        pen.setStyle (Qt::DashLine );
        QVector <double> base_point_x;
        QVector <double> base_point_y;
        base_point_x.append (CalcManual_Point1_Epsylon1);
        base_point_y.append (0.0                       );
        base_point_x.append (CalcManual_Point1_Epsylon1);
        base_point_y.append (CalcManual_Point1_Deviator);
        if (GraphCalcBasePoint_Deviator[0]) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcBasePoint_Deviator[0]);
        GraphCalcBasePoint_Deviator[0] = ui->pltCalcEpsylon1EpsylonVDeviator->addGraph (ui->pltCalcEpsylon1EpsylonVDeviator->xAxis, ui->pltCalcEpsylon1EpsylonVDeviator->yAxis2);
        GraphCalcBasePoint_Deviator[0]->setData (base_point_x, base_point_y);
        GraphCalcBasePoint_Deviator[0]->setPen (pen);
        GraphCalcBasePoint_Deviator[0]->setSelectable (false);
        base_point_x.clear ();
        base_point_y.clear ();
        base_point_x.append (CalcManual_Point1_Epsylon1);
        base_point_y.append (CalcManual_Point1_Deviator);
        base_point_x.append (ui->pltCalcEpsylon1EpsylonVDeviator->xAxis->range().maxRange);
        base_point_y.append (CalcManual_Point1_Deviator);
        if (GraphCalcBasePoint_Deviator[1]) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcBasePoint_Deviator[1]);
        GraphCalcBasePoint_Deviator[1] = ui->pltCalcEpsylon1EpsylonVDeviator->addGraph (ui->pltCalcEpsylon1EpsylonVDeviator->xAxis, ui->pltCalcEpsylon1EpsylonVDeviator->yAxis2);
        GraphCalcBasePoint_Deviator[1]->setData (base_point_x, base_point_y);
        GraphCalcBasePoint_Deviator[1]->setPen (pen);
        GraphCalcBasePoint_Deviator[1]->setSelectable (false);
    }
    else
    {
        // если расчёт не был проведён, то
        // график базовой опорной точки на кривой Deviator от Epsylon1 убирается
        if (GraphCalcBasePoint_Deviator[0]) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcBasePoint_Deviator[0]);
        GraphCalcBasePoint_Deviator[0] = 0;
        if (GraphCalcBasePoint_Deviator[1]) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcBasePoint_Deviator[1]);
        GraphCalcBasePoint_Deviator[1] = 0;
    }
    if (GraphCalcBasePoint_Deviator [0]) GraphCalcBasePoint_Deviator [0]->removeFromLegend ();
    if (GraphCalcBasePoint_Deviator [1]) GraphCalcBasePoint_Deviator [1]->removeFromLegend ();

    ui->pltCalcEpsylon1EpsylonVDeviator->replot ();

    // отрисовка значений точек 1 и 2 для ручного расчёта E
    ui->lblCalcParams_Point1_eps1->setText (QString::number (CalcManual_Point1_Epsylon1));
    ui->lblCalcParams_Point1_epsv->setText (QString::number (CalcManual_Point1_EpsylonV));
    ui->lblCalcParams_Point1_dev ->setText (QString::number (CalcManual_Point1_Deviator));
//  ui->lblCalcParams_Point2_eps1->setText (QString::number (CalcManual_Point2_Epsylon1));
//  ui->lblCalcParams_Point2_epsv->setText (QString::number (CalcManual_Point2_EpsylonV));
//  ui->lblCalcParams_Point2_dev ->setText (QString::number (CalcManual_Point2_Deviator));

    // отрисовка выбора режима расчёта ручной/автоматический
    if ((!flagIn_on_rbtCalcParams_Auto_clicked) && (!flagIn_on_rbtCalcParams_Manual_clicked))
    {
        if (CalcManAutoMode == macalcmodeMANUAL)
        {
            ui->rbtCalcParams_Auto  ->setChecked (false);
            ui->rbtCalcParams_Manual->setChecked (true );
        }
        else
        {
            ui->rbtCalcParams_Auto  ->setChecked (true );
            ui->rbtCalcParams_Manual->setChecked (false);
        }
    }

    // вывод значения в текстовом виде
    if (calc_result)
    {
//      ui->lblCalcEtangent->setText (QString::number(NewCalcVal_Etangent));
//      ui->lblCalcPuasson ->setText (QString::number(NewCalcVal_Puasson ));
        ui->lblCalcDilatan->setText (QString::number(NewCalcVal_Dilatan));
    }
    else
    {
//      ui->lblCalcEtangent->setText (QString("???"));
//      ui->lblCalcPuasson ->setText (QString("???"));
        ui->lblCalcDilatan->setText (QString("???"));
    }

}


/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SetModeNew ()
{
    MainMode = mainmodeNew ;
    ui->lblMainTitle->setText ("Обработка данных экспериментов трёхосного сжатия: угол дилатансии Ψ");
    MainButtonsShow ();
    SetActiveCalcMode (calcmodeNoActive);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SetModeEdit ()
{
    MainMode = mainmodeEdit;
    ui->lblMainTitle->setText ("Обработка данных экспериментов трёхосного сжатия: угол дилатансии Ψ");
    MainButtonsShow ();
    SetActiveCalcMode (calcmodeNoActive);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SetModeView ()
{
    MainMode = mainmodeView;
    ui->lblMainTitle->setText ("Просмотр результатов обработки данных экспериментов трёхосного сжатия: угол дилатансии Ψ");
    MainButtonsShow ();
    SetActiveCalcMode (calcmodeNoActive);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: MainButtonsShow ()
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
void DialogProcessPrs3DILATAN :: MainButtonsHide ()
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
void DialogProcessPrs3DILATAN :: SlotApply ()
{
}
/*------------------------------------------------------------------*/
/* \brief Включение/Отключение отображения режима проведения        */
/* расчёта                                                          */
/* \details Здесь можно было обойтись аргументом типа bool (просто  */
/*     включить/отключить режим расчёта), но в других случаях,      */
/*     например в диалоге свомещённого расчёта FiC и E, режимов     */
/*     расчёта может быть несколько. Поэтому, для упрощения будущей */
/*     унификации, здесь применён аргумент типа TCalcMode           */
/* \arg aCalcMode - режим расчёта, который нужно уставновить. Если  */
/*     значение равно calcmodeNoActive, то отображение режима       */
/*     расчёта отключается.                                         */
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SetActiveCalcMode (TCalcMode aCalcMode)
{

    if (0);

    else if (aCalcMode == calcmodeActive)
    {
        // если Active, то включаем отображение режима расчёта

        // вход в режим расчёта
        CalcMode = calcmodeActive;

        // скрываем столбцы с галочками
        ui->tableWidget->setColumnHidden (1, true );
        ui->tableWidget->setColumnHidden (2, true );
        // Устанавливаем режим выделения одной строки в таблице
        ui->tableWidget->setSelectionMode (QAbstractItemView::SingleSelection);
        // открываем панель с графиками расчёта
        ui->stkDiagramms->setCurrentIndex (2);

        // показываем кнопки, которые должны быть видимы в режиме расчёта
        CalcButtonsSetVisible ();
        // скрываем кнопки отчёта и выхода
        MainButtonsHide ();

        // проходим по всем образцам и выделяем строчки тех,
        // которые сейчас используются для расчёта
        /* проходим по всем выделенным образцам (экспериментам) */
        for (int i=0; i<Obrazcy.count(); i++)
        {
            bool use_flag = false;
            if (i < UsingForProcess.count()) use_flag = UsingForProcess[i];
            QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
            ui->tableWidget->setItemSelected (p_item, use_flag);
        }
        ui->tableWidget->setFocus ();
    }
    else /*if (aCalcMode == calcmodeNoActive)*/
    {
        // если NoActive или любой непредусмотренный (то есть, ранее
        // не обработанный) вариант расчёта, то отключаем отображение
        // режима расчёта

        // выход из режима расчёта
        CalcMode = calcmodeNoActive;

        // открываем столбцы с галочками
        ui->tableWidget->setColumnHidden (1, false);
        ui->tableWidget->setColumnHidden (2, false);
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
            QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
            ui->tableWidget->setItemSelected (p_item, false);
        }
    }

}

/*\brief Вспомогательная функция, скрывающая/показывающая кнопки, */
/*    которые должны быть видны в режимах расчёта. Вызывается из  */
/*    функции @ref SetActiveCalcMode                              */
void DialogProcessPrs3DILATAN :: CalcButtonsSetVisible ()
{
    bool main_editable = ((MainMode == mainmodeNew) || (MainMode == mainmodeEdit));

    // скрываем неиспользуемые кнопки
    ui->btnDiagramm0 ->setVisible (false);
    ui->btnDiagramm1 ->setVisible (false);
    ui->label_10     ->setVisible (false);

    if (false);

    else if (CalcMode == calcmodeActive)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcOk       ->setVisible ( main_editable);
        ui->btnCalcCancel   ->setVisible ( main_editable);
        ui->btnCalcClose    ->setVisible (!main_editable);
        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
    }
/*  else if (CalcMode == calcmodeE)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcEOk       ->setVisible ( main_editable);
        ui->btnCalcECancel   ->setVisible ( main_editable);
        ui->btnCalcEClose    ->setVisible (!main_editable);
        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
    }
    else if (CalcMode == calcmodeFIC)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcEOk       ->setVisible (false);
        ui->btnCalcECancel   ->setVisible (false);
        ui->btnCalcEClose    ->setVisible (false);
        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
    } */
    else /*if (aCalcMode == calcmodeNoActive)*/
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcOk       ->setVisible (false);
        ui->btnCalcCancel   ->setVisible (false);
        ui->btnCalcClose    ->setVisible (false);
        // показываем кнопки перехода к расчётам Fi, C и E
//      ui->btnDiagramm3 ->setVisible (main_editable);
//      ui->btnDiagramm4 ->setVisible (main_editable);
        ui->btnDiagramm3 ->setVisible (true );
    }
}
/*------------------------------------------------------------------*/

void DialogProcessPrs3DILATAN :: on_btnDiagramm1_clicked ()
{
//  CalcMode = calcmodeNone;
    SetActiveCalcMode (calcmodeNoActive);
    ui->stkDiagramms->setCurrentIndex (0);
}

void DialogProcessPrs3DILATAN :: on_btnDiagramm2_clicked ()
{
//  CalcMode = calcmodeNone;
    SetActiveCalcMode (calcmodeNoActive);
    ui->stkDiagramms->setCurrentIndex (1);
}

void DialogProcessPrs3DILATAN :: on_btnDiagramm3_clicked ()
{
//  SetCalcModeE ();
    SetActiveCalcMode (calcmodeActive);
}

void DialogProcessPrs3DILATAN :: on_btnDiagramm4_clicked ()
{
//  SetCalcModeFIC ();
    SetActiveCalcMode (calcmodeActive);
}

void DialogProcessPrs3DILATAN :: on_btnDiagramm0_clicked()
{
    SetActiveCalcMode (calcmodeNoActive);
}

/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: on_btnCalcOk_clicked ()
{
    // проход по всем образцам и по тому из них, который
    // выделен и выбран на графике, внесение данных в структуру расчёта
    if ((SelectedGraphForCalc >= 0) && (SelectedGraphForCalc < GparhsForCalc.count()))
    {
        int i = GparhsForCalc[SelectedGraphForCalc].ObrazecIdxInList;
        if ((i >= 0) && (i < Obrazcy.count()))
        {
            int obr_idx = Obrazcy[i].ID;
            ProcessData.Dilatan = NewCalcVal_Dilatan;
            ProcessData.USED_EXP_DILATAN.ExpID = obr_idx;

            // Запоминаются также точки начала и завершения линейного участка,
            // которые впоследствии могут потребоваться, например, для отчёта
            ProcessData.Set_DilatanRangeP1 (CalcManual_Point1_Sigma1, CalcManual_Point1_Deviator, CalcManual_Point1_Epsylon1, CalcManual_Point1_EpsylonV);
            ProcessData.Set_DilatanRangeP2 (CalcManual_Point2_Sigma1, CalcManual_Point2_Deviator, CalcManual_Point2_Epsylon1, CalcManual_Point2_EpsylonV);
        }
    }

    // сброс выделения образцов в таблице
    for (int i=0; i<Obrazcy.count(); i++)
    {
        QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
        ui->tableWidget->setItemSelected (p_item, false);
    }

    // переход в режим отображения рассчитанных значений
    // и перерисовка
    SetActiveCalcMode (calcmodeNoActive);
    SlotShowProcessedData ();
}

void DialogProcessPrs3DILATAN :: on_btnCalcCancel_clicked ()
{
    SetActiveCalcMode (calcmodeNoActive);
}
void DialogProcessPrs3DILATAN :: on_btnCalcClose_clicked ()
{
    SetActiveCalcMode (calcmodeNoActive);
}
/*------------------------------------------------------------------*/
/* http://www.cyberforum.ru/cpp-builder/thread1379987.html          */
/*------------------------------------------------------------------*/
QColor DialogProcessPrs3DILATAN :: ContrastTextColor (const QColor &BackgroundColor)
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
QColor DialogProcessPrs3DILATAN :: AutoColorForTrend ()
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
bool DialogProcessPrs3DILATAN :: GetExperimentDataForObrazec (int obrazcy_list_idx, TExperimentDataOfOneObrazecForUseInProcessing *pObrazec)
{
    pObrazec->Epsylon1.clear ();
    pObrazec->EpsylonV.clear ();
    pObrazec->Deviator.clear ();
    pObrazec->Sigma1  .clear ();

    pObrazec->Epsylon1Max = 0.0;
    pObrazec->EpsylonVMax = 0.0;
    pObrazec->EpsylonVMin = 1.797e308;    // значение заведомо большее, чем в любой из точек данных эксперимента
    pObrazec->DeviatorMax = 0.0;
    pObrazec->Sigma1Max   = 0.0;

    pObrazec->Sigma3      = 0.0;

    if (pMainObject == 0) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Prs3 metadata;
    metadata.CDATA.OBRAZEC_DATA = Obrazcy[obrazcy_list_idx];
    bool db_result = false;
    db_result = pMainObject->DBGetRecExperimentMetaDataByObrazec_Prs3 (&metadata);
    if (!db_result)
    {
//      pMainObject->ShowErr ("Ошибка при считывании данных!\nКод ошибки E2R61");
        return false;
    }
    // в описателе эксперимента есть информация о величине Sigma3
    pObrazec->Sigma3 = metadata.SIGMA3;
    // попутно заносим в структуру значение ID образца
//  pObrazec->ObrazecID =  Obrazcy[obrazcy_list_idx].ID;
    // также в описателе эксперимента есть информация о некоторых дополнительных параметрах, которые могут понадобиться, например, для отчёта
    pObrazec->GruntState       = metadata.CDATA.GRUNT_STATE;
    pObrazec->Equipment        = metadata.CDATA.EQUIPMENT  ;
    pObrazec->ExperimentSchema = metadata.NN_KN_KD;
    pObrazec->ExperimentMode   = metadata.CDATA.DESCRIPTION;
    pObrazec->ObrazecDiameter  = metadata.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;
    pObrazec->ObrazecHeight    = metadata.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
    pObrazec->DATE             = metadata.CDATA.DATE;

    // считывание данных эксперимента из файла архива
    QString filename_in_db = metadata.CDATA.DATASOURCE_SETTINGS01;
    pExperimentData->ReadFromArchiveFile (filename_in_db);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }
    QVector <DataPoint_TriaxialCompression> *p_data = pExperimentData->GetData ();

    pObrazec->FirstCTCPoint = -1;
    double max_epsilon1 = 0.0;
    double max_epsilonv = 0.0;
    double min_epsilonv = 1.797e308;    // значение заведомо большее, чем в любой из точек данных эксперимента
    double max_deviator = 0.0;
    double max_sigma1   = 0.0;
    double max_pore_press = -1.0;
    double min_pore_press = -1.0;

    double max_shear_press = 0.0;

    Q_UNUSED (max_shear_press);

    // проход по всем точкам данных эксперимента
    for (int i=0; i<p_data->count(); i++)
    {
        // запись значений данных эксперимента для текущей точки

        double curr_val_epsylon1 = p_data->at(i).Epsylon1    ;
        double curr_val_epsylonv = p_data->at(i).EpsylonV    ;
        double curr_val_deviator = p_data->at(i).Deviator_kPa;
        double curr_val_sigma1   = p_data->at(i).VerticalPress_kPa;
        double curr_val_pore_press = p_data->at(i).PorePress_kPa;

        pObrazec->Epsylon1.append (curr_val_epsylon1);
        pObrazec->EpsylonV.append (curr_val_epsylonv);
        pObrazec->Deviator.append (curr_val_deviator);
        pObrazec->Sigma1  .append (curr_val_sigma1  );

        // поиск максимальных значений данных эксперимента.
        // Здесь определяются максимальные значения для каждого параметра, а не
        // значений, соответствующие максимальному Sigma1 иои девиатору.
        // Найденные максимальные значения нужны не для расчёта в точке разрушения,
        // а для нахождения границ графиков
        // !!!ATT!!! возможно, эти строки нужно будет также перенести под условие CTC
        if (curr_val_epsylon1 > max_epsilon1) max_epsilon1 = curr_val_epsylon1;
        if (curr_val_epsylonv > max_epsilonv) max_epsilonv = curr_val_epsylonv;
        if (curr_val_epsylonv < min_epsilonv) min_epsilonv = curr_val_epsylonv;
        if (curr_val_deviator > max_deviator) max_deviator = curr_val_deviator;
        if (curr_val_sigma1   > max_sigma1  ) max_sigma1   = curr_val_sigma1  ;
        if (p_data->at(i).Trajectory == DataPoint_TriaxialCompression::trjCTC)    //< "Условие CTC"
        {
            if (curr_val_pore_press > 0.0)
            {
                if (curr_val_pore_press > max_pore_press) max_pore_press = curr_val_pore_press;
                if (min_pore_press < 0.0) min_pore_press = max_pore_press;
                if (curr_val_pore_press < min_pore_press) min_pore_press = curr_val_pore_press;
            }
        }

        // Поиск точки начала девиаторного нагружения и сохранение
        // значений данных эксперимента, соответствующих этой точке
        if (pObrazec->FirstCTCPoint < 0)
        {
            if (p_data->at(i).Trajectory == DataPoint_TriaxialCompression::trjCTC)
            {
                pObrazec->FirstCTCPoint = i;
                pObrazec->Epsylon1CTC = curr_val_epsylon1;
                pObrazec->EpsylonVCTC = curr_val_epsylonv;
                pObrazec->DeviatorCTC = curr_val_deviator;
                pObrazec->Sigma1CTC   = curr_val_sigma1  ;
            }
        }
    }
    pObrazec->Epsylon1Max = max_epsilon1;
    pObrazec->EpsylonVMax = max_epsilonv;
    pObrazec->EpsylonVMin = min_epsilonv;
    pObrazec->DeviatorMax = max_deviator;
    pObrazec->Sigma1Max   = max_sigma1  ;

    pObrazec->PorePressMax = max_pore_press;
    pObrazec->PorePressMin = min_pore_press;

    return true ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SlotOnTableClicked (int Row, int Column)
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
// !!!ATT!!! переделать сохранение цвета для Dilatan
//          if (obrazec_idx == ProcessData.USED_EXP.ID) ProcessData.USED_EXP.TrendColor = new_color;
        }

        SlotShowProcessedData ();
        SlotSelectionChanged ();
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SlotPlotCalcMouseClick (QMouseEvent *Event)
{
    // если не уставновлен режим ручного выбора точки, то выход
    if (!ui->rbtCalcParams_Manual->isChecked ())
    {
        MouseClickOnGraphMode = 0;
        return;
    }

    // если сейчас не установлен режим выбора мышкой точки на графике, то выход
    if ((MouseClickOnGraphMode != 1) && (MouseClickOnGraphMode != 2)) return;

    // поиск номера выделенного графика
#ifdef __DELETED_FRAGMENT__
    QList <QCPGraph *> sel_graphs = ui->pltCalcEpsylon1EpsylonVDeviator->selectedGraphs ();
    int sel_count = sel_graphs.count ();
    SelectedGraphForCalc = -1;
    if (sel_count > 0)
    {
        for (int i=0; i<GparhsForCalc.count(); i++)
        {
            if (GparhsForCalc[i].pGraph == sel_graphs[0]) {SelectedGraphForCalc = i; break;}
        }
    }
    else return;
#endif /*__DELETED_FRAGMENT__*/
    // В случае, когда одновременно отображается график только одного
    // эксперимента (как данном в случае, или, например, при расчёте Cu)
    // и не требуется дополнительно выбирать график, по которому будет
    // производиться расчёт, расчёт ведётся по первому (и единственному)
    // выбранному эксперименту
    SelectedGraphForCalc = 0;

    if ((SelectedGraphForCalc < 0) || (SelectedGraphForCalc >= GparhsForCalc.count())) return;

    double coord_xm, coord_ym;
    coord_xm = ui->pltCalcEpsylon1EpsylonVDeviator->xAxis->pixelToCoord (Event->pos().x());
    coord_ym = ui->pltCalcEpsylon1EpsylonVDeviator->yAxis->pixelToCoord (Event->pos().y());
//  qDebug() << "MOUSE: " << "X=" << coord_xm << "    " << "Y=" << coord_ym;

    double coord_xg, coord_yg;
//  qDebug() << "pGraphTracer: " << "SelectedGraphForCalc=" << SelectedGraphForCalc << ", " << "GparhsForCalc.count=" << GparhsForCalc.count ();
    pGraphTracer->setGraph (GparhsForCalc[SelectedGraphForCalc].pGraph);
    pGraphTracer->setStyle (QCPItemTracer :: tsCrosshair );
    pGraphTracer->setGraphKey (coord_xm);
    pGraphTracer->updatePosition ();
    coord_xg = pGraphTracer->position->key ();
    coord_yg = pGraphTracer->position->value();
    ui->pltCalcEpsylon1EpsylonVDeviator->replot ();
//  qDebug() << "GRAPH: " << "X=" << coord_xg << "    " << "Y=" << coord_yg;

    if (MouseClickOnGraphMode == 1)
    {
        CalcManual_Point1_Epsylon1 = coord_xg;
        CalcManual_Point1_EpsylonV = coord_yg;
    }
    else if (MouseClickOnGraphMode == 2)
    {
        CalcManual_Point2_Epsylon1 = coord_xg;
        CalcManual_Point2_EpsylonV = coord_yg;
    }

    ui->lblCalcDilatan->setText (QString("расчёт"));

    // # Нахождение величины девиатора, соответствующей выбранной точке

    // подготовительные действия:
    // - индекс выбранного графика
    int sel_idx = GparhsForCalc[SelectedGraphForCalc].ObrazecIdxInList;
    if (sel_idx <  0                                                ) return;
    if (sel_idx >= ExperimentDataOfObrazcyForUseInProcessing.count()) return;

    // - Находим число точек данных, на всякий случай проверяя,
    //   вдруг по какеим-то нужным параметрам число точек почему-то
    //   меньше. Такого быть не должно, но проверка не помешает.
    int n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1.count ();
    if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1  .count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1  .count ();
    if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Deviator.count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Deviator.count ();
    if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1.count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1.count ();
    if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV.count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV.count ();

    // - заполнение массивов Epsylon1 и Deviator
    double arr_epsylon1 [n], arr_deviator [n];
    for (int i=0; i<n; i++)
    {
        arr_epsylon1 [i] = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [i];
        arr_deviator [i] = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Deviator [i];
    }

    // - находим аппроксимированное значение
    TMathMethods math_methods;
    math_methods.SetDataPointArray (arr_epsylon1, arr_deviator, n);
    math_methods.PPA_SetPolynomPower (4);
    math_methods.PPA_SetApproximationArea (20);
    if (MouseClickOnGraphMode == 1)
    {
        CalcManual_Point1_Deviator = math_methods.PPA_CalcFunction (CalcManual_Point1_Epsylon1);
    }
    else if (MouseClickOnGraphMode == 2)
    {
        CalcManual_Point2_Deviator = math_methods.PPA_CalcFunction (CalcManual_Point2_Epsylon1);
    }


//  CalcDILATAN ();
    SlotRepaintAndRecalc ();
}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: SlotPlotCalcGraphSelectChanged ()
{
    QList <QCPGraph *> sel_graphs = ui->pltCalcEpsylon1EpsylonVDeviator->selectedGraphs ();
    int sel_count = sel_graphs.count ();
//  qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_count;

    // поиск номера выделенного графика
    SelectedGraphForCalc = -1;
    if (sel_count > 0)
    {
        for (int i=0; i<GparhsForCalc.count(); i++)
        {
            if (GparhsForCalc[i].pGraph == sel_graphs[0]) {SelectedGraphForCalc = i; break;}
        }

//      ui->rbtCalcE50     ->setVisible (true );
//      ui->rbtCalcEtangent->setVisible (true );

        ui->lblCalcEHint->setText ("");
    }

    // перерисовка графиков так, чтобы отмеченный график выделялся среди остальных
    for (int i=0; i<GparhsForCalc.count(); i++)
    {
        QPen pen = GparhsForCalc[i].pGraphCurve->pen ();
        if (i == SelectedGraphForCalc) pen.setWidth (3);
        else                           pen.setWidth (1);
        GparhsForCalc[i].pGraphCurve->setPen (pen);
    }
    ui->pltCalcEpsylon1EpsylonVDeviator->replot ();

    // когда выбран новый график для расчёта, сбрасываем признак рассчитанного смещения касательной
    FlagTangentLineParams_IsUnknown = true ;

    // перерисовка графиков
//  SlotRepaintAndRecalc ();
    ui->lblCalcEur->setText (QString("расчёт"));
    CalcEur ();
}
#endif /*__DELETED_FRAGMENT__*/
#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/*   расчёт значения E (E касательного)                             */
/*------------------------------------------------------------------*/
bool DialogProcessPrs3DILATAN :: CalcEur ()
{
    bool result = false;
    double k_a, k_b;
    TMathMethods math_methods;

    if ((SelectedGraphForCalc < 0) || (SelectedGraphForCalc >= GparhsForCalc.count()))
    {
        return false;
    }

    int sel_idx = GparhsForCalc[SelectedGraphForCalc].ObrazecIdxInList;
    if (sel_idx <  0                                                ) return false;
    if (sel_idx >= ExperimentDataOfObrazcyForUseInProcessing.count()) return false;

    // сброс результата перед началом расчёта
    NewCalcVal_Dilatan = -1.0;

    // ----- расчёт Eur в автоматическом режиме ----- //
    if (CalcModeE == etancalcmodeAUTO)
    {

        int n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1.count ();
        if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1  .count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1  .count ();
//      if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV.count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV.count ();

#ifdef __DELETED_FRAGMENT__
        // поиск 1-ой точки, относящейся к основной фазе эксперимента
        int first_act_point = ProcessDataForObrazcy[sel_idx].FirstCTCPoint;
        if (first_act_point  < 0) first_act_point = 0;
        if (first_act_point >= n) first_act_point = 0;

        double epsylon1 [n];
//      double epsylonv [n];
        double sigma1   [n];
        int j = 0;
        for (int i=first_act_point; i<n; i++)
        {
            epsylon1 [j] = ProcessDataForObrazcy[sel_idx].Epsylon1 [i];
//          epsylonv [j] = ProcessDataForObrazcy[sel_idx].EpsylonV [i];
            sigma1   [j] = ProcessDataForObrazcy[sel_idx].Sigma1   [i];
            j ++ ;
        }
        int calc_points_count = j;

        // собственно автоматический расчёт
        math_methods.SetDataPointArray (epsylon1, sigma1, calc_points_count);
        int line_point_idx_first = -1;
        int line_point_idx_last  = -1;
        result = math_methods.LongestLinePartOfDataPointArray (&k_a, &k_b, &line_point_idx_first, &line_point_idx_last);
        NewCalcVal_Eur = (k_a) / 1000.0; // значение переводится из кПа в МПа
//      CalcEtangentCoefB = k_b;
//      FlagCalcEtangentCoefB_IsUnknown = false;
        CalcECoefB = k_b;
        FlagCalcECoefB_IsUnknown = false;
        if (result && (line_point_idx_first >= 0) && (line_point_idx_last  >= 0))
        {
            CalcEManual_Point1_Epsylon1 = epsylon1 [line_point_idx_first];
            CalcEManual_Point1_Sigma1   = sigma1   [line_point_idx_first];
            CalcEManual_Point2_Epsylon1 = epsylon1 [line_point_idx_last ];
            CalcEManual_Point2_Sigma1   = sigma1   [line_point_idx_last ];
        }
/*
        // расчёт значений EpsylonV для выбранных точек
        int sel_idx = GparhsForCalcE[SelectedGraphForCalcE].ObrazecIdxInList;
        if (sel_idx <  0                            ) return false;
        if (sel_idx >= ProcessDataForObrazcy.count()) return false;

        CalcEtangentManual_Point1_EpsylonV = TMathMethods :: FindInVectorsYByXWithY2 (ProcessDataForObrazcy[sel_idx].Epsylon1,
                                                                                      ProcessDataForObrazcy[sel_idx].EpsylonV,
                                                                                      ProcessDataForObrazcy[sel_idx].Sigma1  ,
                                                                                      CalcEtangentManual_Point1_Epsylon1     ,
                                                                                      CalcEtangentManual_Point1_Sigma1       );
        CalcEtangentManual_Point2_EpsylonV = TMathMethods :: FindInVectorsYByXWithY2 (ProcessDataForObrazcy[sel_idx].Epsylon1,
                                                                                      ProcessDataForObrazcy[sel_idx].EpsylonV,
                                                                                      ProcessDataForObrazcy[sel_idx].Sigma1  ,
                                                                                      CalcEtangentManual_Point2_Epsylon1     ,
                                                                                      CalcEtangentManual_Point2_Sigma1       );
*/
#endif /*__DELETED_FRAGMENT__*/

        int line_point_idx_first  = -1;
        int line_point_idx_second = -1;

        // Находим участок данных эксперимента, на котором производилась разгрузка
        // Точка завершения участка нагружения будет первой точкой, через которую
        // пройдёт линия, определяющая величину E.
        FillUnloadParts (sel_idx);
        if (UnloadParts.count() > 0)
        {
            line_point_idx_first = UnloadParts[0].EndPoint;
            CalcManual_Point1_Epsylon1 = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [line_point_idx_first];
            CalcManual_Point1_Sigma1   = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1   [line_point_idx_first];
            CalcManual_Point1_EpsylonV = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV [line_point_idx_first];
        }
/*
// !!!ATT!!! Временный вариант - проведение прямой через точку начала разгрузки
        if (UnloadParts.count() > 0)
        {
            line_point_idx_second = UnloadParts[0].BeginPoint;
            CalcEManual_Point2_Epsylon1 = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [line_point_idx_second];
            CalcEManual_Point2_Sigma1   = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1   [line_point_idx_second];
        }
*/
        // Начиная от точки завершения разгрузки ищем точку пересечения линии
        // повторного нагружения с линией разгрузки
        bool tmp_result = false;
        int cross_point_idx = -1;
        tmp_result = FindUnloadAndReloadCross (sel_idx, cross_point_idx);
        if (!tmp_result || (cross_point_idx < 0)) return false;
        CalcManual_Point2_Epsylon1 = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [cross_point_idx];
        CalcManual_Point2_Sigma1   = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1   [cross_point_idx];
        CalcManual_Point2_EpsylonV = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV [cross_point_idx];


#ifdef __DELETED_FRAGMENT__
        // Уточнение точки пересечения путём линейной интерполяции двух отрезков
        do
        {
            // находим две соседние точки на линии повторного нагружения, одна из
            // которых выше, другая ниже по напряжению чем ранее найденная точка
            // пересечения
            int    point_over_idx    , point_under_idx    ;
            double point_over_sigma  , point_under_sigma  ;
            double point_over_epsylon, point_under_epsylon;

            bool tmp_res;
            tmp_res = FindReloadPointsBySigma (obrazec_idx, CalcEManual_Point2_Sigma1, point_under_idx, point_over_idx);
            if (!tmp_res) break;
            point_over_sigma  = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1   [point_over_idx ];
            point_under_sigma = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1   [point_under_idx];
        }
        while (0);
#endif /*__DELETED_FRAGMENT__*/
    }

    // ----- расчёт E в ручном режиме ----- //
    else if (CalcModeE == etancalcmodeMANUAL)
    {
        // если 2-ая точка левее 1-ой, то меняем их местами
        if (CalcManual_Point2_Epsylon1 <= CalcManual_Point1_Epsylon1)
        {
            double tmp1_x, tmp1_y;
            tmp1_x = CalcManual_Point1_Epsylon1;
            tmp1_y = CalcManual_Point1_Sigma1  ;
            CalcManual_Point1_Epsylon1 = CalcManual_Point2_Epsylon1;
            CalcManual_Point1_Sigma1   = CalcManual_Point2_Sigma1  ;
            CalcManual_Point2_Epsylon1 = tmp1_x;
            CalcManual_Point2_Sigma1   = tmp1_y;
        }

    }

    double dx = (CalcManual_Point2_Epsylon1 - CalcManual_Point1_Epsylon1);
    double dy = (CalcManual_Point2_Sigma1   - CalcManual_Point1_Sigma1  );

    // если точки не отличаются по координате x (epsylon1), то
    // расчёт невозможен
    if (fabs(dx) <= 1.0e-5)
    {
        result = false;
    }
    else
    {
        k_a =  dy / dx;
        NewCalcVal_Dilatan = (k_a) / 1000.0; // значение переводится из кПа в МПа
        k_b = CalcManual_Point1_Sigma1   - CalcManual_Point1_Epsylon1 * k_a;
        CalcECoefB = k_b;
        FlagTangentLineParams_IsUnknown = false;

        result = true ;
    }

    // отрисовка/скрытие линий построений для расчётов на графике

    if (ui->chkShowCalcLines->isChecked ())
    {
        // если стоит галочка "отображать построения для расчёта E", то
        // находим координаты и отрисовываем касательную линию

        double epsylon_min = ui->pltCalcEpsylon1EpsylonVDeviator->xAxis->range ().lower;
        double epsylon_max = ui->pltCalcEpsylon1EpsylonVDeviator->xAxis->range ().upper / 1.5;
        QVector <double> e_x;
        QVector <double> e_y;
        int j_max = 20;
        double d_epsylon = (epsylon_max - epsylon_min) / j_max;
        for (int j=0; j<j_max; j++)
        {
            double curr_epsylon1 = epsylon_min + d_epsylon * j;
            double curr_sigma1   = curr_epsylon1 * k_a + k_b;
            e_x.append (curr_epsylon1);
            e_y.append (curr_sigma1  );
        }
        if (GraphCalcTangentLine) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcE);
        GraphCalcTangentLine = ui->pltCalcEpsylon1EpsylonVDeviator->addGraph ();
        GraphCalcTangentLine->setData (e_x, e_y);
        GraphCalcTangentLine->setPen (QColor(Qt::darkRed));

        ui->pltCalcEpsylon1EpsylonVDeviator->replot ();

        // отрисовка точки начала линейного участка
        QVector <double> e_ur_point1_x;
        QVector <double> e_ur_point1_y;
        e_ur_point1_x.append (CalcManual_Point1_Epsylon1);
        e_ur_point1_y.append (0.0                       );
        e_ur_point1_x.append (CalcManual_Point1_Epsylon1);
//      e_ur_point1_y.append (CalcManual_Point1_Sigma1  );
        e_ur_point1_y.append (CalcManual_Point1_EpsylonV);
        if (GraphCalcEurPoint1) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcEurPoint1);
        GraphCalcEurPoint1 = ui->pltCalcEpsylon1EpsylonVDeviator->addGraph ();
        GraphCalcEurPoint1->setData (e_ur_point1_x, e_ur_point1_y);
        GraphCalcEurPoint1->setPen (QColor(Qt::lightGray));
        // отрисовка точки завершения линейного участка
        QVector <double> e_ur_point2_x;
        QVector <double> e_ur_point2_y;
        e_ur_point2_x.append (CalcManual_Point2_Epsylon1);
        e_ur_point2_y.append (0.0                       );
        e_ur_point2_x.append (CalcManual_Point2_Epsylon1);
//      e_ur_point2_y.append (CalcManual_Point2_Sigma1  );
        e_ur_point2_y.append (CalcManual_Point2_EpsylonV);
        if (GraphCalcEurPoint2) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcEurPoint2);
        GraphCalcEurPoint2 = ui->pltCalcEpsylon1EpsylonVDeviator->addGraph ();
        GraphCalcEurPoint2->setData (e_ur_point2_x, e_ur_point2_y);
        GraphCalcEurPoint2->setPen (QColor(Qt::lightGray));

        ui->pltCalcEpsylon1EpsylonVDeviator->replot ();
    }
    else
    {
        // если галочка "отобразить построения для расчёта E" снята, то
        // график касательной убирается

        if (GraphCalcE) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcE);
        GraphCalcE = 0;
        if (GraphCalcEurPoint1) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcEurPoint1);
        if (GraphCalcEurPoint2) ui->pltCalcEpsylon1EpsylonVDeviator->removeGraph (GraphCalcEurPoint2);
        GraphCalcEurPoint1 = 0;
        GraphCalcEurPoint2 = 0;

        ui->pltCalcEpsylon1EpsylonVDeviator->replot ();
    }

    // отрисовка значений точек 1 и 2 для ручного расчёта E
    ui->lblCalcParamsE_Point1_x->setText (QString::number (CalcManual_Point1_Epsylon1));
    ui->lblCalcParamsE_Point1_y->setText (QString::number (CalcManual_Point1_Sigma1  ));
    ui->lblCalcParamsE_Point2_x->setText (QString::number (CalcManual_Point2_Epsylon1));
    ui->lblCalcParamsE_Point2_y->setText (QString::number (CalcManual_Point2_Sigma1  ));

    // отрисовка выбора режима расчёта ручной/автоматический
    if ((!flagIn_on_rbtCalcParamsE_Auto_clicked) && (!flagIn_on_rbtCalcParamsE_Manual_clicked))
    {
        if (CalcModeE == etancalcmodeMANUAL)
        {
            ui->rbtCalcParamsE_Auto  ->setChecked (false);
            ui->rbtCalcParamsE_Manual->setChecked (true );
        }
        else
        {
            ui->rbtCalcParamsE_Auto  ->setChecked (true );
            ui->rbtCalcParamsE_Manual->setChecked (false);
        }
    }

    // вывод значения в текстовом виде
    if (result)
    {
//      ui->lblCalcEtangent->setText (QString::number(NewCalcVal_Etangent));
//      ui->lblCalcPuasson ->setText (QString::number(NewCalcVal_Puasson ));
        ui->lblCalcEur->setText (QString::number(NewCalcVal_Dilatan));
    }
    else
    {
//      ui->lblCalcEtangent->setText (QString("???"));
//      ui->lblCalcPuasson ->setText (QString("???"));
        ui->lblCalcEur->setText (QString("???"));
    }

    return result;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/*   расчёт значения угла дилатансии                                */
/*------------------------------------------------------------------*/
bool DialogProcessPrs3DILATAN :: CalcDILATAN ()
{
    bool result = false;
    double k_a, k_b;
    TMathMethods math_methods;

    // В случае, когда одновременно отображается график только одного
    // эксперимента (как данном в случае, или, например, при расчёте Cu)
    // и не требуется дополнительно выбирать график, по которому будет
    // производиться расчёт, расчёт ведётся по первому (и единственному)
    // выбранному эксперименту
    SelectedGraphForCalc = 0;

    if ((SelectedGraphForCalc < 0) || (SelectedGraphForCalc >= GparhsForCalc.count()))
    {
        return false;
    }

    int sel_idx = GparhsForCalc[SelectedGraphForCalc].ObrazecIdxInList;
    if (sel_idx <  0                                                ) return false;
    if (sel_idx >= ExperimentDataOfObrazcyForUseInProcessing.count()) return false;

    // сброс результата перед началом расчёта
    NewCalcVal_Dilatan = -1.0;

    // ----- расчёт угла дилатансии ----- //

    // # Сначала подготовительные действия

    // Находим число точек данных, на всякий случай проверяя,
    // вдруг по какеим-то нужным параметрам число точек почему-то
    // меньше. Такого быть не должно, но проверка не помешает.
    int n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1.count ();
    if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1  .count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1  .count ();
    if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Deviator.count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Deviator.count ();
    if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1.count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1.count ();
    if (ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV.count () < n) n = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV.count ();

    // подготовительные действия:
    // заполнение массивов Epsylon1 и EpsylonV
    double arr_epsylon1 [n], arr_epsylonv [n];
    for (int i=0; i<n; i++)
    {
        arr_epsylon1 [i] = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [i];
        arr_epsylonv [i] = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV [i];
    }
    math_methods.SetDataPointArray (arr_epsylon1, arr_epsylonv, n);
    math_methods.PPA_SetPolynomPower (4);
    math_methods.PPA_SetApproximationArea (20);

    // # Теперь нужно определить опорную точку, в которой будет искаться угол дилатансии

    int base_point_idx = -1;

    // Опорная точка может быть найдена автоматически или в ручном режиме.

    if (CalcManAutoMode == macalcmodeAUTO)
    {
        // ## поиск опорной точки в автоматическом режиме

        // Опорная точка - это точка разрушения образца, если она имеет
        // выраженный характер.
        // В случае невозможности однозначного определения участка разрушения
        // образца или фиксации разрушения при достижении Epsylon1 = 0.15,
        // угол дилатансии определяют для участка максимального наклона
        // кривой в координатах Epsylon1 (абсцисса) - EpsylonV (ордината)

        // ### Попытка найти опорную точку как точку разрушения образца.

        // Принцип поиска следующий: ищется точка максимального значения
        // девиатора на участке нагружения (CTC). Если она находится в
        // пределах деформации Epsylon1 < 0.15, то это и будет опорная точка

        // поиск 1-ой точки, относящейся к основной фазе эксперимента
        int first_act_point = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].FirstCTCPoint;
        if (first_act_point  < 0) first_act_point = 0;
        if (first_act_point >= n) first_act_point = 0;
        // поиск точки с максимальным значением девиатора напряжений
        double deviator_max    = 0.0;
        double epsylon1_devmax = 0.0;
        int    idx_devmax = -1;
        for (int i=first_act_point; i<n; i++)
        {
            double deviator_cur = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Deviator [i];
            double epsylon1_cur = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [i];
            if (deviator_cur > deviator_max)
            {
                deviator_max    = deviator_cur;
                epsylon1_devmax = epsylon1_cur;
                idx_devmax = i;
            }
        }
        // сравнение отн. вертикальной деформации в точке максимального
        // девиатора с границей 0.15, считающейся достаточным признаком разрушения
        // если всё в порядке, то опорная точка найдена
        /// \todo !!!ATT!!! Величину Epsylon1 = 0.15 лучше сделать единой
        ///       константой, задаваемой, например, в experiment_data.h
        if (epsylon1_devmax < 0.15)
        {
            base_point_idx = idx_devmax;
        }

        // ### Если точку разрушения образца найти не удалось, то ищем
        //     точку максимального наклона кривой EpsylonV от Epsylon1

        if (base_point_idx < 0)
        {
            // проход по всем точкам участка нагрузки (CTC), вычисление для
            // каждой её производной и поиск максимальной
            double deriv_max = 0.0;
            int    idx_derivmax = -1;

            for (int i=first_act_point; i<n; i++)
            {
                double epsylon1_cur = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [i];
                if (epsylon1_cur > 0.15) break;

                double deriv_curr = math_methods.PPA_CalcDerivation (epsylon1_cur);
                if (deriv_curr > deriv_max)
                {
                    deriv_max    = deriv_curr;
                    idx_derivmax = i;
                }
            }

            if (deriv_max > 0.0)
            {
                base_point_idx = idx_derivmax;
            }
        }

        // если найдена опорная точка, то к ней приравнивается
        // точка для расчёта, она же первая (из двух) точка для
        // отображения расчётных построений
        if (base_point_idx >= 0)
        {
            CalcManual_Point1_Epsylon1 = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [base_point_idx];
            CalcManual_Point1_EpsylonV = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV [base_point_idx];
            CalcManual_Point1_Sigma1   = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1   [base_point_idx];
            CalcManual_Point1_Deviator = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Deviator [base_point_idx];
        }
    }

    else if (CalcManAutoMode == macalcmodeMANUAL)
    {
        // ## поиск опорной точки в ручном режиме
/*
        base_point_idx = -1;

        // если 2-ая точка левее 1-ой, то меняем их местами
        if (CalcManual_Point2_Epsylon1 <= CalcManual_Point1_Epsylon1)
        {
            double tmp1_x, tmp1_y;
            tmp1_x = CalcManual_Point1_Epsylon1;
            tmp1_y = CalcManual_Point1_EpsylonV;
            CalcManual_Point1_Epsylon1 = CalcManual_Point2_Epsylon1;
            CalcManual_Point1_EpsylonV = CalcManual_Point2_EpsylonV;
            CalcManual_Point2_Epsylon1 = tmp1_x;
            CalcManual_Point2_EpsylonV = tmp1_y;
        }
*/
    }

    // # Если опорная точка так и не найдена, то результат не может
    //   быть рассчитан автоматически

    // !!!ATT!!! Внимание, возможно, подобное условие неправильно
    //           отражает смысл отсутствия опорной точки
    if (CalcManual_Point1_Epsylon1 < 0.0) return false;

    // # Расчёт значения угла дилатансии в расчётной точке
    //   Исходная формула из ГОСТ 12248.3 2020
    //   psi = arcsin (delta EpsylonV / (delta EpsylonV - 2 * delta Epsylon1));
    //   Эта формула выражается через производную delta EpsylonV / delta Epsylon1
    //   psi = arcsin (deriv / (deriv - 2));

    // Расчёт производной delta EpsylonV / delta Epsylon1
    double deriv;
    deriv = math_methods.PPA_CalcDerivation (CalcManual_Point1_Epsylon1);
//  qDebug () << "CalcDILATAN: " << "deriv = " << deriv;
    // Расчёт собственно угла дилатансии
    double divider = deriv - 2.0;
//  qDebug () << "CalcDILATAN: " << "divider = " << divider;
    if (fabs (divider) < 1.0e-5) return false; // это чтобы потом не делить на 0
    double sin_psi;
    sin_psi = deriv / divider;
    if (fabs (sin_psi) > 1.0) return false; // в мирное время абсолютное значение синуса не может быть больше 1
//  qDebug () << "CalcDILATAN: " << "sin_psi = " << sin_psi;
    double psi = asin (sin_psi) * 180.0 / 3.14159265354; // нахождение угла в градусах
//  qDebug () << "CalcDILATAN: " << "psi = " << psi;
    NewCalcVal_Dilatan = psi;

    // # Уставновка второй точки, используемой для отображения
    //   графика производной delta EpsylonV / delta Epsylon1
    //   (касательной к графику EpsylonV от Epsylon1)

    // В качестве первой точки прямой выступает базовая опорная точка,
    // её присвоение уже сделано выше. А в качестве второй точки
    // берётся граница графика, наиболее удалённая (по Epsylon1) от
    // первой точки.
    double p_0 = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [0  ];
    double p_k = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [n-1];
    double d_0 = fabs (CalcManual_Point1_Epsylon1 - p_0);
    double d_k = fabs (CalcManual_Point1_Epsylon1 - p_k);
    int idx_p2 = (d_0 > d_k) ? 0 : (n-1);
    CalcManual_Point2_Sigma1   = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Sigma1   [idx_p2];
    CalcManual_Point2_Deviator = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Deviator [idx_p2];
    CalcManual_Point2_Epsylon1 = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].Epsylon1 [idx_p2];
//  CalcManual_Point2_EpsylonV = ExperimentDataOfObrazcyForUseInProcessing[sel_idx].EpsylonV [idx_p2];
    CalcManual_Point2_EpsylonV = CalcManual_Point1_EpsylonV + deriv * (CalcManual_Point2_Epsylon1 - CalcManual_Point1_Epsylon1);

//  qDebug () << "CalcDILATAN: " << "CalcManual_PointX_Epsylon1 = " << CalcManual_Point1_Epsylon1 << " - " << CalcManual_Point2_Epsylon1;
//  qDebug () << "CalcDILATAN: " << "CalcManual_PointX_EpsylonV = " << CalcManual_Point1_EpsylonV << " - " << CalcManual_Point2_EpsylonV;
//  qDebug () << "CalcDILATAN: " << "NewCalcVal_Dilatan = " << NewCalcVal_Dilatan;


    FlagBasePointLineParams_EpsylonV_IsUnknown = true ;
    FlagBasePointLineParams_Deviator_IsUnknown = true ;
    FlagTangentLineParams_IsUnknown            = true ;

    // ## Определение наличия параметров для отображения базовой
    // (опорной) точки на диаграмме EpsylonV от Epsylon1

    // Для этого отображения достаточно знать значения EpsylonV и Epsylon1
    // в точке расчёта (для дилатансии она хранится в базе как точка 1)
    if ((TVoidValueWork::HasValue(CalcManual_Point1_Epsylon1)) && (TVoidValueWork::HasValue(CalcManual_Point1_EpsylonV)))
    {
        FlagBasePointLineParams_EpsylonV_IsUnknown = false;
    }

    // ## Определение наличия параметров для отображения базовой
    // (опорной) точки на диаграмме Deviator от Epsylon1.

    // Для этого отображения достаточно знать значения EpsylonV и Deviator
    // в точке расчёта (для дилатансии она хранится в базе как точка 1)
    if ((TVoidValueWork::HasValue(CalcManual_Point1_Epsylon1)) && (TVoidValueWork::HasValue(CalcManual_Point1_Deviator)))
    {
        FlagBasePointLineParams_Deviator_IsUnknown = false;
    }

    // ## Расчёт k_a, k_b и из них CalcEtangentCoefB по значениям
    // CalcEtangentManual_Point1_Epsylon1,  CalcEtangentManual_Point1_EpsylonV
    // CalcEtangentManual_Point2_Epsylon1 и CalcEtangentManual_Point2_EpsylonV
    if (!FlagBasePointLineParams_EpsylonV_IsUnknown && (TVoidValueWork::HasValue(CalcManual_Point2_Epsylon1)) && (TVoidValueWork::HasValue(CalcManual_Point2_EpsylonV)))
    {
        double dx = (CalcManual_Point2_Epsylon1 - CalcManual_Point1_Epsylon1);
        // если точки не отличаются по координате x (epsylon1), то
        // расчёт невозможен
        if (fabs (dx) > 1.0e-5)
        {
            // сбрасываем признак отсутствия достаточной
            // информации для построения касательной линии
            FlagTangentLineParams_IsUnknown = false;
        }
    }

    result = true;

    return result;
}


/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: ShowReportPanel ()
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
void DialogProcessPrs3DILATAN :: on_btnReportCreate_clicked ()
{
    if (ExperimentDataOfObrazcyForUseInProcessing.count() < 1) return;

// временный способ указать какой тип обработки PRS3 используется,
// чтобы знать, с какой таблицей в БД иметь дело.
// может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
if (ProcessType != "PRS3")
{
    // Расчёт дилатансии есть только в новых версиях, работающих
    // объединённой таблицей "PRS3"
}
else
{
    pMainObject->MakeWithDialogReportOfProcess_Prs3 (pProbaDataModel, ProcessData, QString (""));
    ShowReportPanel ();
}
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN::on_btnReportView_clicked()
{
    QString reports_dir = TDataManager::ReportParams_OLD.ReportsDir.absolutePath ();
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
void DialogProcessPrs3DILATAN::on_btnReportDelete_clicked()
{
    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта ";

    question_str = question_str + "E, ν";
    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return;

    ProcessData.ReportFileName = "";

    pMainObject->DBDelReportFileName_Prs3_E   (&ProcessData);

    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: on_btnReportNew_clicked ()
{
    on_btnReportCreate_clicked ();
}
/*------------------------------------------------------------------*/
bool DialogProcessPrs3DILATAN :: WasReportMade (QString &argReportFileName)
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

void DialogProcessPrs3DILATAN::on_btnTest1_clicked()
{
    if (ui->stkDiagramms->currentIndex() != 5) ui->stkDiagramms->setCurrentIndex (5);
    else                                       ui->stkDiagramms->setCurrentIndex (4);
}
/*------------------------------------------------------------------*/



void DialogProcessPrs3DILATAN :: on_btnCalcParam_clicked()
{
    if (CalcParamsIsVisible) HideCalcParams ();
    else                     ShowCalcParams ();
}

void DialogProcessPrs3DILATAN :: ShowCalcParams ()
{
    ui->grpCalcParams->setVisible (true );
    ui->btnCalcParam->setText ("Скрыть параметры");

    CalcParamsIsVisible = true ;
}
void DialogProcessPrs3DILATAN :: HideCalcParams ()
{
    ui->grpCalcParams->setVisible (false);
    ui->btnCalcParam->setText ("Показать параметры");

    CalcParamsIsVisible = false;
}

void DialogProcessPrs3DILATAN::on_btnCalcParams_Point1_clicked()
{
    // если мы уже находились в режиме выбора 1-ой точки, то
    // данное нажатие кнопки (оно повторное) отключает данный режим
    // и возвращаемся к режиму выбора графика
    if (MouseClickOnGraphMode == 1)
    {
        MouseClickOnGraphMode = 0;

        ui->btnCalcParams_Point1->setText ("Задать");
        ui->btnCalcParams_Point1->setStyleSheet ("background-color:lightgray");
//      ui->btnCalcParams_Point2->setText ("Задать");
//      ui->btnCalcParams_Point2->setStyleSheet ("background-color:lightgray");

        pGraphTracer->setGraph (0);
        pGraphTracer->setStyle (QCPItemTracer :: tsNone );

        ui->pltCalcEpsylon1EpsylonVDeviator->setInteraction(QCP::iSelectPlottables, true );
        ui->pltCalcEpsylon1EpsylonVDeviator->replot ();
    }

    // если данное нажатие первичное, то есть, если мы до этого
    // не находились в режиме выбора 1-ой точки, то переходим
    // к этому режиму
    else
    {
        // поиск номера выделенного графика
#ifdef __DELETED_FRAGMENT__
        QList <QCPGraph *> sel_graphs = ui->pltCalcEpsylon1EpsylonVDeviator->selectedGraphs ();
        int sel_count = sel_graphs.count ();
//      qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_count;
        SelectedGraphForCalc = -1;
        if (sel_count > 0)
        {
            for (int i=0; i<GparhsForCalc.count(); i++)
            {
                if (GparhsForCalc[i].pGraph == sel_graphs[0]) {SelectedGraphForCalc = i; break;}
            }
//          ui->lblCalcEHint->setText ("");
        }
        else return;
#endif /*__DELETED_FRAGMENT__*/
        // В случае, когда одновременно отображается график только одного
        // эксперимента (как данном в случае, или, например, при расчёте Cu)
        // и не требуется дополнительно выбирать график, по которому будет
        // производиться расчёт, расчёт ведётся по первому (и единственному)
        // выбранному эксперименту
        SelectedGraphForCalc = 0;

        if ((SelectedGraphForCalc < 0) || (SelectedGraphForCalc >= GparhsForCalc.count())) return;

        MouseClickOnGraphMode = 1;

        ui->btnCalcParams_Point1->setText ("Завершить");
        ui->btnCalcParams_Point1->setStyleSheet ("background-color:lightgreen");
//      ui->btnCalcParams_Point2->setText ("Задать");
//      ui->btnCalcParams_Point2->setStyleSheet ("background-color:lightgray" );

        ui->pltCalcEpsylon1EpsylonVDeviator->setInteraction(QCP::iSelectPlottables, false);

        GparhsForCalc[SelectedGraphForCalc].pGraph->setSelected (true);
    }

    return;
}

#ifdef __DELETED_FRAGMENT__
void DialogProcessPrs3DILATAN::on_btnCalcParams_Point2_clicked()
{
    // если мы уже находились в режиме выбора 2-ой точки, то
    // данное нажатие кнопки (оно повторное) отключает данный режим
    // и возвращаемся к режиму выбора графика
    if (MouseClickOnGraphMode == 2)
    {
        MouseClickOnGraphMode = 0;

        ui->btnCalcParamsE_Point1->setText ("Задать");
        ui->btnCalcParamsE_Point2->setText ("Задать");
        ui->btnCalcParamsE_Point1->setStyleSheet ("background-color:lightgray");
        ui->btnCalcParamsE_Point2->setStyleSheet ("background-color:lightgray");

        pGraphTracer->setGraph (0);
        pGraphTracer->setStyle (QCPItemTracer :: tsNone );

        ui->pltCalcEpsylon1EpsylonVDeviator->setInteraction(QCP::iSelectPlottables, true );
        ui->pltCalcEpsylon1EpsylonVDeviator->replot ();
    }

    // если данное нажатие первичное, то есть, если мы до этого
    // не находились в режиме выбора 2-ой точки, то переходим
    // к этому режиму
    else
    {
        // поиск номера выделенного графика
        QList <QCPGraph *> sel_graphs = ui->pltCalcEpsylon1EpsylonVDeviator->selectedGraphs ();
        int sel_count = sel_graphs.count ();
//      qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_count;
        SelectedGraphForCalc = -1;
        if (sel_count > 0)
        {
            for (int i=0; i<GparhsForCalc.count(); i++)
            {
                if (GparhsForCalc[i].pGraph == sel_graphs[0]) {SelectedGraphForCalc = i; break;}
            }
//          ui->lblCalcEHint->setText ("");
        }
        else return;

        if ((SelectedGraphForCalc < 0) || (SelectedGraphForCalc >= GparhsForCalc.count())) return;

        MouseClickOnGraphMode = 2;

        ui->btnCalcParamsE_Point1->setText ("Задать"   );
        ui->btnCalcParamsE_Point2->setText ("Завершить");
        ui->btnCalcParamsE_Point1->setStyleSheet ("background-color:lightgray" );
        ui->btnCalcParamsE_Point2->setStyleSheet ("background-color:lightgreen");

        ui->pltCalcEpsylon1EpsylonVDeviator->setInteraction(QCP::iSelectPlottables, false);

        GparhsForCalc[SelectedGraphForCalc].pGraph->setSelected (true);
    }

    return;
}
#endif /*__DELETED_FRAGMENT__*/

void DialogProcessPrs3DILATAN :: on_rbtCalcParams_Auto_clicked ()
{
    CalcManAutoMode = macalcmodeAUTO  ;
    ui->lblCalcDilatan->setText (QString("расчёт"));

    flagIn_on_rbtCalcParams_Auto_clicked   = true ;
    SlotRepaintAndRecalc ();
    flagIn_on_rbtCalcParams_Auto_clicked   = false;
}

void DialogProcessPrs3DILATAN :: on_rbtCalcParams_Manual_clicked ()
{
    CalcManAutoMode = macalcmodeMANUAL;
    ui->lblCalcDilatan->setText (QString("расчёт"));

    flagIn_on_rbtCalcParams_Manual_clicked = true ;
    SlotRepaintAndRecalc ();
    flagIn_on_rbtCalcParams_Manual_clicked = false;
}

void DialogProcessPrs3DILATAN :: on_chkShowCalcLines_clicked()
{
    SlotRepaintAndRecalc ();
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: MakeDataForReport (TReportParamsPrs3 &argReportPrs3)
{
    if (ExperimentDataOfObrazcyForUseInProcessing.count() < 1) return;

    int obrazec_idx_for_common_data = 0; // образец, из данных которого будут взяты некоторые общие данные для отчёта
//  int obrazec_idx_for_sigma3_fic  = 0; // образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к Fi, C
//  int obrazec_idx_for_sigma3_e    = 0; // образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к E
    int obrazec_idx_for_sigma3      = 0; // образец, из данных которого будут взята sigma3 для листа отчёта
//  double sigma3_max;

    // выбираем образец, из данных которого будут взяты некоторые общие данные для отчёта
    // находим первый образец, используемый в вычислениях (хоть Fi, C, хоть E)
    for (int i=0; i<ExperimentDataOfObrazcyForUseInProcessing.count(); i++)
    {
        if (ExperimentDataOfObrazcyForUseInProcessing[i].UsedInProcFlag) {obrazec_idx_for_common_data = i; break;}
    }
    // выбираем образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к E
    obrazec_idx_for_sigma3 = obrazec_idx_for_common_data;
    // находим первый образец, используемый в вычислениях E (такой, вообще-то, должен быть один)
    for (int i=0; i<ExperimentDataOfObrazcyForUseInProcessing.count(); i++)
    {
        if (ExperimentDataOfObrazcyForUseInProcessing[i].UsedInProcFlag) {obrazec_idx_for_sigma3 = i; break;}
    }

        switch (ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].ExperimentSchema.GetValue())
        {
            case TNN_KN_KD::NN : TDataManager :: ReportParams_OLD.ExperimentSchema = "НН"; TDataManager :: ReportParams_OLD.ShowPporeFlag = false; break;
            case TNN_KN_KD::KN : TDataManager :: ReportParams_OLD.ExperimentSchema = "КН"; TDataManager :: ReportParams_OLD.ShowPporeFlag = true ; break;
            case TNN_KN_KD::KD : TDataManager :: ReportParams_OLD.ExperimentSchema = "КД"; TDataManager :: ReportParams_OLD.ShowPporeFlag = false; break;
            default            : TDataManager :: ReportParams_OLD.ExperimentSchema = "  "; TDataManager :: ReportParams_OLD.ShowPporeFlag = false;
        }
        if (argReportPrs3.UseSchemaFullName)
        {
            argReportPrs3.ExperimentCommonParams_DILATAN.Schema = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_sigma3].ExperimentSchema.GetValueStringRusLong ();
        }
        else
        {
            argReportPrs3.ExperimentCommonParams_DILATAN.Schema = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_sigma3].ExperimentSchema.GetValueStringRus ();
        }

        TDataManager :: ReportParams_OLD.ExperimentMode   = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].ExperimentMode ;
        TDataManager :: ReportParams_OLD.ObrazecDiameter  = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        TDataManager :: ReportParams_OLD.ObrazecHeight    = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
//      TDataManager :: ReportParams_OLD.ConsPressMpa_FiC = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_sigma3_fic ].Sigma3 / 1000.0; // перевод из кПа в МПа
//      TDataManager :: ReportParams_OLD.ConsPressMpa_E50 = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_sigma3_e   ].Sigma3 / 1000.0; // перевод из кПа в МПа
        TDataManager :: ReportParams_OLD.ConsPressMpa_E50 = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_sigma3     ].Sigma3 / 1000.0; // перевод из кПа в МПа
        TDataManager :: ReportParams_OLD.EquipmentName    = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].Equipment;

        argReportPrs3.ExperimentCommonParams_DILATAN.Mode             = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].ExperimentMode ;
        argReportPrs3.ExperimentCommonParams_DILATAN.ObrazecDiameter  = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        argReportPrs3.ExperimentCommonParams_DILATAN.ObrazecHeight    = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
        argReportPrs3.ExperimentCommonParams_DILATAN.EquipmentName    = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].Equipment;
        argReportPrs3.ExperimentCommonParams_DILATAN.DATE             = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].DATE;
        argReportPrs3.ConsPressMpa_DILATAN                            = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_sigma3     ].Sigma3 / 1000.0; // перевод из кПа в МПа
        argReportPrs3.ExperimentCommonParams_DILATAN.SoilState        = ExperimentDataOfObrazcyForUseInProcessing[obrazec_idx_for_common_data].GruntState;

        // чтобы учесть настройкм вывода графиков в отчётах, устанавливаем настройки и вывзываем перерисовку всего
        Report_Plot_Format.EpsylonDirection_Down = (argReportPrs3.AxisDir_Plot_Epsylon == reppltaxisdirDown);
        Report_Plot_Format.Pressure_Unit_MPa     = ((argReportPrs3.Format_Plot_Pressure.UnitName.toUpper() == "MPA") ||
                                                    (argReportPrs3.Format_Plot_Pressure.UnitName.toUpper() == "МПА")  );
        SlotShowProcessedData ();

        // чтобы передать изображение графиков отчётова
        // сначала делаем их видимыми, потом копируем, потом снова скрываем
        {
            int cur_opened_page_index = ui->stkDiagramms->currentIndex();
            // открываем панель с графиками отчётов
            ui->stkDiagramms->setCurrentIndex (5);

            TDataManager :: ReportParams_OLD.PlotDilatan_EpsylonV = ui->pltReportEpsylon1EpsylonV->toPixmap (ui->pltReportEpsylon1EpsylonV->viewport().width(), ui->pltReportEpsylon1EpsylonV->viewport().height(), 2.0);
            TDataManager :: ReportParams_OLD.PlotDilatan_Deviator = ui->pltReportEpsylon1Deviator->toPixmap (ui->pltReportEpsylon1Deviator->viewport().width(), ui->pltReportEpsylon1Deviator->viewport().height(), 2.0);

            argReportPrs3.PlotDilatan_EpsylonV = ui->pltReportEpsylon1EpsylonV->toPixmap (ui->pltReportEpsylon1EpsylonV->viewport().width(), ui->pltReportEpsylon1EpsylonV->viewport().height(), 2.0);
            argReportPrs3.PlotDilatan_Deviator = ui->pltReportEpsylon1Deviator->toPixmap (ui->pltReportEpsylon1Deviator->viewport().width(), ui->pltReportEpsylon1Deviator->viewport().height(), 2.0);

            ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);
        }


        // отображение рассчитанных значений Fi, C, E
//      argReportPrs3.Fi  = ProcessData.Fi ;
//      argReportPrs3.C   = ProcessData.C  ;
//      argReportPrs3.E50 = ProcessData.Get_Old_E_E50 ();
//      argReportPrs3.E50      = ProcessData.Get_E50      ();
//      argReportPrs3.Etangent = ProcessData.Get_Etangent ();
//      argReportPrs3.Puasson  = ProcessData.Puasson;
        argReportPrs3.Dilatan  = ProcessData.Dilatan;
//      argReportPrs3.Eur = ProcessData.Eur;

        // Занесение необходимых для отчёта данных по каждому из экспериментов
        // Записываются данные только по тем экспериментам, которые используются
        // в расчётах
        TDataManager :: ReportParams_OLD.ExperimentData.clear ();
//      argReportPrs3.ExperimentData.clear ();
        for (int i=0; i<ExperimentDataOfObrazcyForUseInProcessing.count(); i++)
        {
            if (!ExperimentDataOfObrazcyForUseInProcessing[i].UsedInProcFlag) continue;

            TReportExperimentData_Prs3 exp_data;
/*
//          exp_data.Color     = ExperimentDataOfObrazcyForUseInProcessing[i].
            exp_data.Sigma3    = ExperimentDataOfObrazcyForUseInProcessing[i].Sigma3;
            exp_data.Deviator  = ExperimentDataOfObrazcyForUseInProcessing[i].DeviatorMax;
            exp_data.Ppore     = ExperimentDataOfObrazcyForUseInProcessing[i].PorePressMax;
//          exp_data.UsedInFiC = ExperimentDataOfObrazcyForUseInProcessing[i].UsedFlagFIC;
            exp_data.UsedInE50 = ExperimentDataOfObrazcyForUseInProcessing[i].UsedFlagE  ;
            exp_data.Color     = ui->tableWidget->item (i, 0)->backgroundColor ();
*/
            exp_data.Color     = ui->tableWidget->item (i, 0)->backgroundColor ();
            /// @todo UsedInE50, как и UsedInFiC можно будет исключить из структуры @ref TReportExperimentData_Prs3
            exp_data.UsedInE50 = true ;

            // для расчёта модуля в отчёт в таблице данных экспериментов выводят значения для верхней точки линейного интервала
            exp_data.Sigma1    = (CalcManual_Point1_Sigma1 > CalcManual_Point2_Sigma1) ? CalcManual_Point1_Sigma1   : CalcManual_Point2_Sigma1  ;
            exp_data.Epsylon1  = (CalcManual_Point1_Sigma1 > CalcManual_Point2_Sigma1) ? CalcManual_Point1_Epsylon1 : CalcManual_Point2_Epsylon1;

            double h_obr = ExperimentDataOfObrazcyForUseInProcessing[i].ObrazecHeight;
            double d_obr = ExperimentDataOfObrazcyForUseInProcessing[i].ObrazecDiameter;
            double v_obr = (h_obr > 1.0e-2) ? (3.14159265354 * d_obr * d_obr / 4.0 * h_obr) : 0.0;

            exp_data.DeltaH    = exp_data.Epsylon1 * h_obr;
            exp_data.DeltaV    = exp_data.EpsylonV * v_obr;

            exp_data.Sigma3    = ExperimentDataOfObrazcyForUseInProcessing[i].Sigma3;
            exp_data.Deviator  = exp_data.Sigma1 - exp_data.Sigma3;
            exp_data.Ppore     = ExperimentDataOfObrazcyForUseInProcessing[i].PorePressMax;

            TDataManager :: ReportParams_OLD.ExperimentData.append (exp_data);
//          argReportPrs3.ExperimentData_EUR = exp_data;
            argReportPrs3.ExperimentData_DILATAN = exp_data;
        }

}
/*------------------------------------------------------------------*/
void DialogProcessPrs3DILATAN :: CalcPointsP1P2Clear ()
{
    TVoidValueWork::SetNoValue (CalcManual_Point1_Sigma1  );
    TVoidValueWork::SetNoValue (CalcManual_Point2_Sigma1  );
    TVoidValueWork::SetNoValue (CalcManual_Point1_Deviator);
    TVoidValueWork::SetNoValue (CalcManual_Point2_Deviator);
    TVoidValueWork::SetNoValue (CalcManual_Point1_Epsylon1);
    TVoidValueWork::SetNoValue (CalcManual_Point2_Epsylon1);
    TVoidValueWork::SetNoValue (CalcManual_Point1_EpsylonV);
    TVoidValueWork::SetNoValue (CalcManual_Point2_EpsylonV);
}
/*------------------------------------------------------------------*/
