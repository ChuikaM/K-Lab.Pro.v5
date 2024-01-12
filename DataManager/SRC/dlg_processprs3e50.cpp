#include "dlg_processprs3e50.h"
//#include "ui_dialogprocessprs3e50.h"
#include "ui_dlg_processprs3e50.h"

#include "math_methods.h"
#include "reportparamsdialog.h"

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL


/*==================================================================*/
/*                методы класса DialogProcessPrs3E50                */
/*==================================================================*/



/*------------------------------------------------------------------*/
/*                           конструктор                            */
/*------------------------------------------------------------------*/
DialogProcessPrs3E50 :: DialogProcessPrs3E50 (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogProcessPrs3E50)
{
    ui->setupUi(this);

    setWindowTitle ("Обработка данных эксперимента7");

//  setAttribute (Qt::WA_DeleteOnClose);

/*
    ui->btnDiagramm1->setVisible (false);
    ui->btnDiagramm2->setVisible (false);
    ui->btnDiagramm0->setVisible (false);

    ui->btnOk    ->setVisible (false);
    ui->btnCancel->setVisible (false);
*/
    pMainObject = 0;
    pProbaDataModel = 0;
    Obrazcy.clear ();
    ProcessDataForObrazcy.clear ();
    pExperimentData = 0;
    ColorSelectCounter = -1;
    SelectedGraphForCalcE = -1;
    GraphCalcEMaxSigma1   = 0;
    GraphCalcESigma1_50   = 0;
    GraphCalcEEpsylon1_50 = 0;
    GraphCalcESecant      = 0;
    GraphCalcETangent     = 0;
    GraphEMaxSigma1   = 0;
    GraphESigma1_50   = 0;
    GraphEMinSigma1   = 0;
    GraphEEpsylon1_50 = 0;
    GraphESecant      = 0;
    GraphETangent     = 0;

    MainMode = mainmodeView;
    CalcMode = calcmodeNone;

    UsingForFiC.clear ();
    UsingForE  .clear ();

//  ReportFileName = "";

    QObject :: connect (ui->btnOk, SIGNAL(clicked()), this, SLOT(SlotApply()));

    ui->pltSigmaEpsylon  ->xAxis->setLabel ("Отн. вертикальная деформация ε1    .");
    ui->pltSigmaEpsylon  ->yAxis->setLabel ("Главное напряжения Ϭ1, кПа    ." );

    ui->pltSigmaEpsylon_0->xAxis->setLabel ("Отн. вертикальная деформация ε1    .");
    ui->pltSigmaEpsylon_0->yAxis->setLabel ("Главное напряжения Ϭ1, кПа    ." );

    ui->pltSigmaEpsylon_2->xAxis->setLabel ("Отн. вертикальная деформация ε1    .");
    ui->pltSigmaEpsylon_2->yAxis->setLabel ("Главное напряжения Ϭ1, кПа    ." );

    ui->pltReportDeviatorEpsylon->xAxis->setLabel ("Отн. вертикальная деформация ε1    .");
    ui->pltReportDeviatorEpsylon->yAxis->setLabel ("Девиатор напряжений Ϭ1-Ϭ3, кПа    ." );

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
//  QObject :: connect (ui->pltSigmaEpsylon_2, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(SlotPlotCalcEMouseClick(QMouseEvent*)));
    QObject :: connect (ui->pltSigmaEpsylon_2, SIGNAL(mousePress (QMouseEvent*)), this, SLOT(SlotPlotCalcEMouseClick (QMouseEvent*)));
    QObject :: connect (ui->pltSigmaEpsylon_2, SIGNAL(selectionChangedByUser ()), this, SLOT(SlotPlotCalcESelectChanged ()));

#ifdef __DELETED_FRAGMENT__
    // сделано для перерасчёта координат при изменении размера графика Кулона-Мора
    // (чтобы круги продолжали выглядеть кругами)
//  QObject :: connect (ui->pltCoulombMohr_2, SIGNAL (beforeReplot ()), this, SLOT(SlotRepaintAndRecalc ()));
//  QObject :: connect (ui->pltCoulombMohr_0, SIGNAL (beforeReplot ()), this, SLOT(SlotShowProcessedData ()));
    QObject :: connect (ui->pltCoulombMohr_2, SIGNAL (beforeReplot ()), this, SLOT(SlotSetRangeCoulombMohr_2 ()));
    QObject :: connect (ui->pltCoulombMohr_0, SIGNAL (beforeReplot ()), this, SLOT(SlotSetRangeCoulombMohr_0 ()));
    QObject :: connect (ui->pltReportCoulombMohr, SIGNAL (beforeReplot ()), this, SLOT(SlotSetRangeReportCoulombMohr ()));
#endif /*__DELETED_FRAGMENT__*/

//  SetFCE_FC_E (fce_fc_eMODE_FCE);
    SomePrepare ();

    ui->spnE ->setEnabled (false);

    ui->btnTest1->setVisible (false);

    // первоначальная установка параметров расчёта E (Etangent)
    CalcModeEtangent = etancalcmodeAUTO;
    CalcEtangentManual_Point1_Epsylon1 = 0.0;
    CalcEtangentManual_Point1_Sigma1   = 0.0;
    CalcEtangentManual_Point2_Epsylon1 = 0.0;
    CalcEtangentManual_Point2_Sigma1   = 0.0;

    FlagCalcEtangentCoefB_IsUnknown = true ;

    // первоначальное скрытие параметров расчёта E
//  ui->grpCalcParamsE ->setVisible (false);
//  ui->rbtCalcE50     ->setVisible (false);
//  ui->rbtCalcEtangent->setVisible (false);
//  ui->btnCalcParamE  ->setVisible (false);
    HideCalcParamsE ();

    // первоначальная установка выбора расчёта E50. а не E (Etangent)
//  ui->rbtCalcE50->setChecked (true );

    // режим использования нажатия мышки на графике обычный - выбор кривой для расчёта
    MouseClickOnGraphMode = 0;
    // для возможности отмечать мышью точки на графике:
    pGraphTracer = new QCPItemTracer (ui->pltSigmaEpsylon_2);

    // снятие признаков "отображать линии, иллюстрирующие расчёты"
    ui->chkShowCalcLines_E50     ->setChecked (true );
//  ui->chkShowCalcLines_Etangent->setChecked (false);

    ui->rbtCalcParamsE_Auto  ->setChecked (true );
    ui->rbtCalcParamsE_Manual->setChecked (false);

    flagIn_on_rbtCalcParamsE_Auto_clicked   = false;
    flagIn_on_rbtCalcParamsE_Manual_clicked = false;

    ui->lblCalcE50_unit    ->setVisible (false);
//  ui->lblCalctangent_unit->setVisible (false);

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);


    ui->btnCalcParamE->setVisible (false);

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
DialogProcessPrs3E50 :: ~DialogProcessPrs3E50 ()
{
    delete ui;
}

/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SetMainObject (TDataManager *argpMainObject)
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
void DialogProcessPrs3E50 :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SomePrepare ()
{
    ui->lblTitleE      ->setVisible (true );    ui->spnE      ->setVisible (true );    ui->lblUnitsE      ->setVisible (true );
//  ui->lblTitlePuasson->setVisible (true );    ui->spnPuasson->setVisible (true );    ui->lblUnitsPuasson->setVisible (true );

    ui->grpSigmaEpsylon_3->setVisible (true );

    if (ui->tableWidget->columnCount() > 3)
    {
        ui->tableWidget->setColumnHidden (1, true );
        ui->tableWidget->setColumnHidden (2, false);
    }
}
/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
void DialogProcessPrs3E50 :: SetFCE_FC_E (TFCE_FC_E_Mode mode)
{
    FCE_FC_E_Mode = mode;

    bool visible_fc = true;
    bool visible_e  = true;
    bool is_shear = (mode == fce_fc_eMODE_FC_SHEAR);

    if      (mode == fce_fc_eMODE_FC) visible_e  = false;
    else if (is_shear               ) visible_e  = false;
    else if (mode == fce_fc_eMODE_E ) visible_fc = false;

    ui->lblTitleFi->setVisible (visible_fc);    ui->spnFi->setVisible (visible_fc);    ui->lblUnitsFi->setVisible (visible_fc);
    ui->lblTitleC ->setVisible (visible_fc);    ui->spnC ->setVisible (visible_fc);    ui->lblUnitsC ->setVisible (visible_fc);
    ui->lblTitleE ->setVisible (visible_e );    ui->spnE ->setVisible (visible_e );    ui->lblUnitsE ->setVisible (visible_e );

    ui->grpSigmaEpsylon_3->setVisible (visible_e );
    ui->grpShear         ->setVisible (is_shear);

    if (ui->tableWidget->columnCount() > 3)
    {
        ui->tableWidget->setColumnHidden (1, !visible_fc);
        ui->tableWidget->setColumnHidden (2, !visible_e );
    }
}
#endif /*__DELETED_FRAGMENT__*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SetProbaDataModel (QAbstractItemModel *pModel)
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

    UsingForFiC.clear ();
    UsingForE  .clear ();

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

        UsingForFiC.append (false);
        UsingForE  .append (false);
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
                      "Ϭ3 = " + QString::number (ProcessDataForObrazcy.at(i).Sigma3) +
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
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
//void DialogProcessPrs3E50 :: GetProbaDataModel (QAbstractItemModel *pModel)
QAbstractItemModel * DialogProcessPrs3E50 :: GetProbaDataModel ()
{
    return pProbaDataModel;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SetData (TDBTableProcess_Prs3 &argProcessData)
{
    ProcessData = argProcessData;
//  if (ProcessData == 0) return;

    SlotShowProcessedData ();

    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: GetData (TDBTableProcess_Prs3 &argProcessData)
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
void DialogProcessPrs3E50 :: SlotShowProcessedData ()
{   /*
VAR: */
    // данные для заполнения графиков диаграмм Кулона-Мора
    QVector <double> sigma;
    QVector <double> tau  ;
    double sigma3;
    double max_sigma1;
//  int r_intervals = 100; // число отрезков, из которых строится круг на графике

    // данные для заполнения графиков диаграмм Напряжение-Деформация
/*
    QVector <double> epsylon1;
    QVector <double> deviator;
    double           max_epsylon1;
    double           max_deviator;
    QVector <double> sigma1;
*/
    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;

    double sigma_0    = 0.0, sigma_k    = 0.0, tau_0      = 0.0, tau_k      = 0.0; // границы графика диаграммы Кулона
    double epsylon1_0 = 0.0, epsylon1_k = 0.0, deviator_0 = 0.0, deviator_k = 0.0; // границы графика диаграммы Напряжение-Деформация
    double sigma1_0   = 0.0, sigma1_k   = 0.0; // границы графика диаграммы Напряжение-Деформация для расчёта E

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

    bool used_flag_fic, used_flag_e;
    int  count_fic = 0, count_e = 0;

//  QCPGraph *gr_epsylon1_sigma1       = 0;
//  QCPGraph *gr_rep_epsylon1_deviator = 0;
    QCPCurve *p_curve_epsylon1_sigma1       = 0;
    QCPCurve *p_curve_rep_epsylon1_deviator = 0;

    QVector <double> gr_scaled_data_deviator;
    QVector <double> gr_scaled_data_sigma1  ;

    double for_gr_e_epsylon1_min = 0.0;
    double for_gr_e_sigma1_min   = 0.0;
    double for_gr_e_epsylon1_50  = 0.0;
    double for_gr_e_sigma1_50    = 0.0;
    double for_gr_e_epsylon1_max = 0.0;
    double for_gr_e_sigma1_max   = 0.0;

    double for_gr_rep_deveps_epsylon1_min = 0.0;
    double for_gr_rep_deveps_epsylon1_max = 0.0;
    double for_gr_rep_deveps_deviator_min = 0.0;
    double for_gr_rep_deveps_deviator_max = 0.0;

    double  report_pressure_unit_coef = 1.0;
    QString report_pressure_unit_str  = "кПа";

BEGIN:
    Q_UNUSED (sigma)
    Q_UNUSED (tau  )
    Q_UNUSED (sigma3    )
    Q_UNUSED (max_sigma1)
    Q_UNUSED (sigma_0)
    Q_UNUSED (sigma_k)
    Q_UNUSED (tau_0  )
    Q_UNUSED (tau_k  )
    Q_UNUSED (deviator_0)

//  if (ProcessData == 0) return;

    if (Report_Plot_Format.Pressure_Unit_MPa)
    {
        report_pressure_unit_str  = "МПа";
        report_pressure_unit_coef = 0.001;
    }

    // отображение рассчитанных значений Fi, C, E
//  ui->spnFi->setValue (ProcessData.Fi );
//  ui->spnC ->setValue (ProcessData.C  );
//  ui->spnE ->setValue (ProcessData.E50);
    // Значение ProcessData.E50 может быть отрицательным, это означает, что вместо E50
    // используется просто E (Etangent). В любом случае, отображаеться должно
    // положительное значение
//  ui->spnE ->setValue ((ProcessData.E50 >= 0.0) ? ProcessData.E50 : -ProcessData.E50);
    if (ProcessData.Get_Old_E_E50 () >= 0.0)
    {
//      ui->lblTitleE->setText ("E50");
        ui->lblTitleE->setText ("E");
        ui->lblTitle50->setVisible (true);
        ui->spnE ->setValue (ProcessData.Get_Old_E_E50 ());
    }
    else
    {
        ui->lblTitleE->setText ("E");
        ui->lblTitle50->setVisible (false);
        ui->spnE ->setValue (-ProcessData.Get_Old_E_E50 ());
    }
    // первоначально очищаем графики
    ui->pltSigmaEpsylon_0 ->clearGraphs ();
    ui->pltReportDeviatorEpsylon->clearGraphs ();
    ui->pltSigmaEpsylon_0 ->clearPlottables ();
    ui->pltReportDeviatorEpsylon->clearPlottables ();

    for (int i=0; (i<Obrazcy.count()) && (i<UsingForFiC.count()); i++) {UsingForFiC[i] = false;}
    for (int i=0; (i<Obrazcy.count()) && (i<UsingForE  .count()); i++) {UsingForE  [i] = false;}

    // проход по всем образцам (экспериментам)
    for (int i=0; i<Obrazcy.count(); i++)
    {
        // простановка образцам галочек "использован при расчёте Fi, C и E"
        used_flag_fic = false;
        used_flag_e   = false;
        int  obrazec_idx = Obrazcy.at(i).ID;
        QColor trend_color = QColor ();

        // заполнение признака использования данного образца в расчёте Fi, C
        ProcessDataForObrazcy[i].UsedFlagFIC = used_flag_fic;
        // Отображения на чекбоксе признака использования в расчёте Fi, C
        QWidget *fic_item = ui->tableWidget->cellWidget (i, 1);
        if (!fic_item) continue;
        QLabel *fic_label = qobject_cast <QLabel*> (fic_item->layout()->itemAt(0)->widget());
        if (!fic_label) continue;
        fic_label->setText (used_flag_fic ? "YES" : " - ");
        fic_label->setPixmap (used_flag_fic ? QPixmap(":/PICS/Ok_2.png").scaled(QSize(25,25)) : QPixmap(":/PICS/void_02_m.png").scaled(QSize(25,25)));

        // проверка, используется ли данный образец при расчёте E
    // !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
//      if (obrazec_idx == ProcessData.USED_EXP_ID_E50) used_flag_e = true;
        if (obrazec_idx == ProcessData.USED_EXP_E50.ExpID) used_flag_e = true;
        // Считывание цвета отображения данных образца на графике
        if (obrazec_idx == ProcessData.USED_EXP_E50.ExpID) trend_color = ProcessData.USED_EXP_E50.TrendColor;
        // заполнение признака использования данного образца в расчёте E
        ProcessDataForObrazcy[i].UsedFlagE   = used_flag_e;
        // Отображения на чекбоксе признака использования в расчёте E
        QWidget *e_item = ui->tableWidget->cellWidget (i, 2);
        if (!e_item) continue;
        QLabel *e_label = qobject_cast <QLabel*> (e_item->layout()->itemAt(0)->widget());
        if (!e_label) continue;
        e_label->setText (used_flag_e ? "YES" : " - ");
        e_label->setPixmap (used_flag_e ? QPixmap(":/PICS/Ok_2.png").scaled(QSize(25,25)) : QPixmap(":/PICS/void_02_m.png").scaled(QSize(25,25)));

        if ((!used_flag_fic) && (!used_flag_e)) continue;

        // если есть данные о цвете вывода графика, устанавливаем этот цвет соответствующей ячейке в таблице
        if (trend_color.isValid ()) ui->tableWidget->item (i, 0)->setBackgroundColor (trend_color);

        if (used_flag_fic) count_fic ++;
/*
        // находим данные эксперимента для этого образца:
        // сначала считываем значения девиатора и деформации (для диаграмм Напряжение-Деформация)
        bool tmp_result;
        int  first_act_point;
        tmp_result = GetPointsForExperiment (i, epsylon1, deviator, sigma1, max_epsylon1, max_deviator, max_sigma1, sigma3, first_act_point);
        if (!tmp_result) continue;
*/
        // масштабирование данных графиков, попадающих в отчёт в соответствии c имеющимися настройками
        gr_scaled_data_sigma1  .clear ();
        gr_scaled_data_deviator.clear ();
        for (int j=0; j<ProcessDataForObrazcy.at(i).Deviator             .count(); j++) gr_scaled_data_deviator.append (ProcessDataForObrazcy.at(i).Deviator             [j] * report_pressure_unit_coef);
        for (int j=0; j<ProcessDataForObrazcy.at(i).Sigma1               .count(); j++) gr_scaled_data_sigma1  .append (ProcessDataForObrazcy.at(i).Sigma1               [j] * report_pressure_unit_coef);

        // рассчитываем данные для диаграммы Напряжение/Деформация и модуля деформации
        if (used_flag_e)
        {
            do
            {

//          if (ProcessData.E50 <= 1.e-6) {/*used_flag_e = false;*/ break;} // если значение E недопустимо, то принимаем, что оно не было рассчитано
            if ((ProcessData.Get_Old_E_E50 () <= 1.e-6) && (ProcessData.Get_Old_E_E50 () >= -1.e-6)) {/*used_flag_e = false;*/ break;} // если значение E недопустимо, то принимаем, что оно не было рассчитано
            double k_e = ProcessData.Get_Old_E_E50 () * 1000.0; // коэфифциент E, пересчитанный из МПа в кПа

            // для отрицательных значений ProcessData.E50, то есть, когда используется Etangent вместо E50,
            // невозможно отобразить график касательной если неизвестен доп. параметр - смещение прямой
            if ((ProcessData.Get_Old_E_E50 () < 0.0) && (FlagCalcEtangentCoefB_IsUnknown)) break;
/*
            int n = sigma1.count (); if (epsylon1.count() < n) n = epsylon1.count ();
            if ((first_act_point <0) || (first_act_point >= n)) break; // {used_flag_e = false;  break;}

            for_gr_e_sigma1_min   = sigma1  .at (first_act_point);
            for_gr_e_epsylon1_min = epsylon1.at (first_act_point);

            for_gr_e_sigma1_max   = max_sigma1;
            for_gr_e_epsylon1_max = (for_gr_e_sigma1_max - for_gr_e_sigma1_min) / k_e + for_gr_e_epsylon1_min;

            for_gr_e_sigma1_50   = (for_gr_e_sigma1_max  + for_gr_e_sigma1_min) / 2.0;
            for_gr_e_epsylon1_50 = (for_gr_e_sigma1_50   - for_gr_e_sigma1_min) / k_e + for_gr_e_epsylon1_min;
*/
            for_gr_e_sigma1_min   = ProcessDataForObrazcy.at(i).Sigma1CTC  ;
            for_gr_e_epsylon1_min = ProcessDataForObrazcy.at(i).Epsylon1CTC;

            for_gr_e_sigma1_max   = ProcessDataForObrazcy.at(i).Sigma1Max  ;
            for_gr_e_epsylon1_max = (for_gr_e_sigma1_max - for_gr_e_sigma1_min) / k_e + for_gr_e_epsylon1_min;

            for_gr_e_sigma1_50   = (for_gr_e_sigma1_max  + for_gr_e_sigma1_min) / 2.0;
            for_gr_e_epsylon1_50 = (for_gr_e_sigma1_50   - for_gr_e_sigma1_min) / k_e + for_gr_e_epsylon1_min;


            count_e = 1;
            }
            while (false);
        }
/*
        // создание графиков диаграмм
        if (used_flag_e)
        {
            gr_epsylon1_sigma1 = ui->pltSigmaEpsylon_0->addGraph ();
//          gr_epsylon1_sigma1->setData (epsylon1, sigma1);
            gr_epsylon1_sigma1->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Sigma1);
        }
        if (true)
        {
            gr_rep_epsylon1_deviator = ui->pltReportDeviatorEpsylon->addGraph ();
//          gr_rep_epsylon1_deviator->setData (epsylon1, sigma1);
            gr_rep_epsylon1_deviator->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Deviator);
        }
*/
        // создание графиков диаграмм
        if (used_flag_e)
        {
//          gr_epsylon1_sigma1 = new QCPCurve (ui->pltSigmaEpsylon_0->xAxis, ui->pltSigmaEpsylon_0->yAxis);
//          ui->pltSigmaEpsylon_0->addPlottable (gr_epsylon1_sigma1);
//          gr_epsylon1_sigma1->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Sigma1);

            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                p_curve_epsylon1_sigma1 = new QCPCurve (ui->pltSigmaEpsylon_0->xAxis, ui->pltSigmaEpsylon_0->yAxis);
                ui->pltSigmaEpsylon_0->addPlottable (p_curve_epsylon1_sigma1);
                p_curve_epsylon1_sigma1->clearData ();
                p_curve_epsylon1_sigma1->setData (ProcessDataForObrazcy.at(i).Epsylon1, gr_scaled_data_sigma1);

                ui->pltSigmaEpsylon_0->yAxis ->setRangeReversed (false);
                ui->pltSigmaEpsylon_0->xAxis ->setVisible (true );
                ui->pltSigmaEpsylon_0->xAxis2->setVisible (false);
            }
            else
            {
                p_curve_epsylon1_sigma1 = new QCPCurve (ui->pltSigmaEpsylon_0->xAxis2, ui->pltSigmaEpsylon_0->yAxis);
                ui->pltSigmaEpsylon_0->addPlottable (p_curve_epsylon1_sigma1);
                p_curve_epsylon1_sigma1->clearData ();
                p_curve_epsylon1_sigma1->setData (gr_scaled_data_sigma1, ProcessDataForObrazcy.at(i).Epsylon1);

                ui->pltSigmaEpsylon_0->yAxis ->setRangeReversed (true);
                ui->pltSigmaEpsylon_0->xAxis ->setVisible (false);
                ui->pltSigmaEpsylon_0->xAxis2->setVisible (true );
            }
        }
//      if (true)
        if (used_flag_e)
        {
//          gr_rep_epsylon1_deviator = new QCPCurve (ui->pltReportDeviatorEpsylon->xAxis, ui->pltReportDeviatorEpsylon->yAxis);
//          ui->pltReportDeviatorEpsylon->addPlottable (gr_rep_epsylon1_deviator);
//          gr_rep_epsylon1_deviator->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Deviator);

            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                p_curve_rep_epsylon1_deviator = new QCPCurve (ui->pltReportDeviatorEpsylon->xAxis, ui->pltReportDeviatorEpsylon->yAxis);
                ui->pltReportDeviatorEpsylon->addPlottable (p_curve_rep_epsylon1_deviator);
                p_curve_rep_epsylon1_deviator->clearData ();
                p_curve_rep_epsylon1_deviator->setData (ProcessDataForObrazcy.at(i).Epsylon1, gr_scaled_data_deviator);

                ui->pltReportDeviatorEpsylon->yAxis ->setRangeReversed (false);
                ui->pltReportDeviatorEpsylon->xAxis ->setVisible (true );
                ui->pltReportDeviatorEpsylon->xAxis2->setVisible (false);
            }
            else
            {
                p_curve_rep_epsylon1_deviator = new QCPCurve (ui->pltReportDeviatorEpsylon->xAxis2, ui->pltReportDeviatorEpsylon->yAxis);
                ui->pltReportDeviatorEpsylon->addPlottable (p_curve_rep_epsylon1_deviator);
                p_curve_rep_epsylon1_deviator->clearData ();
                p_curve_rep_epsylon1_deviator->setData (gr_scaled_data_deviator, ProcessDataForObrazcy.at(i).Epsylon1);

                ui->pltReportDeviatorEpsylon->yAxis ->setRangeReversed (true);
                ui->pltReportDeviatorEpsylon->xAxis ->setVisible (false);
                ui->pltReportDeviatorEpsylon->xAxis2->setVisible (true );
            }
        }

        // уточнение границ графика диаграммы Напряжение-Деформация
        if (used_flag_e)
        {
            if (ProcessDataForObrazcy.at(i).Epsylon1Max > epsylon1_k) epsylon1_k = ProcessDataForObrazcy.at(i).Epsylon1Max;
            if (ProcessDataForObrazcy.at(i).DeviatorMax > deviator_k) deviator_k = ProcessDataForObrazcy.at(i).DeviatorMax;
            if (ProcessDataForObrazcy.at(i).Sigma1Max   > sigma1_k  ) sigma1_k   = ProcessDataForObrazcy.at(i).Sigma1Max  ;
        }
        // уточнение границ графика диаграммы Девиатор-Деформация
        if (true)
        {
            if (ProcessDataForObrazcy.at(i).Epsylon1Max > for_gr_rep_deveps_epsylon1_max) for_gr_rep_deveps_epsylon1_max = ProcessDataForObrazcy.at(i).Epsylon1Max;
            if (ProcessDataForObrazcy.at(i).DeviatorMax > for_gr_rep_deveps_deviator_max) for_gr_rep_deveps_deviator_max = ProcessDataForObrazcy.at(i).DeviatorMax;
        }

        // установка цвета графикам текущего эксперимента на диаграммах Кулона-Мора и Напряжение-Деформация
        QPen   pen (QBrush(), 2);
        QColor color = ui->tableWidget->item (i, 0)->backgroundColor ();
        pen.setColor (color);
        if (used_flag_e   && (p_curve_epsylon1_sigma1       != 0)) p_curve_epsylon1_sigma1      ->setPen (pen);
        if (true          && (p_curve_rep_epsylon1_deviator != 0)) p_curve_rep_epsylon1_deviator->setPen (pen);

        if (UsingForFiC.count() < (i-1)) UsingForFiC.append (used_flag_fic);
        else                             UsingForFiC[i] = used_flag_fic;
        if (UsingForE  .count() < (i-1)) UsingForE  .append (used_flag_e  );
        else                             UsingForE  [i] = used_flag_e  ;

    } // конец цикла по всем выбранным экспериментам

//  ui->pltSigmaEpsylon_0->xAxis->setRange (epsylon1_0, (epsylon1_k*1.5));
//  ui->pltSigmaEpsylon_0->yAxis->setRange (sigma1_0  , (sigma1_k  *1.5));
    if (!Report_Plot_Format.EpsylonDirection_Down)
    {
        ui->pltSigmaEpsylon_0->xAxis ->setRange (epsylon1_0, (epsylon1_k*1.5));
        ui->pltSigmaEpsylon_0->yAxis ->setRange ((sigma1_0 * report_pressure_unit_coef     ),
                                                 (sigma1_k * report_pressure_unit_coef*1.05));
        ui->pltSigmaEpsylon_0->xAxis ->setLabel (".    Отн. вертикальная деформация ε1    .");
        ui->pltSigmaEpsylon_0->yAxis ->setLabel (QString(". Главное напряжение Ϭ1, ") + report_pressure_unit_str + QString(" ."));
    }
    else
    {
        ui->pltSigmaEpsylon_0->yAxis ->setRange (epsylon1_0, (epsylon1_k*1.5));
        ui->pltSigmaEpsylon_0->xAxis2->setRange ((sigma1_0 * report_pressure_unit_coef     ),
                                                 (sigma1_k * report_pressure_unit_coef*1.05));
        ui->pltSigmaEpsylon_0->yAxis ->setLabel (".    Отн. верт. деформация ε1    .");
        ui->pltSigmaEpsylon_0->xAxis2->setLabel (QString(".    Главное напряжение Ϭ1, ") + report_pressure_unit_str + QString("    ."));
    }
    ui->pltSigmaEpsylon_0->replot ();

//  ui->pltReportDeviatorEpsylon->xAxis->setRange (for_gr_rep_deveps_epsylon1_min, (for_gr_rep_deveps_epsylon1_max*1.05));
//  ui->pltReportDeviatorEpsylon->yAxis->setRange (for_gr_rep_deveps_deviator_min, (for_gr_rep_deveps_deviator_max*1.05));
    if (!Report_Plot_Format.EpsylonDirection_Down)
    {
        ui->pltReportDeviatorEpsylon->xAxis ->setRange (for_gr_rep_deveps_epsylon1_min, (for_gr_rep_deveps_epsylon1_max*1.05));
        ui->pltReportDeviatorEpsylon->yAxis ->setRange ((for_gr_rep_deveps_deviator_min * report_pressure_unit_coef     ),
                                                        (for_gr_rep_deveps_deviator_max * report_pressure_unit_coef*1.05));
        ui->pltReportDeviatorEpsylon->xAxis ->setLabel (".    Отн. вертикальная деформация ε1    .");
        ui->pltReportDeviatorEpsylon->yAxis ->setLabel (QString(". Девиатор напряж. Ϭ1-Ϭ3, ") + report_pressure_unit_str + QString(" ."));
    }
    else
    {
        ui->pltReportDeviatorEpsylon->yAxis ->setRange (for_gr_rep_deveps_epsylon1_min, (for_gr_rep_deveps_epsylon1_max*1.05));
        ui->pltReportDeviatorEpsylon->xAxis2->setRange ((for_gr_rep_deveps_deviator_min * report_pressure_unit_coef     ),
                                                        (for_gr_rep_deveps_deviator_max * report_pressure_unit_coef*1.05));
        ui->pltReportDeviatorEpsylon->yAxis ->setLabel (".    Отн. верт. деформация ε1    .");
        ui->pltReportDeviatorEpsylon->xAxis2->setLabel (QString(".    Девиатор напряжений Ϭ1-Ϭ3, ") + report_pressure_unit_str + QString("    ."));
/*
        // неполучившаяся попытка автоматически уменьшить до нужного размера высоту подписи к вертикальной оси графика
        QFont   f = ui->pltReportDeviatorEpsylon->yAxis->labelFont ();
        QString t = ui->pltReportDeviatorEpsylon->yAxis->label ();
        int     h = ui->pltReportDeviatorEpsylon->height () / 1.5;
        while (true)
        {
            int f_size = f.pixelSize ();
            f.setPixelSize(f_size-1);
            QFontMetrics fm(f);
            if (fm.width(t) < h || f.pixelSize() <= 1) break;
        }
        ui->pltReportDeviatorEpsylon->yAxis->setLabelFont (f);
*/
    }
    ui->pltReportDeviatorEpsylon->replot ();

    /* отрисовка E и соответствующих построений на диаграмме */
    /* Напряжение - Деформация                               */
    if (count_e >= 1)
    {
        // если при нахождении модуля упругости рассчитывалась величина E50
        if (ProcessData.Get_Old_E_E50 () >= 0.0)
        {
            // нахождение координат для отрисовки секущей и вспомогательных линий на графике

            // горизонтальная линия, показывающая максимальное значение sigma1
            QVector <double> max_sigma1_x(2), max_sigma1_y(2);
            max_sigma1_x[0] = ui->pltSigmaEpsylon_0->xAxis->range ().lower;
            max_sigma1_x[1] = ui->pltSigmaEpsylon_0->xAxis->range ().upper / 1.5;
            if (Report_Plot_Format.EpsylonDirection_Down)
            {
                max_sigma1_x[0] = ui->pltSigmaEpsylon_0->yAxis->range ().lower;
                max_sigma1_x[1] = ui->pltSigmaEpsylon_0->yAxis->range ().upper / 1.5;
            }
            max_sigma1_y[0] = for_gr_e_sigma1_max * report_pressure_unit_coef;
            max_sigma1_y[1] = max_sigma1_y[0];
            if (GraphEMaxSigma1) ui->pltSigmaEpsylon_0->removeGraph (GraphEMaxSigma1);
//          GraphEMaxSigma1 = ui->pltSigmaEpsylon_0->addGraph ();
//          GraphEMaxSigma1->setData (max_sigma1_x, max_sigma1_y);
            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                GraphEMaxSigma1   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis, ui->pltSigmaEpsylon_0->yAxis);
                GraphEMaxSigma1  ->setData (max_sigma1_x, max_sigma1_y);
            }
            else
            {
                GraphEMaxSigma1   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis2, ui->pltSigmaEpsylon_0->yAxis);
                GraphEMaxSigma1  ->setData (max_sigma1_y, max_sigma1_x);
            }
            GraphEMaxSigma1->setPen (QColor(Qt::darkGray));

            // горизонтальная линия, показывающая значение sigma1_50 (половину максимального)
            QVector <double> sigma1_50_x(2), sigma1_50_y(2);
            sigma1_50_x[0] = ui->pltSigmaEpsylon_0->xAxis->range ().lower;
            if (Report_Plot_Format.EpsylonDirection_Down)
            {
                sigma1_50_x[0] = ui->pltSigmaEpsylon_0->yAxis->range ().lower;
            }
            sigma1_50_x[1] = for_gr_e_epsylon1_50;
            sigma1_50_y[0] = for_gr_e_sigma1_50   * report_pressure_unit_coef;
            sigma1_50_y[1] = sigma1_50_y[0];
            if (GraphESigma1_50) ui->pltSigmaEpsylon_0->removeGraph (GraphESigma1_50);
//          GraphESigma1_50 = ui->pltSigmaEpsylon_0->addGraph ();
//          GraphESigma1_50->setData (sigma1_50_x, sigma1_50_y);
            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                GraphESigma1_50   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis, ui->pltSigmaEpsylon_0->yAxis);
                GraphESigma1_50  ->setData (sigma1_50_x, sigma1_50_y);
            }
            else
            {
                GraphESigma1_50   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis2, ui->pltSigmaEpsylon_0->yAxis);
                GraphESigma1_50  ->setData (sigma1_50_y, sigma1_50_x);
            }
            GraphESigma1_50->setPen (QColor(Qt::darkGray));

            // горизонтальная линия, показывающая минимальное значение sigma1
            QVector <double> min_sigma1_x(2), min_sigma1_y(2);
            min_sigma1_x[0] = ui->pltSigmaEpsylon_0->xAxis->range ().lower;
            min_sigma1_x[1] = ui->pltSigmaEpsylon_0->xAxis->range ().upper / 1.5;
            if (Report_Plot_Format.EpsylonDirection_Down)
            {
                min_sigma1_x[0] = ui->pltSigmaEpsylon_0->yAxis->range ().lower;
                min_sigma1_x[1] = ui->pltSigmaEpsylon_0->yAxis->range ().upper / 1.5;
            }
            min_sigma1_y[0] = for_gr_e_sigma1_min * report_pressure_unit_coef;
            min_sigma1_y[1] = min_sigma1_y[0];
            if (GraphEMinSigma1) ui->pltSigmaEpsylon_0->removeGraph (GraphEMinSigma1);
//          GraphEMinSigma1 = ui->pltSigmaEpsylon_0->addGraph ();
//          GraphEMinSigma1->setData (min_sigma1_x, min_sigma1_y);
            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                GraphEMinSigma1   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis, ui->pltSigmaEpsylon_0->yAxis);
                GraphEMinSigma1  ->setData (min_sigma1_x, min_sigma1_y);
            }
            else
            {
                GraphEMinSigma1   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis2, ui->pltSigmaEpsylon_0->yAxis);
                GraphEMinSigma1  ->setData (min_sigma1_y, min_sigma1_x);
            }
            GraphEMinSigma1->setPen (QColor(Qt::darkGray));

            // вертикальная линия от горизонтальной оси к точке sigma1_50
            QVector <double> epsylon1_50_x(2), epsylon1_50_y(2);
            epsylon1_50_x[0] = for_gr_e_epsylon1_50;
            epsylon1_50_x[1] = epsylon1_50_x[0];
            epsylon1_50_y[0] = for_gr_e_sigma1_50 * report_pressure_unit_coef;
            epsylon1_50_y[1] = ui->pltSigmaEpsylon_0->yAxis->range ().lower;
            if (Report_Plot_Format.EpsylonDirection_Down)
            {
                epsylon1_50_y[1] = ui->pltSigmaEpsylon_0->xAxis2->range ().lower;
            }
            if (GraphEEpsylon1_50) ui->pltSigmaEpsylon_0->removeGraph (GraphEEpsylon1_50);
//          GraphEEpsylon1_50 = ui->pltSigmaEpsylon_0->addGraph ();
//          GraphEEpsylon1_50->setData (epsylon1_50_x, epsylon1_50_y);
            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                GraphEEpsylon1_50   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis, ui->pltSigmaEpsylon_0->yAxis);
                GraphEEpsylon1_50  ->setData (epsylon1_50_x, epsylon1_50_y);
            }
            else
            {
                GraphEEpsylon1_50   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis2, ui->pltSigmaEpsylon_0->yAxis);
                GraphEEpsylon1_50  ->setData (epsylon1_50_y, epsylon1_50_x);
            }
            GraphEEpsylon1_50->setPen (QColor(Qt::darkGray));

            // секущая линия
            QVector <double> secant_x(3), secant_y(3);
            secant_x[0] = for_gr_e_epsylon1_min;
            secant_x[1] = for_gr_e_epsylon1_50 ;
            secant_x[2] = for_gr_e_epsylon1_max;
            secant_y[0] = for_gr_e_sigma1_min * report_pressure_unit_coef;
            secant_y[1] = for_gr_e_sigma1_50  * report_pressure_unit_coef;
            secant_y[2] = for_gr_e_sigma1_max * report_pressure_unit_coef;
            if (GraphESecant   ) ui->pltSigmaEpsylon_0->removeGraph (GraphESecant   );
//          GraphESecant    = ui->pltSigmaEpsylon_0->addGraph ();
//          GraphESecant   ->setData (secant_x, secant_y);
            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                GraphESecant   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis, ui->pltSigmaEpsylon_0->yAxis);
                GraphESecant  ->setData (secant_x, secant_y);
            }
            else
            {
                GraphESecant   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis2, ui->pltSigmaEpsylon_0->yAxis);
                GraphESecant  ->setData (secant_y, secant_x);
            }
            GraphESecant   ->setPen (QColor(Qt::darkBlue));

            ui->pltSigmaEpsylon_0->replot ();
        }
#ifdef __DELETED_FRAGMENT__
        // если при нахождении модуля упругости рассчитывалась величина Etangent
        else
        {
//          double k_a = -ProcessData.Get_Old_E_E50 () * 1000.0;
            double k_a = ProcessData.Get_Etangent () * 1000.0;
            double k_b = 0.0;
            if (!FlagCalcEtangentCoefB_IsUnknown) k_b = CalcEtangentCoefB;
            double epsylon_min = ui->pltSigmaEpsylon_0->xAxis->range ().lower;
            double epsylon_max = ui->pltSigmaEpsylon_0->xAxis->range ().upper / 1.5;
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
            GraphETangent   = ui->pltSigmaEpsylon_0->addGraph ();
            GraphETangent  ->setData (e_tangent_x, e_tangent_y);
            GraphETangent  ->setPen (QColor(Qt::darkRed));

            ui->pltSigmaEpsylon_0->replot ();
        }
#endif /*__DELETED_FRAGMENT__*/

    }

    ui->pltSigmaEpsylon_2->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
//  ui->pltCoulombMohr  ->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom);
    ui->pltCoulombMohr_2->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom);
/*
    ui->tableWidget->setColumnHidden (1, (FCE_FC_E_Mode == fce_fc_eMODE_E ));
    ui->tableWidget->setColumnHidden (2, (FCE_FC_E_Mode == fce_fc_eMODE_FC));
*/
}
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/*    реакция на выбор пользователем экспериментов для отрисовки    */
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SlotSelectionChanged ()
{
    SlotRepaintAndRecalc ();
}
/*------------------------------------------------------------------*/
/*    метод для перерасчёта значений и отображения построений на    */
/*    графиках расчётов                                             */
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SlotRepaintAndRecalc ()
{   /*
VAR: */
    // данные для заполнения графиков диаграмм Кулона-Мора
    QVector <double> sigma;
    QVector <double> tau  ;
    double sigma3;
    double max_sigma1;
    int r_intervals = 100; // число отрезков, из которых строится круг на графике

    // данные для заполнения графиков диаграмм Напряжение-Деформация
    QVector <double> epsylon1;
    QVector <double> deviator;
    double           max_epsylon1;
    double           max_deviator;
    QVector <double> sigma1;

    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;

    double sigma_0    = 0.0, sigma_k    = 0.0, tau_0      = 0.0, tau_k      = 0.0; // границы графика диаграммы Кулона
    double epsylon1_0 = 0.0, epsylon1_k = 0.0, deviator_0 = 0.0, deviator_k = 0.0; // границы графика диаграммы Напряжение-Деформация
    double sigma1_0   = 0.0, sigma1_k   = 0.0; // границы графика диаграммы Напряжение-Деформация для расчёта E

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

BEGIN:

    Q_UNUSED (sigma)
    Q_UNUSED (tau  )
    Q_UNUSED (sigma3)
    Q_UNUSED (max_sigma1)
    Q_UNUSED (r_intervals)
    Q_UNUSED (epsylon1)
    Q_UNUSED (deviator)
    Q_UNUSED (max_epsylon1)
    Q_UNUSED (max_deviator)
    Q_UNUSED (sigma1)

    // первоначально очищаем графики
    ui->pltSigmaEpsylon  ->clearGraphs ();
    ui->pltCoulombMohr   ->clearGraphs ();
    ui->pltSigmaEpsylon_2->clearGraphs ();
    ui->pltCoulombMohr_2 ->clearGraphs ();

    ui->pltSigmaEpsylon  ->clearPlottables ();
    ui->pltCoulombMohr   ->clearPlottables ();
    ui->pltSigmaEpsylon_2->clearPlottables ();
    ui->pltCoulombMohr_2 ->clearPlottables ();

    GparhsForCalcE.clear   ();
    GparhsForCalcE.squeeze ();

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

        // находим данные эксперимента для этого образца:
        // сначала считываем значения девиатора и деформации (для диаграмм Напряжение-Деформация)

        double x_begin  = ProcessDataForObrazcy.at(i).Sigma3;
//      double diameter = (ProcessDataForObrazcy.at(i).Sigma1Max - x_begin);
        double sigma1ef = ProcessDataForObrazcy.at(i).Sigma1Max;
        double sigma3ef = ProcessDataForObrazcy.at(i).Sigma3;

        /* !!!ATT!!! для экспериментов типа КН обработка выполняется в несколько измененном виде:
         *           круг Кулона/Мора смещается по оси X на величину dPpor, которая равна разнице
         *           максимального и минимального порового давления во время эксперимента (на этапе
         *           нагружения)
         */
        // int NN_KN_KD; ///< код схемы проведения эксперимента (1 - НН (неконсолидированный, недренированный),
        //                                                       2 - КН (  консолидированный, недренированный),
        //                                                       3 - КД (  консолидированный,   дренированный))
        /// @todo !!!ATT!!! перевести признак НН / КН / КД на enum
//      if (ProcessDataForObrazcy.at(i).ExperimentSchema == 2) // 2 - КН
        if (ProcessDataForObrazcy[i].ExperimentSchema.GetValue() == TNN_KN_KD::KN)
        {
//          x_begin = x_begin * 0.5;
//          qDebug () << "PorePress POINT-1: PorePressMax = " << ProcessDataForObrazcy.at(i).PorePressMax << ", PorePressMin = " << ProcessDataForObrazcy.at(i).PorePressMin << ", i=" << i;
            if ((ProcessDataForObrazcy.at(i).PorePressMax > 0.0) && (ProcessDataForObrazcy.at(i).PorePressMin > 0.0))
            {
//              double delta_pore_press = ProcessDataForObrazcy.at(i).PorePressMax - ProcessDataForObrazcy.at(i).PorePressMin;
                double delta_pore_press = ProcessDataForObrazcy.at(i).PorePressMax; // ещё один вариант - учёт абсолютного значения порового давления
                x_begin = x_begin - delta_pore_press;

                sigma1ef = sigma1ef - delta_pore_press;
                sigma3ef = sigma3ef - delta_pore_press;
            }
        }

        // создание графиков диаграмм
        QCPGraph *gr_epsylon1_deviator = ui->pltSigmaEpsylon->addGraph ();
        gr_epsylon1_deviator->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Deviator);
//      QCPGraph *gr_epsylon1_deviator_2 = ui->pltSigmaEpsylon_2->addGraph ();
//      gr_epsylon1_deviator_2->setData (epsylon1, deviator);
        QCPGraph *gr_epsylon1_sigma1 = ui->pltSigmaEpsylon_2->addGraph ();
        gr_epsylon1_sigma1->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Sigma1);

        QCPCurve *curve_gr_epsylon1_deviator = new QCPCurve (ui->pltSigmaEpsylon->xAxis, ui->pltSigmaEpsylon->yAxis);
        ui->pltSigmaEpsylon->addPlottable (curve_gr_epsylon1_deviator);
        curve_gr_epsylon1_deviator->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Deviator);
        QCPCurve *curve_gr_epsylon1_sigma1 = new QCPCurve (ui->pltSigmaEpsylon_2->xAxis, ui->pltSigmaEpsylon_2->yAxis);
        ui->pltSigmaEpsylon_2->addPlottable (curve_gr_epsylon1_sigma1);
        curve_gr_epsylon1_sigma1->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Sigma1);

        // уточнение границ графика диаграммы Напряжение-Деформация
        if (ProcessDataForObrazcy.at(i).Epsylon1Max > epsylon1_k) epsylon1_k = ProcessDataForObrazcy.at(i).Epsylon1Max;
        if (ProcessDataForObrazcy.at(i).DeviatorMax > deviator_k) deviator_k = ProcessDataForObrazcy.at(i).DeviatorMax;
        if (ProcessDataForObrazcy.at(i).Sigma1Max   > sigma1_k  ) sigma1_k   = ProcessDataForObrazcy.at(i).Sigma1Max  ;

        // установка цвета графикам текущего эксперимента на диаграммах Кулона-Мора и Напряжение-Деформация
        QPen   pen (QBrush(), 1);
        QColor color = ui->tableWidget->item (i, 0)->backgroundColor ();
        pen.setColor (color);
        curve_gr_epsylon1_deviator  ->setPen (pen);
        curve_gr_epsylon1_sigma1    ->setPen (pen);
        curve_gr_epsylon1_deviator->setSelectable (false);
        curve_gr_epsylon1_sigma1  ->setSelectable (false);

        gr_epsylon1_deviator->setPen (QPen(Qt::lightGray));
        gr_epsylon1_deviator->setLineStyle (QCPGraph::lsNone);
        gr_epsylon1_deviator->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));
        gr_epsylon1_deviator->setSelectable (true );
        gr_epsylon1_sigma1  ->setPen (QPen(Qt::lightGray));
        gr_epsylon1_sigma1  ->setLineStyle (QCPGraph::lsNone);
//      gr_epsylon1_sigma1  ->setLineStyle (QCPGraph::lsLine);
        gr_epsylon1_sigma1  ->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));
        gr_epsylon1_sigma1  ->setSelectable (true );

        // сохранение ссылок на графики напряжение-деформация, по которым будет считаться E
        // здесь же происходит сохранение самих данных эксперимента для участия в расчёте E.
        // !!!ATT!!!
        // этот путь довольно ресурсоёмкий и можно было бы вполне обойтись расчётом E прямо
        // здесь, что не потребовало бы таких затрат памяти и времени. Но пока расчёт все же
        // вынесен в отдельный метод. Представляется, что при этом структура программы будет
        // более понятной.
        TGraphForCalcE gr_for_calc_e;
        gr_for_calc_e.ObrazecIdxInList = i;
//      gr_for_calc_e.pGraph = gr_epsylon1_deviator_2;
        gr_for_calc_e.pGraph = gr_epsylon1_sigma1;
        gr_for_calc_e.pGraphCurve = curve_gr_epsylon1_sigma1;
//      gr_for_calc_e.Sigma1Max = max_sigma1;
//      SaveGraphForCalcE (gr_for_calc_e, epsylon1, deviator, sigma1); // вот собственно сохранение точек эксперимента
//      gr_for_calc_e.FirstActPoint = first_act_point;
        GparhsForCalcE.append (gr_for_calc_e);

    } // конец цикла по всем экспериментам

    ui->pltSigmaEpsylon->xAxis->setRange (epsylon1_0, (epsylon1_k*1.5));
    ui->pltSigmaEpsylon->yAxis->setRange (deviator_0, (deviator_k*1.5));
    ui->pltSigmaEpsylon->replot ();

    ui->pltCoulombMohr->xAxis->setRange (sigma_0, (sigma_k*1.5));
    ui->pltCoulombMohr->yAxis->setRange (tau_0  , (tau_k  *1.5));
    ui->pltCoulombMohr->replot ();

    ui->pltSigmaEpsylon_2->xAxis->setRange (epsylon1_0, (epsylon1_k*1.5));
//  ui->pltSigmaEpsylon_2->yAxis->setRange (deviator_0, (deviator_k*1.5));
    ui->pltSigmaEpsylon_2->yAxis->setRange (sigma1_0  , (sigma1_k  *1.5));
    ui->pltSigmaEpsylon_2->replot ();

    QCPItemTracer *tr_epsylon1_deviator_2;
    Q_UNUSED (tr_epsylon1_deviator_2)
//  tr_epsylon1_deviator_2 = new QCPItemTracer (ui->pltSigmaEpsylon_2);
//  ui->pltSigmaEpsylon_2->setInteraction (QCP::iSelectPlottables, true);
    ui->pltSigmaEpsylon_2->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

}


/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SetModeNew ()
{
    MainMode = mainmodeNew ;
    ui->lblMainTitle->setText ("Обработка данных экспериментов трёхосного сжатия: E50");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SetModeEdit ()
{
    MainMode = mainmodeEdit;
    ui->lblMainTitle->setText ("Обработка данных экспериментов трёхосного сжатия: E50");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SetModeView ()
{
    MainMode = mainmodeView;
    ui->lblMainTitle->setText ("Просмотр результатов обработки данных экспериментов трёхосного сжатия: E50");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: MainButtonsShow ()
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
void DialogProcessPrs3E50 :: MainButtonsHide ()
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
void DialogProcessPrs3E50 :: SlotApply ()
{
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SetCalcModeNone ()
{
    // выход из режима расчёта

    CalcMode = calcmodeNone;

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
void DialogProcessPrs3E50 :: SetCalcModeE ()
{
    // вход в режим расчёта E

    CalcMode = calcmodeE;

    // скрываем столбцы с галочками
    ui->tableWidget->setColumnHidden (1, true );
    ui->tableWidget->setColumnHidden (2, true );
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
        if (i < UsingForE.count()) use_flag = UsingForE[i];
        QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
        ui->tableWidget->setItemSelected (p_item, use_flag);
    }
    ui->tableWidget->setFocus ();
}
void DialogProcessPrs3E50 :: SetCalcModeFIC ()
{
    // вход в режим расчёта Fi, C

    CalcMode = calcmodeFIC;

    // скрываем столбцы с галочками
    ui->tableWidget->setColumnHidden (1, true );
    ui->tableWidget->setColumnHidden (2, true );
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
}

void DialogProcessPrs3E50 :: CalcButtonsSetVisible ()
{
    bool main_editable = ((MainMode == mainmodeNew) || (MainMode == mainmodeEdit));

    // скрываем неиспользуемые кнопки
    ui->btnDiagramm0 ->setVisible (false);
    ui->btnDiagramm1 ->setVisible (false);
//  ui->btnDiagramm2 ->setVisible (false);
//  ui->label_9      ->setVisible (false);
    ui->label_10     ->setVisible (false);

    if (false);

    else if (CalcMode == calcmodeNone)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcFicOk     ->setVisible (false);
        ui->btnCalcFicCancel ->setVisible (false);
        ui->btnCalcFicClose  ->setVisible (false);
        ui->btnCalcEOk       ->setVisible (false);
        ui->btnCalcECancel   ->setVisible (false);
        ui->btnCalcEClose    ->setVisible (false);
        // показываем кнопки перехода к расчётам Fi, C и E
//      ui->btnDiagramm3 ->setVisible (main_editable);
//      ui->btnDiagramm4 ->setVisible (main_editable);
        ui->btnDiagramm3 ->setVisible (true );
//      ui->btnDiagramm4 ->setVisible (true );
    }
    else if (CalcMode == calcmodeE)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcFicOk     ->setVisible (false);
        ui->btnCalcFicCancel ->setVisible (false);
        ui->btnCalcFicClose  ->setVisible (false);
        ui->btnCalcEOk       ->setVisible ( main_editable);
        ui->btnCalcECancel   ->setVisible ( main_editable);
        ui->btnCalcEClose    ->setVisible (!main_editable);
        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
//      ui->btnDiagramm4 ->setVisible (false);
    }
    else if (CalcMode == calcmodeFIC)
    {
        // скрываем кнопки применения и отмены результатов расчётов
        ui->btnCalcFicOk     ->setVisible ( main_editable);
        ui->btnCalcFicCancel ->setVisible ( main_editable);
        ui->btnCalcFicClose  ->setVisible (!main_editable);
        ui->btnCalcEOk       ->setVisible (false);
        ui->btnCalcECancel   ->setVisible (false);
        ui->btnCalcEClose    ->setVisible (false);
        // показываем кнопки перехода к расчётам Fi, C и E
        ui->btnDiagramm3 ->setVisible (false);
//      ui->btnDiagramm4 ->setVisible (false);
    }
}
/*------------------------------------------------------------------*/

void DialogProcessPrs3E50 :: on_btnDiagramm1_clicked ()
{
    CalcMode = calcmodeNone;
    ui->stkDiagramms->setCurrentIndex (0);
}

void DialogProcessPrs3E50 :: on_btnDiagramm2_clicked ()
{
    CalcMode = calcmodeNone;
    ui->stkDiagramms->setCurrentIndex (1);
}

void DialogProcessPrs3E50 :: on_btnDiagramm3_clicked ()
{
    SetCalcModeE ();
}

void DialogProcessPrs3E50 :: on_btnDiagramm4_clicked ()
{
    SetCalcModeFIC ();
}

void DialogProcessPrs3E50 :: on_btnDiagramm0_clicked()
{
    SetCalcModeNone ();
}

/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
void DialogProcessPrs3E50 :: on_btnCalcFicOk_clicked ()
{
    // первоначальный сброс в структуре расчёта всех данных,
    // касающихся Fi, C
/*
    ProcessData.Fi = 0.0;
    ProcessData.C  = 0.0;
    ProcessData.Calculated_Fi = false;
    ProcessData.Calculated_C  = false;
*/
    TVoidValueWork :: SetNoValue (ProcessData.Fi );
    TVoidValueWork :: SetNoValue (ProcessData.C  );
//  TVoidValueWork :: SetNoValue (ProcessData.E50);
    ProcessData.USED_EXP_ID_FC01 = -1;
    ProcessData.USED_EXP_ID_FC02 = -1;
    ProcessData.USED_EXP_ID_FC03 = -1;
    ProcessData.USED_EXP_ID_FC04 = -1;
    ProcessData.USED_EXP_ID_FC05 = -1;
    ProcessData.USED_EXP_ID_FC06 = -1;
    ProcessData.USED_EXP_ID_FC07 = -1;
    ProcessData.USED_EXP_ID_FC08 = -1;
    ProcessData.USED_EXP_ID_FC09 = -1;
    ProcessData.USED_EXP_ID_FC10 = -1;

    // внесение значений Fi, C в структуру расчёта
    ProcessData.Fi = NewCalcVal_Fi;
    ProcessData.C  = NewCalcVal_C ;
/*
    ProcessData.Calculated_Fi = true ;
    ProcessData.Calculated_C  = true ;
*/
    // проход по всем образцам и по тем из них, которые
    // выделены, внесение данных в структуру расчёта
    int j = 0;
    for (int i=0; i<Obrazcy.count(); i++)
    {
        QTableWidgetItem *p_item = ui->tableWidget->item (i, 3);
        if (!ui->tableWidget->isItemSelected (p_item)) continue;

        j ++ ;
        int obr_idx = Obrazcy[i].ID;
        switch (j)
        {
            case  1: ProcessData.USED_EXP_ID_FC01 = obr_idx; break;
            case  2: ProcessData.USED_EXP_ID_FC02 = obr_idx; break;
            case  3: ProcessData.USED_EXP_ID_FC03 = obr_idx; break;
            case  4: ProcessData.USED_EXP_ID_FC04 = obr_idx; break;
            case  5: ProcessData.USED_EXP_ID_FC05 = obr_idx; break;
            case  6: ProcessData.USED_EXP_ID_FC06 = obr_idx; break;
            case  7: ProcessData.USED_EXP_ID_FC07 = obr_idx; break;
            case  8: ProcessData.USED_EXP_ID_FC08 = obr_idx; break;
            case  9: ProcessData.USED_EXP_ID_FC09 = obr_idx; break;
            case 10: ProcessData.USED_EXP_ID_FC10 = obr_idx; break;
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
    SetCalcModeNone ();
    SlotShowProcessedData ();
}
#endif /*__DELETED_FRAGMENT__*/

void DialogProcessPrs3E50 :: on_btnCalcEOk_clicked ()
{
    // первоначальный сброс в структуре расчёта всех данных,
    // касающихся E
    double nothing;
    TVoidValueWork :: SetNoValue (nothing);
    double old_e_e50 = nothing;

    // выбор сохраняемого значения E/E50
//  if (ui->rbtCalcE50->isChecked()) old_e_e50 = (NewCalcVal_E50      );
//  else                             old_e_e50 = (-NewCalcVal_Etangent);
    old_e_e50 = (NewCalcVal_E50);
/*
    ProcessData.Calculated_E50 = true ;
*/
    // проход по всем образцам и по тому из них, который
    // выделен и выбран на графике, внесение данных в структуру расчёта
    if ((SelectedGraphForCalcE >= 0) && (SelectedGraphForCalcE < GparhsForCalcE.count()))
    {
        int i = GparhsForCalcE[SelectedGraphForCalcE].ObrazecIdxInList;
        if ((i >= 0) && (i < Obrazcy.count()))
        {
            int obr_idx = Obrazcy[i].ID;
//          ProcessData.Set_USED_EXP_ID_OLD_E_E50 (obr_idx);
// !!!ATT!!! опробовать вариант прямой установки значения в E50, если всё будет работать правильно, то старый вариант убрать
//          ProcessData.Set_Old_E_E50 (old_e_e50, obr_idx, ui->tableWidget->item(i, 0)->backgroundColor());
            ProcessData.Set_E50 (NewCalcVal_E50);
            ProcessData.USED_EXP_E50.ExpID = obr_idx;
            ProcessData.USED_EXP_E50.TrendColor = ui->tableWidget->item(i, 0)->backgroundColor();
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
    SetCalcModeNone ();
    SlotShowProcessedData ();
}

void DialogProcessPrs3E50 :: on_btnCalcFicCancel_clicked ()
{
    SetCalcModeNone ();
}

void DialogProcessPrs3E50 :: on_btnCalcECancel_clicked ()
{
    SetCalcModeNone ();
}
void DialogProcessPrs3E50 :: on_btnCalcFicClose_clicked ()
{
    SetCalcModeNone ();
}
void DialogProcessPrs3E50 :: on_btnCalcEClose_clicked ()
{
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/* http://www.cyberforum.ru/cpp-builder/thread1379987.html          */
/*------------------------------------------------------------------*/
QColor DialogProcessPrs3E50 :: ContrastTextColor (const QColor &BackgroundColor)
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
QColor DialogProcessPrs3E50 :: AutoColorForTrend ()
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
bool DialogProcessPrs3E50 :: GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec)
{
    pObrazec->Epsylon1.clear ();
    pObrazec->Deviator.clear ();
    pObrazec->Sigma1  .clear ();
    pObrazec->Epsylon1Max = 0.0;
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
    pExperimentData->SetSampleDiameter_mm (pObrazec->ObrazecDiameter * 1000.0);
    pExperimentData->SetSampleHeight_mm   (pObrazec->ObrazecHeight   * 1000.0);
    pExperimentData->ReadFromArchiveFile (filename_in_db);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }
    QVector <DataPoint_TriaxialCompression> *p_data = pExperimentData->GetData ();

    pObrazec->FirstCTCPoint = -1;
    double max_epsilon1 = 0.0;
    double max_deviator = 0.0;
    double max_sigma1   = 0.0;
    double max_pore_press = -1.0;
    double min_pore_press = -1.0;

    double max_shear_press = 0.0;

    double destruct_epsilon1 = 0.0;
    double destruct_deviator = 0.0;
    double destruct_sigma1   = 0.0;
    double destruct_p_pore   = 0.0;
    double destruct_epsilonv = 0.0;

    Q_UNUSED (max_shear_press);

    for (int i=0; i<p_data->count(); i++)
    {
/*
        double curr_val_epsylon1 = p_data->at(i).Epsylon1    ;
        double curr_val_deviator = p_data->at(i).Deviator_kPa;
        double curr_val_sigma1   = p_data->at(i).VerticalPress_kPa;
        double curr_val_pore_press = p_data->at(i).PorePress_kPa;
*/
        double curr_val_epsylon1 = p_data->at(i).Epsylon1    ;
        double curr_val_epsylonv = p_data->at(i).EpsylonV    ;
        double curr_val_deviator = p_data->at(i).Deviator_kPa;
        double curr_val_sigma1   = p_data->at(i).VerticalPress_kPa;
        double curr_val_pore_press = p_data->at(i).PorePress_kPa;
/*
        double curr_val_shear_deform = p_data->at(i).ShearDeform_mm;
        double curr_val_shear_press  = p_data->at(i).ShearPressure_kPa;
*/
        pObrazec->Epsylon1.append (curr_val_epsylon1);
        pObrazec->Deviator.append (curr_val_deviator);
        pObrazec->Sigma1  .append (curr_val_sigma1  );

        // !!!ATT!!! возможно, эти строки нужно будет также перенести под условие CTC
        if (curr_val_epsylon1 > max_epsilon1) max_epsilon1 = curr_val_epsylon1;
        if (curr_val_deviator > max_deviator) max_deviator = curr_val_deviator;
        if (curr_val_sigma1   > max_sigma1  ) max_sigma1   = curr_val_sigma1  ;
//      if (curr_val_shear_press > max_shear_press) max_shear_press = curr_val_shear_press;
        if (p_data->at(i).Trajectory == DataPoint_TriaxialCompression::trjCTC)
        {
            if (curr_val_pore_press > 0.0)
            {
                if (curr_val_pore_press > max_pore_press) max_pore_press = curr_val_pore_press;
                if (min_pore_press < 0.0) min_pore_press = max_pore_press;
                if (curr_val_pore_press < min_pore_press) min_pore_press = curr_val_pore_press;
            }
        }

        if (pObrazec->FirstCTCPoint < 0)
        {
            if (p_data->at(i).Trajectory == DataPoint_TriaxialCompression::trjCTC)
            {
                pObrazec->FirstCTCPoint = i;
                pObrazec->Epsylon1CTC = curr_val_epsylon1;
                pObrazec->DeviatorCTC = curr_val_deviator;
                pObrazec->Sigma1CTC   = curr_val_sigma1  ;
            }
        }

        // паралельно поределяются параметры для точки разрушения
        // а в соответствии c ГОСТ 12248-2010, п. 5.3.4.4, момент разрушения образца
        // это достижения максимума осевой нагрузки или до достижения относительной
        // вертикальной деформации образца с, =0.15 (в зависимости от
        // того, что наступит раньше).
        // !!!ATT!!! про условие 15% мы пока не говорим, это должно быть сделано
        //           в будущих версиях программы, сейчас смотрим только на sigma1 max
        if (curr_val_sigma1 >= max_sigma1)
        {
            destruct_epsilon1 = curr_val_epsylon1  ;
            destruct_deviator = curr_val_deviator  ;
            destruct_sigma1   = curr_val_sigma1    ;
            destruct_p_pore   = curr_val_pore_press;
            destruct_epsilonv = curr_val_epsylonv  ;
        }

    }
    pObrazec->Epsylon1Max = max_epsilon1;
    pObrazec->DeviatorMax = max_deviator;
    pObrazec->Sigma1Max   = max_sigma1  ;

    pObrazec->PorePressMax = max_pore_press;
    pObrazec->PorePressMin = min_pore_press;

//  pObrazec->Epsylon1_50 = pObrazec->Epsylon1CTC + (pObrazec->Epsylon1Max - pObrazec->Epsylon1CTC) / 2.0;
    pObrazec->Deviator_50 = pObrazec->DeviatorCTC + (pObrazec->DeviatorMax - pObrazec->DeviatorCTC) / 2.0;
    pObrazec->Sigma1_50   = pObrazec->Sigma1CTC   + (pObrazec->Sigma1Max   - pObrazec->Sigma1CTC  ) / 2.0;

    pObrazec->DestructPoint_Sigma1   = destruct_sigma1  ;
    pObrazec->DestructPoint_Epsylon1 = destruct_epsilon1;
    pObrazec->DestructPoint_Deviator = destruct_deviator;
    pObrazec->DestructPoint_Ppore    = destruct_p_pore  ;
    pObrazec->DestructPoint_EpsylonV = destruct_epsilonv;

    return true ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
bool DialogProcessPrs3E50 :: GetPointsForExperiment (int obrazcy_list_idx, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1,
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
void DialogProcessPrs3E50 :: SlotOnTableClicked (int Row, int Column)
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
            if (obrazec_idx == ProcessData.USED_EXP_E50.ExpID) ProcessData.USED_EXP_E50.TrendColor = new_color;
            QColor textcolor = ContrastTextColor (new_color);
            ui->tableWidget->item(Row, Column)->setForeground (textcolor);
        }

        Q_UNUSED (curr_color)

        SlotShowProcessedData ();
        SlotSelectionChanged ();
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
void DialogProcessPrs3E50 :: SaveGraphForCalcE (TGraphForCalcE &Graph, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1)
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
void DialogProcessPrs3E50 :: SlotPlotCalcEMouseClick (QMouseEvent *Event)
{
#ifdef __DELETED_FRAGMENT__

    // Event
    QList <QCPGraph *> sel_graphs = ui->pltSigmaEpsylon_2->selectedGraphs ();
//  qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_graphs.count ();

    Q_UNUSED (Event)

#endif /*__DELETED_FRAGMENT__*/

    // если сейчас не установлен режим выбора мышкой точки на графике, то выход
    if ((MouseClickOnGraphMode != 1) && (MouseClickOnGraphMode != 2)) return;

    // поиск номера выделенного графика
    QList <QCPGraph *> sel_graphs = ui->pltSigmaEpsylon_2->selectedGraphs ();
    int sel_count = sel_graphs.count ();
//  qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_count;
    SelectedGraphForCalcE = -1;
    if (sel_count > 0)
    {
        for (int i=0; i<GparhsForCalcE.count(); i++)
        {
            if (GparhsForCalcE[i].pGraph == sel_graphs[0]) {SelectedGraphForCalcE = i; break;}
        }
//      ui->lblCalcEHint->setText ("");
    }
    else return;

    if ((SelectedGraphForCalcE < 0) || (SelectedGraphForCalcE >= GparhsForCalcE.count())) return;


    double coord_xm, coord_ym;
    coord_xm = ui->pltSigmaEpsylon_2->xAxis->pixelToCoord (Event->pos().x());
    coord_ym = ui->pltSigmaEpsylon_2->yAxis ->pixelToCoord (Event->pos().y());
//  qDebug() << "MOUSE: " << "X=" << coord_xm << "    " << "Y=" << coord_ym;

    double coord_xg, coord_yg;
//  pGraphTracer->setGraph (ui->pltSigmaEpsylon_2->graph (0));
    pGraphTracer->setGraph (GparhsForCalcE[SelectedGraphForCalcE].pGraph);
    pGraphTracer->setStyle (QCPItemTracer :: tsCrosshair );
    pGraphTracer->setGraphKey (coord_xm);
    pGraphTracer->updatePosition ();
    coord_xg = pGraphTracer->position->key ();
    coord_yg = pGraphTracer->position->value();
    ui->pltSigmaEpsylon_2->replot ();
//  qDebug() << "GRAPH: " << "X=" << coord_xg << "    " << "Y=" << coord_yg;

    if (MouseClickOnGraphMode == 1)
    {
        CalcEtangentManual_Point1_Epsylon1 = coord_xg;
        CalcEtangentManual_Point1_Sigma1   = coord_yg;
    }
    else if (MouseClickOnGraphMode == 2)
    {
        CalcEtangentManual_Point2_Epsylon1 = coord_xg;
        CalcEtangentManual_Point2_Sigma1   = coord_yg;
    }

//  ui->lblCalcEtangent->setText (QString("расчёт"));
    CalcEtangent ();

#ifdef __DELETED_FRAGMENT__
    /* поиск точки в массиве данных, которую выбрал пользователь */
    int sel_idx = 0;
    while (sel_idx >= 0)
    {
        sel_idx = m_data->TimeMinSQRT.indexOf (coord_xg, sel_idx);
        if (sel_idx < 0) break;
        if (m_data->Epsylon.at(sel_idx) == coord_yg) break;
        sel_idx ++ ;
    }

    if (sel_idx < 0) return;

    /* если идёт процесс выбора 1-ой точки */
    if (PointOnGraphSelectMode == 1)
    {
        double SecLine_p0_x = m_data->TimeMinSQRT.at (sel_idx);
        double SecLine_p0_y = m_data->Epsylon    .at (sel_idx);
        m_data->Meth1ABLineSetLimLow  (SecLine_p0_x, SecLine_p0_y);
//      m_data->Meth1Calc ();
        Meth1CalcAndApply ();
        this->RedrawPlot ();
    }


    /* если идёт процесс выбора 2-ой точки */
    else if (PointOnGraphSelectMode == 2)
    {
        double SecLine_p1_x = m_data->TimeMinSQRT.at (sel_idx);
        double SecLine_p1_y = m_data->Epsylon    .at (sel_idx);
        m_data->Meth1ABLineSetLimHigh (SecLine_p1_x, SecLine_p1_y);
//      m_data->Meth1Calc ();
        Meth1CalcAndApply ();
        this->RedrawPlot ();
    }
#endif /*__DELETED_FRAGMENT__*/




}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: SlotPlotCalcESelectChanged ()
{
    QList <QCPGraph *> sel_graphs = ui->pltSigmaEpsylon_2->selectedGraphs ();
    int sel_count = sel_graphs.count ();
//  qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_count;

    // поиск номера выделенного графика
    SelectedGraphForCalcE = -1;
    if (sel_count > 0)
    {
        for (int i=0; i<GparhsForCalcE.count(); i++)
        {
            if (GparhsForCalcE[i].pGraph == sel_graphs[0]) {SelectedGraphForCalcE = i; break;}
        }

//      ui->rbtCalcE50     ->setVisible (true );
//      ui->rbtCalcEtangent->setVisible (true );

        ui->lblCalcEHint->setText ("");
    }

    // перерисовка графиков так, чтобы отмеченный график выделялся среди остальных
    for (int i=0; i<GparhsForCalcE.count(); i++)
    {
        QPen pen = GparhsForCalcE[i].pGraphCurve->pen ();
        if (i == SelectedGraphForCalcE) pen.setWidth (3);
        else                            pen.setWidth (1);
        GparhsForCalcE[i].pGraphCurve->setPen (pen);
    }
    ui->pltSigmaEpsylon_2->replot ();

    // когда выбран новый график для расчёта E, сбрасываем признак рассчитанного смещения касательной
    FlagCalcEtangentCoefB_IsUnknown = true ;

    // перерисовка графиков
//  SlotRepaintAndRecalc ();
    ui->lblCalcE50     ->setText (QString("расчёт"));
//  ui->lblCalcEtangent->setText (QString("расчёт"));
    CalcE50 ();
    CalcEtangent ();
}
/*------------------------------------------------------------------*/
/*   расчёт значения E и координат 1-ой и 2-ой точек секущей линии  */
/*------------------------------------------------------------------*/
bool DialogProcessPrs3E50 :: CalcE50 ()
{
    bool result = false;

//  ui->lblCalcE50->setText (QString("идёт расчёт"));

    NewCalcVal_E50 = -1.0;
    if (GraphCalcEMaxSigma1  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEMaxSigma1  );
    if (GraphCalcESigma1_50  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcESigma1_50  );
    if (GraphCalcEMinSigma1  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEMinSigma1  );
    if (GraphCalcEEpsylon1_50) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEEpsylon1_50);
    if (GraphCalcESecant     ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcESecant     );
    if (GraphCalcETangent    ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcETangent    );
    GraphCalcEMaxSigma1   = 0;
    GraphCalcESigma1_50   = 0;
    GraphCalcEMinSigma1   = 0;
    GraphCalcEEpsylon1_50 = 0;
    GraphCalcESecant      = 0;
    GraphCalcETangent     = 0;

    if ((SelectedGraphForCalcE < 0) || (SelectedGraphForCalcE >= GparhsForCalcE.count()))
    {
        return false;
    }
/*
    if      (SecLine_p1_ValType == p1valtypeZEROPOINT ) {SecLine_p1_x = 0.0; SecLine_p1_y = 0.0;}
    else if (SecLine_p1_ValType == p1valtypeFIRSTPOINT) {SecLine_p1_x = SelGraph_epsilon1[0]; SecLine_p1_y = SelGraph_deviator[0];}

    if      (SecLine_p2_ValType == p2valtypeSIGMA50POINT ) {SecLine_p2_x = SelGraph_epsilon1_50; SecLine_p2_y = SelGraph_deviator_50;}
    else if (SecLine_p2_ValType == p2valtypeSIGMA50FROMP1)
    {
        SecLine_p2_y   = SecLine_p1_y + (SelGraph_max_deviator - SecLine_p1_y) / 2.0;
        SecLine_p2_x = TMathMethods::FindInVectorsYByX (SelGraph_deviator, SelGraph_epsilon1, SecLine_p2_y);
    }

    ui->lblSecLineP1X->setText (QString::number(SecLine_p1_x));
    ui->lblSecLineP1Y->setText (QString::number(SecLine_p1_y));
    ui->lblSecLineP2X->setText (QString::number(SecLine_p2_x));
    ui->lblSecLineP2Y->setText (QString::number(SecLine_p2_y));

    // расчёт модуля деформации
    if ((SecLine_p2_x - SecLine_p1_x) > 1.0e-8)
    {
        this->E50 = (SecLine_p2_y - SecLine_p1_y) / (SecLine_p2_x - SecLine_p1_x);
    }
    else
    {
        this->E50 = 0.0;
    }
    ui->lblE->setText (QString::number(this->E50));

    // установка значения Ϭ50
    if      (SecLine_p2_ValType == p2valtypeSIGMA50FROMP1) {this->Sigma50 = SecLine_p2_y        ;}
    else                                                   {this->Sigma50 = SelGraph_deviator_50;}
*/
    int sel_idx = GparhsForCalcE[SelectedGraphForCalcE].ObrazecIdxInList;
    if (sel_idx <  0                            ) return false;
    if (sel_idx >= ProcessDataForObrazcy.count()) return false;

    int n = ProcessDataForObrazcy[sel_idx].Epsylon1.count ();
    if (ProcessDataForObrazcy[sel_idx].Sigma1.count () < n) n = ProcessDataForObrazcy[sel_idx].Sigma1.count ();

    ESecLine_X1 = 0.0;
    ESecLine_Y1 = 0.0;

    // поиск 1-ой точки, относящейся к основной фазе эксперимента
    int first_act_point = ProcessDataForObrazcy[sel_idx].FirstCTCPoint;
    if ((first_act_point >= 0) && (first_act_point < n))
    {
        ESecLine_X1 = ProcessDataForObrazcy[sel_idx].Epsylon1.at (first_act_point);
        ESecLine_Y1 = ProcessDataForObrazcy[sel_idx].Sigma1  .at (first_act_point);
    }

    // поиск максимального значения sigma1
    double max_sigma1 = ProcessDataForObrazcy[sel_idx].Sigma1Max;

    // нахождение величины половины максимального значения sigma1
    double sigma1_50 = ProcessDataForObrazcy[sel_idx].Sigma1_50;

    // поиск минимального значения sigma1
    double min_sigma1 = ESecLine_Y1;

    // нахождение epsylon1, соответствующего половине максимальной sigma1
    double epsylon1_50 = TMathMethods::FindInVectorsYByX (
//                                                        GparhsForCalcE[SelectedGraphForCalcE].Deviator,
//                                                        ProcessDataForObrazcy[sel_idx].Deviator,
                                                          ProcessDataForObrazcy[sel_idx].Sigma1  ,
                                                          ProcessDataForObrazcy[sel_idx].Epsylon1,
                                                          sigma1_50);

    // подсчёт значения E50
    if ((epsylon1_50 - ESecLine_X1) > 1.0e-8)
    {
//      this->E50 = (sigma1_50 - ESecLine_Y1) / (epsylon1_50 - ESecLine_X1) / 1000.0; // значение переводится из кПа в МПа
        NewCalcVal_E50 = (sigma1_50 - ESecLine_Y1) / (epsylon1_50 - ESecLine_X1) / 1000.0; // значение переводится из кПа в МПа
        result = true;
    }
    else
    {
//      E50 = -1.0;
        NewCalcVal_E50 = -1.0;
        result = false;
    }

    ESecLine_X2 = epsylon1_50;
    ESecLine_Y2 = sigma1_50  ;

    // отрисовка/скрытие линий построений для расчётов на графике

    if (ui->chkShowCalcLines_E50->isChecked ())
    {
        // если стоит галочка "отображать построения для расчёта E50", то
        // находим координаты и отрисовываем вспомогательные и секущую линию

        // горизонтальная линия, показывающая максимальное значение sigma1
        QVector <double> max_sigma1_x(2), max_sigma1_y(2);
        max_sigma1_x[0] = ui->pltSigmaEpsylon_2->xAxis->range ().lower;
        max_sigma1_x[1] = ui->pltSigmaEpsylon_2->xAxis->range ().upper / 1.5;
        max_sigma1_y[0] = max_sigma1;
        max_sigma1_y[1] = max_sigma1_y[0];
        if (GraphCalcEMaxSigma1) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEMaxSigma1);
        GraphCalcEMaxSigma1 = ui->pltSigmaEpsylon_2->addGraph ();
        GraphCalcEMaxSigma1->setData (max_sigma1_x, max_sigma1_y);
        GraphCalcEMaxSigma1->setPen (QColor(Qt::darkGray));
        GraphCalcEMaxSigma1->setSelectable (false);

        // горизонтальная линия, показывающая значение sigma1_50 (половину максимального)
        QVector <double> sigma1_50_x(2), sigma1_50_y(2);
        if (result)
        {
            sigma1_50_x[0] = ui->pltSigmaEpsylon_2->xAxis->range ().lower;
            sigma1_50_x[1] = epsylon1_50;
            sigma1_50_y[0] = sigma1_50;
            sigma1_50_y[1] = sigma1_50_y[0];
        }
        else
        {
            sigma1_50_x[0] = 0.0;
            sigma1_50_x[1] = 0.0;
            sigma1_50_y[0] = 0.0;
            sigma1_50_y[1] = 0.0;
        }
        if (GraphCalcESigma1_50) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcESigma1_50);
        GraphCalcESigma1_50 = ui->pltSigmaEpsylon_2->addGraph ();
        GraphCalcESigma1_50->setData (sigma1_50_x, sigma1_50_y);
        GraphCalcESigma1_50->setPen (QColor(Qt::darkGray));
        GraphCalcESigma1_50->setSelectable (false);

        // горизонтальная линия, показывающая минимальное значение sigma1
        QVector <double> min_sigma1_x(2), min_sigma1_y(2);
        if (result)
        {
            min_sigma1_x[0] = ui->pltSigmaEpsylon_2->xAxis->range ().lower;
            min_sigma1_x[1] = epsylon1_50;
            min_sigma1_y[0] = min_sigma1;
            min_sigma1_y[1] = min_sigma1_y[0];
        }
        else
        {
            min_sigma1_x[0] = 0.0;
            min_sigma1_x[1] = 0.0;
            min_sigma1_y[0] = 0.0;
            min_sigma1_y[1] = 0.0;
        }
        if (GraphCalcEMinSigma1) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEMinSigma1);
        GraphCalcEMinSigma1 = ui->pltSigmaEpsylon_2->addGraph ();
        GraphCalcEMinSigma1->setData (min_sigma1_x, min_sigma1_y);
        GraphCalcEMinSigma1->setPen (QColor(Qt::darkGray));
        GraphCalcEMinSigma1->setSelectable (false);

        // вертикальная линия от горизонтальной оси к точке sigma1_50
        QVector <double> epsylon1_50_x(2), epsylon1_50_y(2);
        if (result)
        {
            epsylon1_50_x[0] = epsylon1_50;
            epsylon1_50_x[1] = epsylon1_50;
            epsylon1_50_y[0] = sigma1_50;
            epsylon1_50_y[1] = ui->pltSigmaEpsylon_2->yAxis->range ().lower;
        }
        else
        {
            epsylon1_50_x[0] = 0.0;
            epsylon1_50_x[1] = 0.0;
            epsylon1_50_y[0] = 0.0;
            epsylon1_50_y[1] = 0.0;
        }
        if (GraphCalcEEpsylon1_50) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEEpsylon1_50);
        GraphCalcEEpsylon1_50 = ui->pltSigmaEpsylon_2->addGraph ();
        GraphCalcEEpsylon1_50->setData (epsylon1_50_x, epsylon1_50_y);
        GraphCalcEEpsylon1_50->setPen (QColor(Qt::darkGray));
        GraphCalcEEpsylon1_50->setSelectable (false);

        QVector <double> secant_x(3), secant_y(3);
        if (result)
        {
            secant_x[0] = ESecLine_X1;
            secant_x[1] = ESecLine_X2;    secant_x[2] = ESecLine_X2 + (ESecLine_X2 - ESecLine_X1);
            secant_y[0] = ESecLine_Y1;
            secant_y[1] = ESecLine_Y2;    secant_y[2] = max_sigma1;
        }
        else
        {
            secant_x[0] = 0.0;
            secant_x[1] = 0.0;
            secant_y[0] = 0.0;
            secant_y[1] = 0.0;
        }
        if (GraphCalcESecant   ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcESecant   );
        GraphCalcESecant    = ui->pltSigmaEpsylon_2->addGraph ();
        GraphCalcESecant   ->setData (secant_x, secant_y);
        GraphCalcESecant   ->setPen (QColor(Qt::darkBlue));
        GraphCalcESecant   ->setSelectable (false);

        ui->pltSigmaEpsylon_2->replot ();

    }
    else
    {
        // если галочка "отобразить построения для расчёта E" снята, то
        // график касательной убирается

        if (GraphCalcEMaxSigma1  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEMaxSigma1  );
        if (GraphCalcESigma1_50  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcESigma1_50  );
        if (GraphCalcEMinSigma1  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEMinSigma1  );
        if (GraphCalcEEpsylon1_50) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEEpsylon1_50);
        if (GraphCalcESecant     ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcESecant     );
        GraphCalcEMaxSigma1   = 0;
        GraphCalcESigma1_50   = 0;
        GraphCalcEMinSigma1   = 0;
        GraphCalcEEpsylon1_50 = 0;
        GraphCalcESecant      = 0;
        ui->pltSigmaEpsylon_2->replot ();

    } // endif chkShowCalcLines_E50

    // вывод значения в текстовом виде
    if (result)
    {
//      ui->lblE50->setText (QString("E 50 = ") + QString::number(this->E50) + QString(" (МПа)"));
//      ui->lblE50->setText (QString("E 50 = ") + QString::number(NewCalcVal_E50) + QString(" (МПа)"));
//      ui->rbtCalcE50->setText (QString("E 50 = ") + QString::number(NewCalcVal_E50) + QString(" (МПа)"));
        ui->lblCalcE50->setText (QString::number(NewCalcVal_E50));
    }
    else
    {
//      ui->lblE50->setText ("E 50 = ??? (МПа)");
//      ui->rbtCalcE50->setText (QString("E 50 = ") + QString("???") + QString(" (МПа)"));
        ui->lblCalcE50->setText (QString("???"));
    }

    return result;
}

/*------------------------------------------------------------------*/
/*   расчёт значения E (E касательного)                             */
/*------------------------------------------------------------------*/
bool DialogProcessPrs3E50 :: CalcEtangent ()
{
    bool result = false;
#ifdef __DELETED_FRAGMENT__
    double k_a, k_b;
    TMathMethods math_methods;

//  ui->lblCalcEtangent->setText (QString("идёт расчёт"));

/*
    if (GraphCalcEMaxSigma1  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEMaxSigma1  );
    if (GraphCalcESigma1_50  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcESigma1_50  );
    if (GraphCalcEMinSigma1  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEMinSigma1  );
    if (GraphCalcEEpsylon1_50) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEEpsylon1_50);
    if (GraphCalcESecant     ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcESecant     );
    GraphCalcEMaxSigma1   = 0;
    GraphCalcESigma1_50   = 0;
    GraphCalcEMinSigma1   = 0;
    GraphCalcEEpsylon1_50 = 0;
    GraphCalcESecant      = 0;
*/
    if ((SelectedGraphForCalcE < 0) || (SelectedGraphForCalcE >= GparhsForCalcE.count()))
    {
        return false;
    }

    int sel_idx = GparhsForCalcE[SelectedGraphForCalcE].ObrazecIdxInList;
    if (sel_idx <  0                            ) return false;
    if (sel_idx >= ProcessDataForObrazcy.count()) return false;

    // сброс результата перед началом расчёта
    NewCalcVal_Etangent = -1.0;

    // ----- расчёт E(tangent) в автоматическом режиме ----- //
    if (CalcModeEtangent == etancalcmodeAUTO)
    {

        int n = ProcessDataForObrazcy[sel_idx].Epsylon1.count ();
        if (ProcessDataForObrazcy[sel_idx].Sigma1.count () < n) n = ProcessDataForObrazcy[sel_idx].Sigma1.count ();

        // поиск 1-ой точки, относящейся к основной фазе эксперимента
        int first_act_point = ProcessDataForObrazcy[sel_idx].FirstCTCPoint;
        if (first_act_point  < 0) first_act_point = 0;
        if (first_act_point >= n) first_act_point = 0;

        double epsylon1 [n];
        double sigma1   [n];
        int j = 0;
        for (int i=first_act_point; i<n; i++)
        {
            epsylon1 [j] = ProcessDataForObrazcy[sel_idx].Epsylon1 [i];
            sigma1   [j] = ProcessDataForObrazcy[sel_idx].Sigma1   [i];
            j ++ ;
        }
        int calc_points_count = j;
/*
        CalcEtangentManual_Point1_Epsylon1 = epsylon1 [0];
        CalcEtangentManual_Point1_Sigma1   = sigma1   [0];
        CalcEtangentManual_Point2_Epsylon1 = epsylon1 [calc_points_count-1];
        CalcEtangentManual_Point2_Sigma1   = sigma1   [calc_points_count-1];
*/
        // собственно автоматический расчёт
        math_methods.SetDataPointArray (epsylon1, sigma1, calc_points_count);
        result = math_methods.LongestLinePartOfDataPointArray (&k_a, &k_b);
        NewCalcVal_Etangent = (k_a) / 1000.0; // значение переводится из кПа в МПа
        CalcEtangentCoefB = k_b;
        FlagCalcEtangentCoefB_IsUnknown = false;
    }

    // ----- расчёт E(tangent) в ручном режиме ----- //
    else if (CalcModeEtangent == etancalcmodeMANUAL)
    {
        // если 2-ая точка левее 1-ой, то меняем их местами
        if (CalcEtangentManual_Point2_Epsylon1 <= CalcEtangentManual_Point1_Epsylon1)
        {
            double tmp1_x, tmp1_y;
            tmp1_x = CalcEtangentManual_Point1_Epsylon1;
            tmp1_y = CalcEtangentManual_Point1_Sigma1  ;
            CalcEtangentManual_Point1_Epsylon1 = CalcEtangentManual_Point2_Epsylon1;
            CalcEtangentManual_Point1_Sigma1   = CalcEtangentManual_Point2_Sigma1  ;
            CalcEtangentManual_Point2_Epsylon1 = tmp1_x;
            CalcEtangentManual_Point2_Sigma1   = tmp1_y;
        }

        double dx = (CalcEtangentManual_Point2_Epsylon1 - CalcEtangentManual_Point1_Epsylon1);
        double dy = (CalcEtangentManual_Point2_Sigma1   - CalcEtangentManual_Point1_Sigma1  );

        // если точки не отличаются по координате x (epsylon1), то
        // расчёт невозможен
        if (dx <= 1.0e-5)
        {
            result = false;
        }
        else
        {
            k_a =  dy / dx;
            NewCalcVal_Etangent = (k_a) / 1000.0; // значение переводится из кПа в МПа
            k_b = CalcEtangentManual_Point1_Sigma1   - CalcEtangentManual_Point1_Epsylon1 * k_a;
            CalcEtangentCoefB = k_b;
            FlagCalcEtangentCoefB_IsUnknown = false;

            result = true ;
        }
    }

    // отрисовка/скрытие линий построений для расчётов на графике

    if (ui->chkShowCalcLines_Etangent->isChecked ())
    {
        // если стоит галочка "отображать построения для расчёта E", то
        // находим координаты и отрисовываем касательную линию

        double epsylon_min = ui->pltSigmaEpsylon_2->xAxis->range ().lower;
        double epsylon_max = ui->pltSigmaEpsylon_2->xAxis->range ().upper / 1.5;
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
        if (GraphCalcETangent  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcETangent  );
        GraphCalcETangent   = ui->pltSigmaEpsylon_2->addGraph ();
        GraphCalcETangent  ->setData (e_tangent_x, e_tangent_y);
        GraphCalcETangent  ->setPen (QColor(Qt::darkRed));

        ui->pltSigmaEpsylon_2->replot ();

    }
    else
    {
        // если галочка "отобразить построения для расчёта E" снята, то
        // график касательной убирается

        if (GraphCalcETangent  ) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcETangent  );
        GraphCalcETangent = 0;
        ui->pltSigmaEpsylon_2->replot ();
    }

    // отрисовка значений точек 1 и 2 для ручного расчёта E
    ui->lblCalcParamsE_Point1_x->setText (QString::number (CalcEtangentManual_Point1_Epsylon1));
    ui->lblCalcParamsE_Point1_y->setText (QString::number (CalcEtangentManual_Point1_Sigma1  ));
    ui->lblCalcParamsE_Point2_x->setText (QString::number (CalcEtangentManual_Point2_Epsylon1));
    ui->lblCalcParamsE_Point2_y->setText (QString::number (CalcEtangentManual_Point2_Sigma1  ));

    // отрисовка выбора режима расчёта ручной/автоматический
    if ((!flagIn_on_rbtCalcParamsE_Auto_clicked) && (!flagIn_on_rbtCalcParamsE_Manual_clicked))
    {
        if (CalcModeEtangent == etancalcmodeMANUAL)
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
//      ui->lblEtangent->setText (QString("E = ") + QString::number(NewCalcVal_Etangent) + QString(" (МПа)"));
//      ui->rbtCalcEtangent->setText (QString("E = ") + QString::number(NewCalcVal_Etangent) + QString(" (МПа)"));
        ui->lblCalcEtangent->setText (QString::number(NewCalcVal_Etangent));
    }
    else
    {
//      ui->lblEtangent->setText ("E = ??? (МПа)");
//      ui->rbtCalcEtangent->setText (QString("E = ") + QString("???") + QString(" (МПа)"));
        ui->lblCalcEtangent->setText (QString("???"));
    }
#endif /*__DELETED_FRAGMENT__*/

    return result;
}

/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: ShowReportPanel ()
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
void DialogProcessPrs3E50 :: on_btnReportCreate_clicked ()
{
    if (ProcessDataForObrazcy.count() < 1) return;

// временный способ указать какой тип обработки PRS3 используется,
// чтобы знать, с какой таблицей в БД иметь дело.
// может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
if (ProcessType != "PRS3")
{
    int obrazec_idx_for_common_data = 0; // образец, из данных которого будут взяты некоторые общие данные для отчёта
    int obrazec_idx_for_sigma3_fic  = 0; // образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к Fi, C
    int obrazec_idx_for_sigma3_e50  = 0; // образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к E
    double sigma3_max;

    // выбираем образец, из данных которого будут взяты некоторые общие данные для отчёта
    // находим первый образец, используемый в вычислениях (хоть Fi, C, хоть E)
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagFIC || ProcessDataForObrazcy[i].UsedFlagE) {obrazec_idx_for_common_data = i; break;}
    }

    // выбираем образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к Fi, C
    obrazec_idx_for_sigma3_fic  = obrazec_idx_for_common_data;
    // среди всех образцов, используемых при расчёте Fi, С, выбираем тот, у которого значение sigma3 максимальное
    sigma3_max = -1.0;
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagFIC)
        {
            double sigma3 = ProcessDataForObrazcy[i].Sigma3;
            if (sigma3 > sigma3_max) {obrazec_idx_for_sigma3_fic = i; sigma3_max = sigma3;}
        }
    }

    // выбираем образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к E
    obrazec_idx_for_sigma3_e50  = obrazec_idx_for_common_data;
    // находим первый образец, используемый в вычислениях E (такой, вообще-то, должен быть один)
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagE) {obrazec_idx_for_sigma3_e50 = i; break;}
    }


//  if ((FCE_FC_E_Mode == fce_fc_eMODE_FCE) || (FCE_FC_E_Mode == fce_fc_eMODE_FC) || (FCE_FC_E_Mode == fce_fc_eMODE_E))
    {
        TDataManager :: ReportParams_OLD.LaborNo       = Proba.PROBA_NAME;
        TDataManager :: ReportParams_OLD.Zakazchik     = Proba.SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION; // !!!ATT!!! временно вместо названия Заказчика по умолчанию используется описание объекта
//      TDataManager :: ReportParams_OLD.ObjectName    = Proba.SKVAZHINA_DATA.OBJECT_DATA.NAME;
//      TDataManager :: ReportParams_OLD.SkvazhinaName = Proba.SKVAZHINA_DATA.NAME;
        TDataManager :: ReportParams_OLD.ObjectName    = Proba.SKVAZHINA_DATA.OBJECT_DATA.NAME + "    " + Proba.SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION;
        TDataManager :: ReportParams_OLD.SkvazhinaName = Proba.SKVAZHINA_DATA.NAME             + "    " + Proba.SKVAZHINA_DATA.DESCRIPTION;
        TDataManager :: ReportParams_OLD.Deep          = Proba.DEEP;
        TDataManager :: ReportParams_OLD.GruntName     = Soil::nameByTypeID (Proba.GRUNT_TYPE);
        TDataManager :: ReportParams_OLD.GruntState    = ProcessDataForObrazcy[0].GruntState;
        TDataManager :: ReportParams_OLD.IGE           = QString::number (Proba.IGE_NO);
        switch (ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentSchema.GetValue ())
        {
            case TNN_KN_KD::NN : TDataManager :: ReportParams_OLD.ExperimentSchema = "НН"; TDataManager :: ReportParams_OLD.ShowPporeFlag = false; break;
            case TNN_KN_KD::KN : TDataManager :: ReportParams_OLD.ExperimentSchema = "КН"; TDataManager :: ReportParams_OLD.ShowPporeFlag = true ; break;
            case TNN_KN_KD::KD : TDataManager :: ReportParams_OLD.ExperimentSchema = "КД"; TDataManager :: ReportParams_OLD.ShowPporeFlag = false; break;
            default            : TDataManager :: ReportParams_OLD.ExperimentSchema = "  "; TDataManager :: ReportParams_OLD.ShowPporeFlag = false;
        }

        TDataManager :: ReportParams_OLD.ExperimentMode   = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        TDataManager :: ReportParams_OLD.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        TDataManager :: ReportParams_OLD.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
//      TDataManager :: ReportParams_OLD.ConsPressMpa  = 0.0;
        TDataManager :: ReportParams_OLD.ConsPressMpa_FiC = ProcessDataForObrazcy[obrazec_idx_for_sigma3_fic ].Sigma3 / 1000.0; // перевод из кПа в МПа
        TDataManager :: ReportParams_OLD.ConsPressMpa_E50 = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e50 ].Sigma3 / 1000.0; // перевод из кПа в МПа
        TDataManager :: ReportParams_OLD.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;

        // Ro_s
        TDataManager :: ReportParams_OLD.GruntParam[0].Value    = QString::number (Proba.RO_S);
        // Ro
        TDataManager :: ReportParams_OLD.GruntParam[1].Value    = QString::number (Proba.RO  );
        // Ro_d
        TDataManager :: ReportParams_OLD.GruntParam[2].Value    = QString::number (Proba.RO_D);
        // n
        TDataManager :: ReportParams_OLD.GruntParam[3].Value    = QString::number (Proba.PORIST_N);
        // e
        TDataManager :: ReportParams_OLD.GruntParam[4].Value    = QString::number (Proba.PORIST_E);
        // W
        TDataManager :: ReportParams_OLD.GruntParam[5].Value    = QString::number (Proba.WLAZHN_W);
        // S_r
//      TDataManager :: ReportParams_OLD.GruntParam[6].Value    = "";
        TDataManager :: ReportParams_OLD.GruntParam[6].Value    = QString::number (Proba.GetS_r());
        // I_r
        TDataManager :: ReportParams_OLD.GruntParam[7].Value    = QString::number (Proba.PLAST_IP);
        // I_L
        TDataManager :: ReportParams_OLD.GruntParam[8].Value    = QString::number (Proba.PLAST_IL);
        // I_om
        TDataManager :: ReportParams_OLD.GruntParam[9].Value    = "";


        TDataManager :: ReportParams_OLD.GruntParam_Ro           .Value = (Proba.RO            > 0.0) ? QString::number (Proba.RO           ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_RoS          .Value = (Proba.RO_S          > 0.0) ? QString::number (Proba.RO_S         ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_RoD          .Value = (Proba.RO_D          > 0.0) ? QString::number (Proba.RO_D         ) : QString ("");
                                                                                      
        TDataManager :: ReportParams_OLD.GruntParam_Kpor         .Value = (Proba.PORIST_E      > 0.0) ? QString::number (Proba.PORIST_E     ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Porist_N     .Value = (Proba.PORIST_N      > 0.0) ? QString::number (Proba.PORIST_N     ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Porist_E     .Value = (Proba.PORIST_E      > 0.0) ? QString::number (Proba.PORIST_E     ) : QString ("");

//      TDataManager :: ReportParams_OLD.GruntParam_Sr           .Value = QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Sr           .Value = (Proba.GetS_r()      > 0.0) ? QString::number (Proba.GetS_r()     ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Wlazhn_W     .Value = (Proba.WLAZHN_W      > 0.0) ? QString::number (Proba.WLAZHN_W     ) : QString ("");
//      TDataManager :: ReportParams_OLD.GruntParam_Wlazhn_Wl    .Value = QString ("");
//      TDataManager :: ReportParams_OLD.GruntParam_Wlazhn_Wp    .Value = QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Wlazhn_Wl    .Value = (Proba.PLAST_GR_TEK  > 0.0) ? QString::number (Proba.PLAST_GR_TEK ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Wlazhn_Wp    .Value = (Proba.PLAST_GR_RAS  > 0.0) ? QString::number (Proba.PLAST_GR_RAS ) : QString ("");

        TDataManager :: ReportParams_OLD.GruntParam_Plast_Ip     .Value = (Proba.WLAZHN_W      > 0.0) ? QString::number (Proba.PLAST_IP     ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Plast_IL     .Value = (Proba.WLAZHN_W      > 0.0) ? QString::number (Proba.PLAST_IL     ) : QString ("");

        TDataManager :: ReportParams_OLD.GruntParam_SKALN_SIGMA_SZH .Value = (Proba.SKALN_SIGMA_SZH  > 0.0) ? QString::number (Proba.SKALN_SIGMA_SZH ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_SKALN_SIGMA_RAST.Value = (Proba.SKALN_SIGMA_RAST > 0.0) ? QString::number (Proba.SKALN_SIGMA_RAST) : QString ("");

        TDataManager :: ReportParams_OLD.GruntParam_Gran_P10     .Value = (Proba.GRAN_P10      > 0.0) ? QString::number (Proba.GRAN_P10     ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_10_5    .Value = (Proba.GRAN_10_5     > 0.0) ? QString::number (Proba.GRAN_10_5    ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_5_2     .Value = (Proba.GRAN_5_2      > 0.0) ? QString::number (Proba.GRAN_5_2     ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_2_1     .Value = (Proba.GRAN_2_1      > 0.0) ? QString::number (Proba.GRAN_2_1     ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_1_05    .Value = (Proba.GRAN_1_05     > 0.0) ? QString::number (Proba.GRAN_1_05    ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_05_025  .Value = (Proba.GRAN_05_025   > 0.0) ? QString::number (Proba.GRAN_05_025  ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_025_01  .Value = (Proba.GRAN_025_01   > 0.0) ? QString::number (Proba.GRAN_025_01  ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_01_005  .Value = (Proba.GRAN_01_005   > 0.0) ? QString::number (Proba.GRAN_01_005  ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_005_001 .Value = (Proba.GRAN_005_001  > 0.0) ? QString::number (Proba.GRAN_005_001 ) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_001_0005.Value = (Proba.GRAN_001_0005 > 0.0) ? QString::number (Proba.GRAN_001_0005) : QString ("");
        TDataManager :: ReportParams_OLD.GruntParam_Gran_m0005   .Value = (Proba.GRAN_m0005    > 0.0) ? QString::number (Proba.GRAN_m0005   ) : QString ("");


//      TDataManager :: ReportParams_OLD.PlotFiC = ui->pltCoulombMohr_0 ->toPixmap (ui->pltCoulombMohr_0 ->viewport().width(), ui->pltCoulombMohr_0 ->viewport().height(), 2.0);
//      TDataManager :: ReportParams_OLD.PlotE50 = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);
        TDataManager :: ReportParams_OLD.PlotE50 = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);
/*
        // чтобы в отчёт передать изображение графика девиатор-напряжение (который в окне расчётов обычно не виден)
        // сначала делаем его видимым, потом копируем, потом снова скрываем
        {
        int cur_opened_page_index = ui->stkDiagramms->currentIndex();
        ui->stkDiagramms->setCurrentIndex (5);
        TDataManager :: ReportParams_OLD.PlotDeviatorEpsylon = ui->pltReportDeviatorEpsylon->toPixmap (ui->pltReportDeviatorEpsylon->viewport().width(), ui->pltReportDeviatorEpsylon->viewport().height(), 2.0);
        TDataManager :: ReportParams_OLD.PlotFiC             = ui->pltReportCoulombMohr    ->toPixmap (ui->pltReportCoulombMohr    ->viewport().width(), ui->pltReportCoulombMohr    ->viewport().height(), 2.0);
        ui->stkDiagramms->setCurrentIndex (cur_opened_page_index);
        }
*/
#ifdef __DELETED_FRAGMENT__
        // отображение рассчитанных значений Fi, C, E
        TDataManager :: ReportParams_OLD.Fi  = ProcessData.Fi ;
        TDataManager :: ReportParams_OLD.C   = ProcessData.C  ;
//      TDataManager :: ReportParams_OLD.E50 = ProcessData.Get_Old_E_E50 ();
        TDataManager :: ReportParams_OLD.E50      = ProcessData.Get_E50      ();
        TDataManager :: ReportParams_OLD.Etangent = ProcessData.Get_Etangent ();
        TDataManager :: ReportParams_OLD.Puasson  = ProcessData.Puasson;
        TDataManager :: ReportParams_OLD.Dilatan  = ProcessData.Dilatan;
#endif /*__DELETED_FRAGMENT__*/
        // отображение рассчитанных значений E50
        TDataManager :: ReportParams_OLD.E50      = ProcessData.Get_E50      ();

        // Занесение необходимых для отчёта данных по каждому из экспериментов
        // Записываются данные только по тем экспериментам, которые используются
        // в расчётах
        TDataManager :: ReportParams_OLD.ExperimentData.clear ();
        for (int i=0; i<ProcessDataForObrazcy.count(); i++)
        {
            TReportExperimentData_Prs3 exp_data;
//          exp_data.Color     = ProcessDataForObrazcy[i].
            exp_data.Sigma3    = ProcessDataForObrazcy[i].Sigma3;
            exp_data.Deviator  = ProcessDataForObrazcy[i].DeviatorMax;
            exp_data.Ppore     = ProcessDataForObrazcy[i].PorePressMax;
            exp_data.UsedInFiC = ProcessDataForObrazcy[i].UsedFlagFIC;
            exp_data.UsedInE50 = ProcessDataForObrazcy[i].UsedFlagE  ;
            exp_data.Color     = ui->tableWidget->item (i, 0)->backgroundColor ();
            TDataManager :: ReportParams_OLD.ExperimentData.append (exp_data);
        }
/*
        if (FCE_FC_E_Mode == fce_fc_eMODE_FCE)
        {
            TDataManager :: ReportParams_OLD.MakePageFiC = true ;
            TDataManager :: ReportParams_OLD.MakePageE50 = true ;
        }
        else if (FCE_FC_E_Mode == fce_fc_eMODE_FC)
        {
            TDataManager :: ReportParams_OLD.MakePageFiC = true ;
            TDataManager :: ReportParams_OLD.MakePageE50 = false;
        }
        else if (FCE_FC_E_Mode == fce_fc_eMODE_E)
*/
        {
            TDataManager :: ReportParams_OLD.MakePageFiC = false;
            TDataManager :: ReportParams_OLD.MakePageE50 = true ;
        }

//      pMainObject->ReportDialog ();

        ReportParamsDialog_OLD p_dlg (0);
        int dlg_result;
        dlg_result = p_dlg.exec ();
        if (dlg_result != QDialog::Accepted)
        {
//          ReportFileName = "";
            return;
        }
//      ReportFileName = p_dlg.GetReportFileName ();
        ProcessData.ReportFileName = p_dlg.GetReportFileName ();
// !!!ATT!!! Внимание! Переделать правильно!
//      if      (FCE_FC_E_Mode == fce_fc_eMODE_FCE) pMainObject->DBUpdReportFileName_Prs3_FCE (&ProcessData);
//      else if (FCE_FC_E_Mode == fce_fc_eMODE_FC ) pMainObject->DBUpdReportFileName_Prs3_FC  (&ProcessData);
//      else if (FCE_FC_E_Mode == fce_fc_eMODE_E  ) pMainObject->DBUpdReportFileName_Prs3_E   (&ProcessData);
        pMainObject->DBUpdReportFileName_Prs3_E   (&ProcessData);

        // здесь производится сохранение пути к каталогу отчётов.
        // SetLastReportDirPath занесёт путь в TDataManager::ReportParams.DefaultReportDir,
        // то есть, получится сохранение значения самого в себя. Но кроме этого метод также
        // сохранит значение в базе данных, благодаря чему путь восстановится при следующих
        // открытиях базы данных
//      pMainObject->SetLastReportDirPath (TDataManager::ReportParams.DefaultReportDir);

        ShowReportPanel ();
    }
}
else
{
    pMainObject->MakeWithDialogReportOfProcess_Prs3 (pProbaDataModel, ProcessData, QString (""));
    ShowReportPanel ();
}
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50::on_btnReportView_clicked()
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
void DialogProcessPrs3E50::on_btnReportDelete_clicked()
{
    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта ";
/*
    if      (FCE_FC_E_Mode == fce_fc_eMODE_FCE) question_str = question_str + "φ, c, E";
    else if (FCE_FC_E_Mode == fce_fc_eMODE_FC ) question_str = question_str + "φ, c";
    else if (FCE_FC_E_Mode == fce_fc_eMODE_E  ) question_str = question_str + "E";
*/
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    if      (ProcessType == "PRS3_FCE") question_str = question_str + "φ, c, E";
    else if (ProcessType == "PRS3_FC" ) question_str = question_str + "φ, c";
    else if (ProcessType == "PRS3_E"  ) question_str = question_str + "E";
    else if (ProcessType == "PRS3_CU" ) question_str = question_str + "Cu";
    else if (ProcessType == "PRS3"    ) question_str = question_str + "";

    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return;

    ProcessData.ReportFileName = "";
/*
    if      (FCE_FC_E_Mode == fce_fc_eMODE_FCE) pMainObject->DBDelReportFileName_Prs3_FCE (&ProcessData);
    else if (FCE_FC_E_Mode == fce_fc_eMODE_FC ) pMainObject->DBDelReportFileName_Prs3_FC  (&ProcessData);
    else if (FCE_FC_E_Mode == fce_fc_eMODE_E  ) pMainObject->DBDelReportFileName_Prs3_E   (&ProcessData);
*/
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    if      (ProcessType == "PRS3_FCE") pMainObject->DBDelReportFileName_Prs3_FCE (&ProcessData);
    else if (ProcessType == "PRS3_FC" ) pMainObject->DBDelReportFileName_Prs3_FC  (&ProcessData);
    else if (ProcessType == "PRS3_E"  ) pMainObject->DBDelReportFileName_Prs3_E   (&ProcessData);
    else if (ProcessType == "PRS3_CU" ) pMainObject->DBDelReportFileName_Prs3_CU  (&ProcessData);
    else if (ProcessType == "PRS3"    ) pMainObject->DBDelReportFileName_Prs3     (&ProcessData);

    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: on_btnReportNew_clicked ()
{
    on_btnReportCreate_clicked ();
}
/*------------------------------------------------------------------*/
bool DialogProcessPrs3E50 :: WasReportMade (QString &argReportFileName)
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


void DialogProcessPrs3E50::on_btnTest1_clicked()
{
    if (ui->stkDiagramms->currentIndex() != 5) ui->stkDiagramms->setCurrentIndex (5);
    else                                       ui->stkDiagramms->setCurrentIndex (4);
}
/*------------------------------------------------------------------*/



void DialogProcessPrs3E50::on_btnCalcParamE_clicked()
{
    if (CalcParamsEIsVisible) HideCalcParamsE ();
    else                      ShowCalcParamsE ();
}

void DialogProcessPrs3E50 :: ShowCalcParamsE ()
{
    ui->grpCalcParamsE->setVisible (true );
    ui->btnCalcParamE->setText ("Скрыть параметры");

    CalcParamsEIsVisible = true ;
}
void DialogProcessPrs3E50 :: HideCalcParamsE ()
{
    ui->grpCalcParamsE->setVisible (false);
    ui->btnCalcParamE->setText ("Показать параметры");

    CalcParamsEIsVisible = false;
}

void DialogProcessPrs3E50::on_btnCalcParamsE_Point1_clicked()
{
    // если мы уже находились в режиме выбора 1-ой точки, то
    // данное нажатие кнопки (оно повторное) отключает данный режим
    // и возвращаемся к режиму выбора графика
    if (MouseClickOnGraphMode == 1)
    {
        MouseClickOnGraphMode = 0;

        ui->btnCalcParamsE_Point1->setText ("Задать");
        ui->btnCalcParamsE_Point2->setText ("Задать");
        ui->btnCalcParamsE_Point1->setStyleSheet ("background-color:lightgray");
        ui->btnCalcParamsE_Point2->setStyleSheet ("background-color:lightgray");

        pGraphTracer->setGraph (0);
        pGraphTracer->setStyle (QCPItemTracer :: tsNone );

        ui->pltSigmaEpsylon_2->setInteraction(QCP::iSelectPlottables, true );
        ui->pltSigmaEpsylon_2->replot ();
    }

    // если данное нажатие первичное, то есть, если мы до этого
    // не находились в режиме выбора 1-ой точки, то переходим
    // к этому режиму
    else
    {
        // поиск номера выделенного графика
        QList <QCPGraph *> sel_graphs = ui->pltSigmaEpsylon_2->selectedGraphs ();
        int sel_count = sel_graphs.count ();
//      qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_count;
        SelectedGraphForCalcE = -1;
        if (sel_count > 0)
        {
            for (int i=0; i<GparhsForCalcE.count(); i++)
            {
                if (GparhsForCalcE[i].pGraph == sel_graphs[0]) {SelectedGraphForCalcE = i; break;}
            }
//          ui->lblCalcEHint->setText ("");
        }
        else return;

        if ((SelectedGraphForCalcE < 0) || (SelectedGraphForCalcE >= GparhsForCalcE.count())) return;

        MouseClickOnGraphMode = 1;

        ui->btnCalcParamsE_Point1->setText ("Завершить");
        ui->btnCalcParamsE_Point2->setText ("Задать");
        ui->btnCalcParamsE_Point1->setStyleSheet ("background-color:lightgreen");
        ui->btnCalcParamsE_Point2->setStyleSheet ("background-color:lightgray" );

        ui->pltSigmaEpsylon_2->setInteraction(QCP::iSelectPlottables, false);

        GparhsForCalcE[SelectedGraphForCalcE].pGraph->setSelected (true);
    }

    return;
}

void DialogProcessPrs3E50::on_btnCalcParamsE_Point2_clicked()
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

        ui->pltSigmaEpsylon_2->setInteraction(QCP::iSelectPlottables, true );
        ui->pltSigmaEpsylon_2->replot ();
    }

    // если данное нажатие первичное, то есть, если мы до этого
    // не находились в режиме выбора 2-ой точки, то переходим
    // к этому режиму
    else
    {
        // поиск номера выделенного графика
        QList <QCPGraph *> sel_graphs = ui->pltSigmaEpsylon_2->selectedGraphs ();
        int sel_count = sel_graphs.count ();
//      qDebug () << "Mouse Event * * * * * * * *, selected graphs count = " << sel_count;
        SelectedGraphForCalcE = -1;
        if (sel_count > 0)
        {
            for (int i=0; i<GparhsForCalcE.count(); i++)
            {
                if (GparhsForCalcE[i].pGraph == sel_graphs[0]) {SelectedGraphForCalcE = i; break;}
            }
//          ui->lblCalcEHint->setText ("");
        }
        else return;

        if ((SelectedGraphForCalcE < 0) || (SelectedGraphForCalcE >= GparhsForCalcE.count())) return;

        MouseClickOnGraphMode = 2;

        ui->btnCalcParamsE_Point1->setText ("Задать"   );
        ui->btnCalcParamsE_Point2->setText ("Завершить");
        ui->btnCalcParamsE_Point1->setStyleSheet ("background-color:lightgray" );
        ui->btnCalcParamsE_Point2->setStyleSheet ("background-color:lightgreen");

        ui->pltSigmaEpsylon_2->setInteraction(QCP::iSelectPlottables, false);

        GparhsForCalcE[SelectedGraphForCalcE].pGraph->setSelected (true);
    }

    return;
}

void DialogProcessPrs3E50::on_rbtCalcParamsE_Auto_clicked()
{
#ifdef __DELETED_FRAGMENT__
    CalcModeEtangent = etancalcmodeAUTO  ;
    ui->lblCalcEtangent->setText (QString("расчёт"));

    flagIn_on_rbtCalcParamsE_Auto_clicked   = true ;
    CalcEtangent ();
    flagIn_on_rbtCalcParamsE_Auto_clicked   = false;
#endif /*__DELETED_FRAGMENT__*/
}

void DialogProcessPrs3E50::on_rbtCalcParamsE_Manual_clicked()
{
#ifdef __DELETED_FRAGMENT__
    CalcModeEtangent = etancalcmodeMANUAL;
    ui->lblCalcEtangent->setText (QString("расчёт"));

    flagIn_on_rbtCalcParamsE_Manual_clicked = true ;
    CalcEtangent ();
    flagIn_on_rbtCalcParamsE_Manual_clicked = false;
#endif /*__DELETED_FRAGMENT__*/
}

void DialogProcessPrs3E50::on_chkShowCalcLines_E50_clicked()
{
    CalcE50 ();
}

void DialogProcessPrs3E50::on_chkShowCalcLines_Etangent_clicked()
{
    CalcEtangent ();
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3E50 :: MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsPrs3 &argReportPrs3)
{
    if (ProcessDataForObrazcy.count() < 1) return;

    int obrazec_idx_for_common_data = 0; // образец, из данных которого будут взяты некоторые общие данные для отчёта
    int obrazec_idx_for_sigma3_fic  = 0; // образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к Fi, C
    int obrazec_idx_for_sigma3_e50  = 0; // образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к E
    double sigma3_max;

    // выбираем образец, из данных которого будут взяты некоторые общие данные для отчёта
    // находим первый образец, используемый в вычислениях (хоть Fi, C, хоть E)
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagE) {obrazec_idx_for_common_data = i; break;}
    }
/*
    // выбираем образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к Fi, C
    obrazec_idx_for_sigma3_fic  = obrazec_idx_for_common_data;
    // среди всех образцов, используемых при расчёте Fi, С, выбираем тот, у которого значение sigma3 максимальное
    sigma3_max = -1.0;
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagFIC)
        {
            double sigma3 = ProcessDataForObrazcy[i].Sigma3;
            if (sigma3 > sigma3_max) {obrazec_idx_for_sigma3_fic = i; sigma3_max = sigma3;}
        }
    }
*/
    // выбираем образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к E
    obrazec_idx_for_sigma3_e50  = obrazec_idx_for_common_data;
    // находим первый образец, используемый в вычислениях E (такой, вообще-то, должен быть один)
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagE) {obrazec_idx_for_sigma3_e50 = i; break;}
    }

        switch (ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentSchema.GetValue())
        {
            case TNN_KN_KD::NN : TDataManager :: ReportParams_OLD.ExperimentSchema = "НН"; TDataManager :: ReportParams_OLD.ShowPporeFlag = false; break;
            case TNN_KN_KD::KN : TDataManager :: ReportParams_OLD.ExperimentSchema = "КН"; TDataManager :: ReportParams_OLD.ShowPporeFlag = true ; break;
            case TNN_KN_KD::KD : TDataManager :: ReportParams_OLD.ExperimentSchema = "КД"; TDataManager :: ReportParams_OLD.ShowPporeFlag = false; break;
            default            : TDataManager :: ReportParams_OLD.ExperimentSchema = "  "; TDataManager :: ReportParams_OLD.ShowPporeFlag = false;
        }
        if (argReportPrs3.UseSchemaFullName)
        {
            argReportPrs3.ExperimentCommonParams_E50.Schema = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e50].ExperimentSchema.GetValueStringRusLong ();
        }
        else
        {
            argReportPrs3.ExperimentCommonParams_E50.Schema = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e50].ExperimentSchema.GetValueStringRus ();
        }

        TDataManager :: ReportParams_OLD.ExperimentMode   = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        TDataManager :: ReportParams_OLD.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        TDataManager :: ReportParams_OLD.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
//      TDataManager :: ReportParams_OLD.ConsPressMpa_FiC = ProcessDataForObrazcy[obrazec_idx_for_sigma3_fic ].Sigma3 / 1000.0; // перевод из кПа в МПа
        TDataManager :: ReportParams_OLD.ConsPressMpa_E50 = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e50 ].Sigma3 / 1000.0; // перевод из кПа в МПа
        TDataManager :: ReportParams_OLD.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
/*
        argParamsCommon.ExperimentMode   = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        argParamsCommon.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        argParamsCommon.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
//      argParamsCommon.ConsPressMpa_FiC = ProcessDataForObrazcy[obrazec_idx_for_sigma3_fic ].Sigma3 / 1000.0; // перевод из кПа в МПа
//      argParamsCommon.ConsPressMpa_E50 = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e50 ].Sigma3 / 1000.0; // перевод из кПа в МПа
        argParamsCommon.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
*//*
        argReportPrs3.ExperimentMode_E50   = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        argReportPrs3.ObrazecDiameter_E50  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        argReportPrs3.ObrazecHeight_E50    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
        argReportPrs3.ConsPressMpa_E50     = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e50 ].Sigma3 / 1000.0; // перевод из кПа в МПа
        argReportPrs3.EquipmentName_E50    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
*/
        argReportPrs3.ExperimentCommonParams_E50.Mode             = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        argReportPrs3.ExperimentCommonParams_E50.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        argReportPrs3.ExperimentCommonParams_E50.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
        argReportPrs3.ExperimentCommonParams_E50.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
        argReportPrs3.ExperimentCommonParams_E50.DATE             = ProcessDataForObrazcy[obrazec_idx_for_common_data].DATE;
        argReportPrs3.ConsPressMpa_E50                            = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e50 ].Sigma3 / 1000.0; // перевод из кПа в МПа
        argReportPrs3.ExperimentCommonParams_E50.SoilState        = ProcessDataForObrazcy[obrazec_idx_for_common_data].GruntState;

        // чтобы учесть настройкм вывода графиков в отчётах, устанавливаем настройки и вывзываем перерисовку всего
        Report_Plot_Format.EpsylonDirection_Down = (argReportPrs3.AxisDir_Plot_Epsylon == reppltaxisdirDown);
        Report_Plot_Format.Pressure_Unit_MPa     = ((argReportPrs3.Format_Plot_Pressure.UnitName.toUpper() == "MPA") ||
                                                    (argReportPrs3.Format_Plot_Pressure.UnitName.toUpper() == "МПА")  );
        SlotShowProcessedData ();

        TDataManager :: ReportParams_OLD.PlotE50 = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);
        argReportPrs3.PlotE50                    = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);

        // отображение рассчитанных значений Fi, C, E
/*
        TDataManager :: ReportParams_OLD.Fi  = ProcessData.Fi ;
        TDataManager :: ReportParams_OLD.C   = ProcessData.C  ;
//      TDataManager :: ReportParams_OLD.E50 = ProcessData.Get_Old_E_E50 ();
        TDataManager :: ReportParams_OLD.E50      = ProcessData.Get_E50      ();
        TDataManager :: ReportParams_OLD.Etangent = ProcessData.Get_Etangent ();
        TDataManager :: ReportParams_OLD.Puasson = ProcessData.Puasson;
        TDataManager :: ReportParams_OLD.Dilatan = ProcessData.Dilatan;
*/
//      argReportPrs3.Fi  = ProcessData.Fi ;
//      argReportPrs3.C   = ProcessData.C  ;
//      argReportPrs3.E50 = ProcessData.Get_Old_E_E50 ();
        argReportPrs3.E50      = ProcessData.Get_E50      ();
//      argReportPrs3.Etangent = ProcessData.Get_Etangent ();
//      argReportPrs3.Puasson  = ProcessData.Puasson;
//      argReportPrs3.Dilatan  = ProcessData.Dilatan;

        // Занесение необходимых для отчёта данных по каждому из экспериментов
        // Записываются данные только по тем экспериментам, которые используются
        // в расчётах
        TDataManager :: ReportParams_OLD.ExperimentData.clear ();
//      argReportPrs3.ExperimentData.clear ();
        for (int i=0; i<ProcessDataForObrazcy.count(); i++)
        {
            if (!ProcessDataForObrazcy[i].UsedFlagE) continue;

            TReportExperimentData_Prs3 exp_data;
/*
//          exp_data.Color     = ProcessDataForObrazcy[i].
            exp_data.Sigma3    = ProcessDataForObrazcy[i].Sigma3;
            exp_data.Deviator  = ProcessDataForObrazcy[i].DeviatorMax;
            exp_data.Ppore     = ProcessDataForObrazcy[i].PorePressMax;
            exp_data.UsedInFiC = ProcessDataForObrazcy[i].UsedFlagFIC;
            exp_data.UsedInE50 = ProcessDataForObrazcy[i].UsedFlagE  ;
            exp_data.Color     = ui->tableWidget->item (i, 0)->backgroundColor ();
*/
            exp_data.Color     = ui->tableWidget->item (i, 0)->backgroundColor ();
            exp_data.UsedInFiC = ProcessDataForObrazcy[i].UsedFlagFIC;
            exp_data.UsedInE50 = ProcessDataForObrazcy[i].UsedFlagE  ;

            exp_data.Sigma1    = ProcessDataForObrazcy[i].DestructPoint_Sigma1  ;
            exp_data.Epsylon1  = ProcessDataForObrazcy[i].DestructPoint_Epsylon1;
            exp_data.EpsylonV  = ProcessDataForObrazcy[i].DestructPoint_EpsylonV;
            exp_data.Deviator  = ProcessDataForObrazcy[i].DestructPoint_Deviator;
            exp_data.Ppore     = ProcessDataForObrazcy[i].DestructPoint_Ppore   ;

            exp_data.Sigma3    = ProcessDataForObrazcy[i].Sigma3;

            double h_obr = ProcessDataForObrazcy[i].ObrazecHeight;
            double d_obr = ProcessDataForObrazcy[i].ObrazecDiameter;
            double v_obr = (h_obr > 1.0e-2) ? (3.14159265354 * d_obr * d_obr / 4.0 * h_obr) : 0.0;

            exp_data.DeltaH    = exp_data.Epsylon1 * h_obr;
            exp_data.DeltaV    = exp_data.EpsylonV * v_obr;

            TDataManager :: ReportParams_OLD.ExperimentData.append (exp_data);
            argReportPrs3.ExperimentData_E50 = exp_data;
        }

}
/*------------------------------------------------------------------*/
