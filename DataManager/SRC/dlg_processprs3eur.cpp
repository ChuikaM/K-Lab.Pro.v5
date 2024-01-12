#include "dlg_processprs3eur.h"
//#include "ui_dialogprocessprs3eur.h"
#include "ui_dlg_processprs3eur.h"

#include "math_methods.h"
#include "reportparamsdialog.h"

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL

#define ROUND_INTERVALS 100; // число отрезков, из которых строится круг на графике

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* Вспомогательные типы и функции для поиска пересечения двух       */
/* отрезков прямых. Код взят с:                                     */
/* https://xgm.guru/p/algorithms/segments-crossing-cpp              */
/*------------------------------------------------------------------*/
const double EPS = 1E-9;

struct pt {
    double x, y;

    bool operator< (const pt & p) const {
        return x < p.x-EPS || abs(x-p.x) < EPS && y < p.y - EPS;
    }
};

struct line {
    double a, b, c;

    line() {}
    line (pt p, pt q) {
        a = p.y - q.y;
        b = q.x - p.x;
        c = - a * p.x - b * p.y;
        norm();
    }

    void norm() {
        double z = sqrt (a*a + b*b);
        if (abs(z) > EPS)
            a /= z,  b /= z,  c /= z;
    }

    double dist (pt p) const {
        return a * p.x + b * p.y + c;
    }
};

#define det(a,b,c,d)  (a*d-b*c)

static double max (double a, double b) {return (a>=b) ? a : b;}
static double min (double a, double b) {return (a<=b) ? a : b;}
static void   swap (pt     &a, pt     &b) {pt     tmp = a; a = b; b = tmp;}
static void   swap (double &a, double &b) {double tmp = a; a = b; b = tmp;}

static inline bool betw (double l, double r, double x) {
    return min(l,r) <= x + EPS && x <= max(l,r) + EPS;
}

static inline bool intersect_1d (double a, double b, double c, double d) {
    if (a > b)  swap (a, b);
    if (c > d)  swap (c, d);
    return max (a, c) <= min (b, d) + EPS;
}

static bool intersect (pt a, pt b, pt c, pt d, pt & left, pt & right) {
    if (! intersect_1d (a.x, b.x, c.x, d.x) || ! intersect_1d (a.y, b.y, c.y, d.y))
        return false;
    line m (a, b);
    line n (c, d);
    double zn = det (m.a, m.b, n.a, n.b);
    if (abs (zn) < EPS) {
        if (abs (m.dist (c)) > EPS || abs (n.dist (a)) > EPS)
            return false;
        if (b < a)  swap (a, b);
        if (d < c)  swap (c, d);
        left = max (a, c);
        right = min (b, d);
        return true;
    }
    else {
        left.x = right.x = - det (m.c, m.b, n.c, n.b) / zn;
        left.y = right.y = - det (m.a, m.c, n.a, n.c) / zn;
        return betw (a.x, b.x, left.x)
            && betw (a.y, b.y, left.y)
            && betw (c.x, d.x, left.x)
            && betw (c.y, d.y, left.y);
    }
}


#endif /*__DELETED_FRAGMENT__*/





/*==================================================================*/
/*                методы класса DialogProcessPrs3EUR                */
/*==================================================================*/



/*------------------------------------------------------------------*/
/*                           конструктор                            */
/*------------------------------------------------------------------*/
DialogProcessPrs3EUR :: DialogProcessPrs3EUR (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogProcessPrs3EUR)
{
    ui->setupUi(this);

    setWindowTitle ("Обработка данных эксперимента9");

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
//  GraphCalcESecant      = 0;
//  GraphCalcETangent     = 0;
    GraphCalcE        = 0;
    GraphEMaxSigma1   = 0;
    GraphESigma1_50   = 0;
    GraphEMinSigma1   = 0;
    GraphEEpsylon1_50 = 0;
//  GraphESecant      = 0;
//  GraphETangent     = 0;
    GraphE            = 0;

    GraphCalcEurPoint1 = 0;
    GraphCalcEurPoint2 = 0;

    MainMode = mainmodeView;
    CalcMode = calcmodeNone;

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
/*
    pCurveSigmaEpsylon_0       .clear ();
    pCurveCoulombMohr_0        .clear ();
    pCurveReportCoulombMohr    .clear ();
    pCurveReportDeviatorEpsylon.clear ();
*/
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
    QObject :: connect (ui->pltSigmaEpsylon_2, SIGNAL(mousePress (QMouseEvent*)), this, SLOT(SlotPlotCalcEMouseClick (QMouseEvent*)));
    QObject :: connect (ui->pltSigmaEpsylon_2, SIGNAL(selectionChangedByUser ()), this, SLOT(SlotPlotCalcESelectChanged ()));

//  SetFCE_FC_E (fce_fc_eMODE_FCE);
    SomePrepare ();

    ui->spnEur    ->setEnabled (false);
//  ui->spnPuasson->setEnabled (false);

    ui->btnTest1->setVisible (false);

    // первоначальная установка параметров расчёта E
    CalcModeE = etancalcmodeAUTO;
    CalcEManual_Point1_Epsylon1 = 0.0;
    CalcEManual_Point1_Sigma1   = 0.0;
    CalcEManual_Point2_Epsylon1 = 0.0;
    CalcEManual_Point2_Sigma1   = 0.0;
//  CalcEManual_Point1_EpsylonV = 0.0;
//  CalcEManual_Point2_EpsylonV = 0.0;

//  FlagCalcEtangentCoefB_IsUnknown = true ;
    FlagCalcECoefB_IsUnknown = true ;

    // первоначальное скрытие параметров расчёта E
    HideCalcParamsE ();

    // режим использования нажатия мышки на графике обычный - выбор кривой для расчёта
    MouseClickOnGraphMode = 0;
    // для возможности отмечать мышью точки на графике:
    pGraphTracer = new QCPItemTracer (ui->pltSigmaEpsylon_2);

    // снятие признаков "отображать линии, иллюстрирующие расчёты"
    ui->chkShowCalcLines_E->setChecked (false);

    ui->rbtCalcParamsE_Auto  ->setChecked (true );
    ui->rbtCalcParamsE_Manual->setChecked (false);

    flagIn_on_rbtCalcParamsE_Auto_clicked   = false;
    flagIn_on_rbtCalcParamsE_Manual_clicked = false;

    ui->lblCalcE_unit->setVisible (false);

    CFG_FillUnloadParts_HiRatio = 0.60;
    CFG_FillUnloadParts_LoRatio = 0.35;
    CFG_UnReloadCross_FindStartRatio = 0.20;

    ui->spnCalcParamsE_AutoK1->setValue (CFG_FillUnloadParts_HiRatio);
    ui->spnCalcParamsE_AutoK2->setValue (CFG_FillUnloadParts_LoRatio);

    QObject :: connect (ui->spnCalcParamsE_AutoK1, SIGNAL(editingFinished()), this, SLOT(SlotCalcParamsE_AutoK1 ()));
    QObject :: connect (ui->spnCalcParamsE_AutoK2, SIGNAL(editingFinished()), this, SLOT(SlotCalcParamsE_AutoK2 ()));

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
DialogProcessPrs3EUR :: ~DialogProcessPrs3EUR ()
{
    delete ui;
}

/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SetMainObject (TDataManager *argpMainObject)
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
void DialogProcessPrs3EUR :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SomePrepare ()
{
    ui->lblTitleE      ->setVisible (true );    ui->spnEur    ->setVisible (true );    ui->lblUnitsE      ->setVisible (true );
//  ui->lblTitlePuasson->setVisible (true );    ui->spnPuasson->setVisible (true );    ui->lblUnitsPuasson->setVisible (true );

    ui->grpSigmaEpsylon_3->setVisible (true );

    if (ui->tableWidget->columnCount() > 3)
    {
        ui->tableWidget->setColumnHidden (1, true );
        ui->tableWidget->setColumnHidden (2, false);
    }
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SetProbaDataModel (QAbstractItemModel *pModel)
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

//  UsingForFiC.clear ();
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

//      UsingForFiC.append (false);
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
//void DialogProcessPrs3EUR :: GetProbaDataModel (QAbstractItemModel *pModel)
QAbstractItemModel * DialogProcessPrs3EUR :: GetProbaDataModel ()
{
    return pProbaDataModel;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SetData (TDBTableProcess_Prs3 &argProcessData)
{
    ProcessData = argProcessData;
//  if (ProcessData == 0) return;

    // Если расчёт уже был сделан и для него известны точки начала и завершения
    // линейного участка, то считываем их и находим по ним координаты графика
    // Расчёт k_a, k_b и из них CalcEtangentCoefB по значениям
    // CalcEtangentManual_Point1_Epsylon1,  CalcEtangentManual_Point1_Sigma1
    // CalcEtangentManual_Point2_Epsylon1 и CalcEtangentManual_Point2_Sigma1
    do
    {
        double p1_eps1, p1_sigma1, p2_eps1, p2_sigma1;

        p1_eps1   = argProcessData.Get_EurRangeP1_Epsylon1 ();    if (!TVoidValueWork::HasValue(p1_eps1  )) break;
        p1_sigma1 = argProcessData.Get_EurRangeP1_Sigma1   ();    if (!TVoidValueWork::HasValue(p1_sigma1)) break;
        p2_eps1   = argProcessData.Get_EurRangeP2_Epsylon1 ();    if (!TVoidValueWork::HasValue(p2_eps1  )) break;
        p2_sigma1 = argProcessData.Get_EurRangeP2_Sigma1   ();    if (!TVoidValueWork::HasValue(p2_sigma1)) break;

        CalcEManual_Point1_Epsylon1 = p1_eps1  ;
        CalcEManual_Point1_Sigma1   = p1_sigma1;
        CalcEManual_Point2_Epsylon1 = p2_eps1  ;
        CalcEManual_Point2_Sigma1   = p2_sigma1;

        double dx = (CalcEManual_Point2_Epsylon1 - CalcEManual_Point1_Epsylon1);
        double dy = (CalcEManual_Point2_Sigma1   - CalcEManual_Point1_Sigma1  );

        // если точки не отличаются по координате x (epsylon1), то
        // расчёт невозможен
        if (dx <= 1.0e-5) break;

        double k_a =  dy / dx;
        NewCalcVal_Eur = (k_a) / 1000.0; // значение переводится из кПа в МПа
        double k_b = CalcEManual_Point1_Sigma1   - CalcEManual_Point1_Epsylon1 * k_a;
        CalcECoefB = k_b;
        FlagCalcECoefB_IsUnknown = false;
    }
    while (0);

    // отображение введённых расчётных данных
    SlotShowProcessedData ();

    ShowReportPanel ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: GetData (TDBTableProcess_Prs3 &argProcessData)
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
void DialogProcessPrs3EUR :: SlotShowProcessedData ()
{   /*
VAR: */
    // данные для заполнения графиков диаграмм Кулона-Мора
/*
    QVector <double> sigma;
    QVector <double> tau  ;
    double sigma3;
    double max_sigma1;
//  int r_intervals = 100; // число отрезков, из которых строится круг на графике
*/
    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;

//  double sigma_0    = 0.0, sigma_k    = 0.0, tau_0      = 0.0, tau_k      = 0.0; // границы графика диаграммы Кулона
    double epsylon1_0 = 0.0, epsylon1_k = 0.0, deviator_0 = 0.0, deviator_k = 0.0; // границы графика диаграммы Напряжение-Деформация
    double sigma1_0   = 0.0, sigma1_k   = 0.0; // границы графика диаграммы Напряжение-Деформация для расчёта E

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

//  bool used_flag_fic, used_flag_e;
//  int  count_fic = 0, count_e = 0;

    bool used_flag;
    int  used_count = 0;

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
/*
    Q_UNUSED (sigma)
    Q_UNUSED (tau  )
    Q_UNUSED (sigma3    )
    Q_UNUSED (max_sigma1)
    Q_UNUSED (sigma_0)
    Q_UNUSED (sigma_k)
    Q_UNUSED (tau_0  )
    Q_UNUSED (tau_k  )
    Q_UNUSED (deviator_0)
*/
//  if (ProcessData == 0) return;

    if (Report_Plot_Format.Pressure_Unit_MPa)
    {
        report_pressure_unit_str  = "МПа";
        report_pressure_unit_coef = 0.001;
    }

    // отображение рассчитанных значений
    ui->spnEur->setValue (ProcessData.Eur);

    // первоначально очищаем графики
    ui->pltSigmaEpsylon_0 ->clearGraphs ();
    ui->pltReportDeviatorEpsylon->clearGraphs ();

    ui->pltSigmaEpsylon_0 ->clearPlottables ();
    ui->pltReportDeviatorEpsylon->clearPlottables ();

    // первоначальноe очищение признаков образцов "используется для расчёта E"
    for (int i=0; (i<Obrazcy.count()) && (i<UsingForE.count()); i++) {UsingForE [i] = false;}

    // проход по всем образцам (экспериментам)
    for (int i=0; i<Obrazcy.count(); i++)
    {
        // простановка образцам галочек "использован при расчёте Fi, C и E"
        // простановка образцам галочек "использован при расчёте E"
        used_flag = false;
        int  obrazec_idx = Obrazcy.at(i).ID;

        // проверка, используется ли данный образец при расчёте E
    // !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
//      if (obrazec_idx == ProcessData.USED_EXP_ID_EUR) used_flag = true;
        if (obrazec_idx == ProcessData.USED_EXP_EUR.ExpID) used_flag = true;
        // заполнение признака использования данного образца в расчёте E
        ProcessDataForObrazcy[i].UsedFlagE = used_flag;
        // Отображения на чекбоксе признака использования в расчёте E
        QWidget *e_item = ui->tableWidget->cellWidget (i, 2);
        if (!e_item) continue;
        QLabel *e_label = qobject_cast <QLabel*> (e_item->layout()->itemAt(0)->widget());
        if (!e_label) continue;
        e_label->setText (used_flag ? "YES" : " - ");
        e_label->setPixmap (used_flag ? QPixmap(":/PICS/Ok_2.png").scaled(QSize(25,25)) : QPixmap(":/PICS/void_02_m.png").scaled(QSize(25,25)));
/*
        if ((!used_flag_fic) && (!used_flag_e)) continue;

        if (used_flag_fic) count_fic ++;
*/
        if ((!used_flag)) continue;

        // масштабирование данных графиков, попадающих в отчёт в соответствии c имеющимися настройками
        gr_scaled_data_sigma1  .clear ();
        gr_scaled_data_deviator.clear ();
        for (int j=0; j<ProcessDataForObrazcy.at(i).Deviator             .count(); j++) gr_scaled_data_deviator.append (ProcessDataForObrazcy.at(i).Deviator             [j] * report_pressure_unit_coef);
        for (int j=0; j<ProcessDataForObrazcy.at(i).Sigma1               .count(); j++) gr_scaled_data_sigma1  .append (ProcessDataForObrazcy.at(i).Sigma1               [j] * report_pressure_unit_coef);

        // рассчитываем данные для диаграммы Напряжение/Деформация и модуля деформации
        if (used_flag)
        {
            do
            {
            if (ProcessData.Eur <= 1.e-6) {break;} // если значение E недопустимо, то принимаем, что оно не было рассчитано

//          double k_e = ProcessData.Get_Old_E_E50 () * 1000.0; // коэфифциент E, пересчитанный из МПа в кПа
            double k_e = ProcessData.Eur * 1000.0; // коэфифциент E, пересчитанный из МПа в кПа

            // невозможно отобразить график касательной если неизвестен доп. параметр - смещение прямой
//          if (FlagCalcEtangentCoefB_IsUnknown) break;
            if (FlagCalcECoefB_IsUnknown) break;

            for_gr_e_sigma1_min   = ProcessDataForObrazcy.at(i).Sigma1CTC  ;
            for_gr_e_epsylon1_min = ProcessDataForObrazcy.at(i).Epsylon1CTC;

            for_gr_e_sigma1_max   = ProcessDataForObrazcy.at(i).Sigma1Max  ;
            for_gr_e_epsylon1_max = (for_gr_e_sigma1_max - for_gr_e_sigma1_min) / k_e + for_gr_e_epsylon1_min;

            for_gr_e_sigma1_50   = (for_gr_e_sigma1_max  + for_gr_e_sigma1_min) / 2.0;
            for_gr_e_epsylon1_50 = (for_gr_e_sigma1_50   - for_gr_e_sigma1_min) / k_e + for_gr_e_epsylon1_min;

            used_count = 1;
            }
            while (false);
        }
/*
        // создание графиков диаграмм
        if (used_flag)
        {
            gr_epsylon1_sigma1 = ui->pltSigmaEpsylon_0->addGraph ();
            gr_epsylon1_sigma1->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Sigma1);
        }
        if (true)
        {
            gr_rep_epsylon1_deviator = ui->pltReportDeviatorEpsylon->addGraph ();
            gr_rep_epsylon1_deviator->setData (ProcessDataForObrazcy.at(i).Epsylon1, ProcessDataForObrazcy.at(i).Deviator);
        }
*/
        // создание графиков диаграмм
        if (used_flag)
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
        if (used_flag)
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
        if (used_flag)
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
/*
        if (used_flag_e   && (gr_epsylon1_sigma1       != 0)) gr_epsylon1_sigma1      ->setPen (pen);
        if (used_flag_fic && (gr_coulomb_mohr          != 0)) gr_coulomb_mohr         ->setPen (pen);
        if (true          && (gr_rep_epsylon1_deviator != 0)) gr_rep_epsylon1_deviator->setPen (pen);
        if (used_flag_fic && (gr_rep_coulomb_mohr      != 0)) gr_rep_coulomb_mohr     ->setPen (pen);
*/
        if (used_flag     && (p_curve_epsylon1_sigma1       != 0)) p_curve_epsylon1_sigma1      ->setPen (pen);
        if (true          && (p_curve_rep_epsylon1_deviator != 0)) p_curve_rep_epsylon1_deviator->setPen (pen);

//      if (UsingForFiC.count() < (i-1)) UsingForFiC.append (used_flag_fic);
//      else                             UsingForFiC[i] = used_flag_fic;
        if (UsingForE.count() < (i-1)) UsingForE.append (used_flag);
        else                           UsingForE [i] = used_flag;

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
    if (used_count >= 1)
    {
#ifdef __DELETED_FRAGMENT__
        // если при нахождении модуля упругости рассчитывалась величина E50
        if (ProcessData.Get_Old_E_E50 () >= 0.0)
        {
            // нахождение координат для отрисовки секущей и вспомогательных линий на графике

            // горизонтальная линия, показывающая максимальное значение sigma1
            QVector <double> max_sigma1_x(2), max_sigma1_y(2);
            max_sigma1_x[0] = ui->pltSigmaEpsylon_0->xAxis->range ().lower;
            max_sigma1_x[1] = ui->pltSigmaEpsylon_0->xAxis->range ().upper / 1.5;
            max_sigma1_y[0] = for_gr_e_sigma1_max;
            max_sigma1_y[1] = max_sigma1_y[0];
            if (GraphEMaxSigma1) ui->pltSigmaEpsylon_0->removeGraph (GraphEMaxSigma1);
            GraphEMaxSigma1 = ui->pltSigmaEpsylon_0->addGraph ();
            GraphEMaxSigma1->setData (max_sigma1_x, max_sigma1_y);
            GraphEMaxSigma1->setPen (QColor(Qt::darkGray));

            // горизонтальная линия, показывающая значение sigma1_50 (половину максимального)
            QVector <double> sigma1_50_x(2), sigma1_50_y(2);
            sigma1_50_x[0] = ui->pltSigmaEpsylon_0->xAxis->range ().lower;
            sigma1_50_x[1] = for_gr_e_epsylon1_50;
            sigma1_50_y[0] = for_gr_e_sigma1_50  ;
            sigma1_50_y[1] = sigma1_50_y[0];
            if (GraphESigma1_50) ui->pltSigmaEpsylon_0->removeGraph (GraphESigma1_50);
            GraphESigma1_50 = ui->pltSigmaEpsylon_0->addGraph ();
            GraphESigma1_50->setData (sigma1_50_x, sigma1_50_y);
            GraphESigma1_50->setPen (QColor(Qt::darkGray));

            // горизонтальная линия, показывающая минимальное значение sigma1
            QVector <double> min_sigma1_x(2), min_sigma1_y(2);
            min_sigma1_x[0] = ui->pltSigmaEpsylon_0->xAxis->range ().lower;
            min_sigma1_x[1] = ui->pltSigmaEpsylon_0->xAxis->range ().upper / 1.5;
            min_sigma1_y[0] = for_gr_e_sigma1_min;
            min_sigma1_y[1] = min_sigma1_y[0];
            if (GraphEMinSigma1) ui->pltSigmaEpsylon_0->removeGraph (GraphEMinSigma1);
            GraphEMinSigma1 = ui->pltSigmaEpsylon_0->addGraph ();
            GraphEMinSigma1->setData (min_sigma1_x, min_sigma1_y);
            GraphEMinSigma1->setPen (QColor(Qt::darkGray));

            // вертикальная линия от горизонтальной оси к точке sigma1_50
            QVector <double> epsylon1_50_x(2), epsylon1_50_y(2);
            epsylon1_50_x[0] = for_gr_e_epsylon1_50;
            epsylon1_50_x[1] = epsylon1_50_x[0];
            epsylon1_50_y[0] = for_gr_e_sigma1_50;
            epsylon1_50_y[1] = ui->pltSigmaEpsylon_0->yAxis->range ().lower;
            if (GraphEEpsylon1_50) ui->pltSigmaEpsylon_0->removeGraph (GraphEEpsylon1_50);
            GraphEEpsylon1_50 = ui->pltSigmaEpsylon_0->addGraph ();
            GraphEEpsylon1_50->setData (epsylon1_50_x, epsylon1_50_y);
            GraphEEpsylon1_50->setPen (QColor(Qt::darkGray));

            // секущая линия
            QVector <double> secant_x(3), secant_y(3);
            secant_x[0] = for_gr_e_epsylon1_min;
            secant_x[1] = for_gr_e_epsylon1_50 ;    secant_x[2] = for_gr_e_epsylon1_max;
            secant_y[0] = for_gr_e_sigma1_min;
            secant_y[1] = for_gr_e_sigma1_50 ;    secant_y[2] = for_gr_e_sigma1_max;
            if (GraphESecant   ) ui->pltSigmaEpsylon_0->removeGraph (GraphESecant   );
            GraphESecant    = ui->pltSigmaEpsylon_0->addGraph ();
            GraphESecant   ->setData (secant_x, secant_y);
            GraphESecant   ->setPen (QColor(Qt::darkBlue));

            ui->pltSigmaEpsylon_0->replot ();
        }
        // если при нахождении модуля упругости рассчитывалась величина Etangent
        else
#endif /*__DELETED_FRAGMENT__*/
        {
//          double k_a = -ProcessData.Eur * 1000.0;
            double k_a = ProcessData.Eur * 1000.0 * report_pressure_unit_coef;
            double k_b = 0.0;
//          if (!FlagCalcEtangentCoefB_IsUnknown) k_b = CalcEtangentCoefB;
            if (!FlagCalcECoefB_IsUnknown) k_b = CalcECoefB * report_pressure_unit_coef;
            double epsylon_min = ui->pltSigmaEpsylon_0->xAxis->range ().lower;
            double epsylon_max = ui->pltSigmaEpsylon_0->xAxis->range ().upper / 1.5;
            if (Report_Plot_Format.EpsylonDirection_Down)
            {
                epsylon_min = ui->pltSigmaEpsylon_0->yAxis->range ().lower;
                epsylon_max = ui->pltSigmaEpsylon_0->yAxis->range ().upper / 1.5;
            }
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
            if (GraphE) ui->pltSigmaEpsylon_0->removeGraph (GraphE);
//          GraphE = ui->pltSigmaEpsylon_0->addGraph ();
//          GraphE->setData (e_x, e_y);
            if (!Report_Plot_Format.EpsylonDirection_Down)
            {
                GraphE   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis, ui->pltSigmaEpsylon_0->yAxis);
                GraphE  ->setData (e_x, e_y);
            }
            else
            {
                GraphE   = ui->pltSigmaEpsylon_0->addGraph (ui->pltSigmaEpsylon_0->xAxis2, ui->pltSigmaEpsylon_0->yAxis);
                GraphE  ->setData (e_y, e_x);
            }
            GraphE->setPen (QColor(Qt::darkRed));

            ui->pltSigmaEpsylon_0->replot ();
        }

    }

    ui->pltSigmaEpsylon_2->setInteractions (QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
}
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/*    реакция на выбор пользователем экспериментов для отрисовки    */
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SlotSelectionChanged ()
{
    SlotRepaintAndRecalc ();
}
/*------------------------------------------------------------------*/
/*    метод для перерасчёта значений и отображения построений на    */
/*    графиках расчётов                                             */
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SlotRepaintAndRecalc ()
{   /*
VAR: */
/*
    // данные для заполнения графиков диаграмм Кулона-Мора
    QVector <double> sigma;
    QVector <double> tau  ;
    double sigma3;
    double max_sigma1;
    int r_intervals = 100; // число отрезков, из которых строится круг на графике
*/
    // данные для заполнения графиков диаграмм Напряжение-Деформация
    QVector <double> epsylon1;
    QVector <double> deviator;
    double           max_epsylon1;
    double           max_deviator;
    QVector <double> sigma1;

    // признаки выделения образцов для отображения на графиках
    QList <bool> obrazcy_using;

//  double sigma_0    = 0.0, sigma_k    = 0.0, tau_0      = 0.0, tau_k      = 0.0; // границы графика диаграммы Кулона
    double epsylon1_0 = 0.0, epsylon1_k = 0.0, deviator_0 = 0.0, deviator_k = 0.0; // границы графика диаграммы Напряжение-Деформация
    double sigma1_0   = 0.0, sigma1_k   = 0.0; // границы графика диаграммы Напряжение-Деформация для расчёта E

    QVector <double> x_void(1), y_void(1); x_void[0] = 0.0; y_void[0] = 0.0;

BEGIN:
/*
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
*/
    // первоначально очищаем графики
    ui->pltSigmaEpsylon  ->clearGraphs ();
    ui->pltSigmaEpsylon_2->clearGraphs ();
    ui->pltSigmaEpsylon  ->clearPlottables ();
    ui->pltSigmaEpsylon_2->clearPlottables ();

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

        double x_begin  = ProcessDataForObrazcy.at(i).Sigma3;
        double diameter = (ProcessDataForObrazcy.at(i).Sigma1Max - x_begin);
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
        if (ProcessDataForObrazcy[i].ExperimentSchema.GetValue () == TNN_KN_KD::KN)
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
#ifdef __DELETED_FRAGMENT__
void DialogProcessPrs3EUR :: SlotSetRangeCoulombMohr_2 ()
{
    double sigma_0 = 0.0, sigma_k = 0.0;
    double tau_0   = 0.0, tau_k   = 0.0;
/*
    sigma_0 = ui->pltCoulombMohr_2->xAxis->range().lower;
    sigma_k = ui->pltCoulombMohr_2->xAxis->range().upper;
    tau_0   = ui->pltCoulombMohr_2->yAxis->range().lower;
    tau_k   = ui->pltCoulombMohr_2->yAxis->range().upper;
*/
    // признаки выделения образцов для отображения на графиках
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

    // нахождение расчётных границ (проход по
    // всем используемым графикам и нахождение
    // их максимальных значений
    for (int i=0; i<Obrazcy.count(); i++)
    {
        bool used_flag = obrazcy_using[i];
        if (!used_flag) continue;

        double x_begin  = ProcessDataForObrazcy.at(i).Sigma3;
        double diameter = (ProcessDataForObrazcy.at(i).Sigma1Max - x_begin);
        if ((x_begin + diameter) > sigma_k) sigma_k = x_begin + diameter;
        if ((diameter / 2      ) > tau_k  ) tau_k   = diameter / 2      ;
    }
    // коррекция границ в соответствии с актуальным размером
    // графика на экране, с тем, чтобы размеры единиц по вертикали и
    // по горизонтали совпадали и круги Кулона-Мора выглядели
    // именно кругами, а не эллипсами
    int size_horizontal = ui->pltCoulombMohr_2->width    ();
    int size_vertical   = ui->pltCoulombMohr_2->height   ();
    double k_tau_sigma = (double) size_vertical / (double) size_horizontal;
    if      (tau_k   < (sigma_k * k_tau_sigma)) tau_k   = sigma_k * k_tau_sigma;
    else if (sigma_k < (tau_k   / k_tau_sigma)) sigma_k = tau_k   / k_tau_sigma;

    ui->pltCoulombMohr_2->xAxis->setRange (sigma_0, (sigma_k*1.5));
    ui->pltCoulombMohr_2->yAxis->setRange (tau_0  , (tau_k  *1.5));
//  ui->pltCoulombMohr_2->replot ();
}
#endif /*__DELETED_FRAGMENT__*/

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SlotSetRangeCoulombMohr_0 () {return;}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SlotSetRangeReportCoulombMohr () {return;}

#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SetModeNew ()
{
    MainMode = mainmodeNew ;
    ui->lblMainTitle->setText ("Обработка данных экспериментов трёхосного сжатия: Eur");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SetModeEdit ()
{
    MainMode = mainmodeEdit;
    ui->lblMainTitle->setText ("Обработка данных экспериментов трёхосного сжатия: Eur");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SetModeView ()
{
    MainMode = mainmodeView;
    ui->lblMainTitle->setText ("Просмотр результатов обработки данных экспериментов трёхосного сжатия: Eur");
    MainButtonsShow ();
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: MainButtonsShow ()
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
void DialogProcessPrs3EUR :: MainButtonsHide ()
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
void DialogProcessPrs3EUR :: SlotApply ()
{
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SetCalcModeNone ()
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
void DialogProcessPrs3EUR :: SetCalcModeE ()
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
void DialogProcessPrs3EUR :: SetCalcModeFIC ()
{
#ifdef __DELETED_FRAGMENT__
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
#endif /*__DELETED_FRAGMENT__*/
}

void DialogProcessPrs3EUR :: CalcButtonsSetVisible ()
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
        ui->btnCalcEOk       ->setVisible (false);
        ui->btnCalcECancel   ->setVisible (false);
        ui->btnCalcEClose    ->setVisible (false);
        // показываем кнопки перехода к расчётам Fi, C и E
//      ui->btnDiagramm3 ->setVisible (main_editable);
//      ui->btnDiagramm4 ->setVisible (main_editable);
        ui->btnDiagramm3 ->setVisible (true );
    }
    else if (CalcMode == calcmodeE)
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
    }
}
/*------------------------------------------------------------------*/

void DialogProcessPrs3EUR :: on_btnDiagramm1_clicked ()
{
    CalcMode = calcmodeNone;
    ui->stkDiagramms->setCurrentIndex (0);
}

void DialogProcessPrs3EUR :: on_btnDiagramm2_clicked ()
{
    CalcMode = calcmodeNone;
    ui->stkDiagramms->setCurrentIndex (1);
}

void DialogProcessPrs3EUR :: on_btnDiagramm3_clicked ()
{
    SetCalcModeE ();
}

void DialogProcessPrs3EUR :: on_btnDiagramm4_clicked ()
{
    SetCalcModeFIC ();
}

void DialogProcessPrs3EUR :: on_btnDiagramm0_clicked()
{
    SetCalcModeNone ();
}

/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: on_btnCalcEOk_clicked ()
{
    // первоначальный сброс в структуре расчёта всех данных,
    // касающихся E
/*
    ProcessData.E50 = 0.0;
    ProcessData.Calculated_E50 = false;
*/
//  TVoidValueWork :: SetNoValue (ProcessData.Fi );
//  TVoidValueWork :: SetNoValue (ProcessData.C  );
//  TVoidValueWork :: SetNoValue (ProcessData.Old_E50);
//  ProcessData.USED_EXP_ID_OLD_E_E50 = -1;
/*
    double nothing;
    TVoidValueWork :: SetNoValue (nothing);
    double old_e_e50 = nothing;

    // выбор сохраняемого значения E/E50

//  if (ui->rbtCalcE50->isChecked()) old_e_e50 = (NewCalcVal_E50      );
//  else                             old_e_e50 = (-NewCalcVal_Etangent);
    old_e_e50 = (-NewCalcVal_Etangent);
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
//          ProcessData.Set_Old_E_E50 (old_e_e50, obr_idx);
//          ProcessData.Set_Etangent (NewCalcVal_Etangent);
//          ProcessData.USED_EXP_ID_ETANGENT = obr_idx;
            ProcessData.Eur = NewCalcVal_Eur;
            ProcessData.USED_EXP_EUR.ExpID = obr_idx;

            // Запоминаются также точки начала и завершения линейного участка,
            // которые впоследствии могут потребоваться, например, для отчёта
            ProcessData.Set_EurRangeP1 (CalcEManual_Point1_Sigma1, CalcEManual_Point1_Epsylon1);
            ProcessData.Set_EurRangeP2 (CalcEManual_Point2_Sigma1, CalcEManual_Point2_Epsylon1);
        }
    }
/*
    // Запись значения коэффициента Пуаccона
    ProcessData.Puasson = NewCalcVal_Puasson;
    ProcessData.USED_EXP_ID_PUASSON = ProcessData.USED_EXP_ID_ETANGENT;
*/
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

void DialogProcessPrs3EUR :: on_btnCalcECancel_clicked ()
{
    SetCalcModeNone ();
}
void DialogProcessPrs3EUR :: on_btnCalcEClose_clicked ()
{
    SetCalcModeNone ();
}
/*------------------------------------------------------------------*/
/* http://www.cyberforum.ru/cpp-builder/thread1379987.html          */
/*------------------------------------------------------------------*/
QColor DialogProcessPrs3EUR :: ContrastTextColor (const QColor &BackgroundColor)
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
QColor DialogProcessPrs3EUR :: AutoColorForTrend ()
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
bool DialogProcessPrs3EUR :: GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec)
{
    pObrazec->Epsylon1.clear ();
    pObrazec->EpsylonV.clear ();
    pObrazec->Deviator.clear ();
    pObrazec->Sigma1  .clear ();

    pObrazec->Epsylon1Max = 0.0;
    pObrazec->EpsylonVMax = 0.0;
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
    double max_deviator = 0.0;
    double max_sigma1   = 0.0;
    double max_pore_press = -1.0;
    double min_pore_press = -1.0;

    double max_shear_press = 0.0;

    Q_UNUSED (max_shear_press);

    for (int i=0; i<p_data->count(); i++)
    {
        double curr_val_epsylon1 = p_data->at(i).Epsylon1    ;
        double curr_val_epsylonv = p_data->at(i).EpsylonV    ;
        double curr_val_deviator = p_data->at(i).Deviator_kPa;
        double curr_val_sigma1   = p_data->at(i).VerticalPress_kPa;
        double curr_val_pore_press = p_data->at(i).PorePress_kPa;

        pObrazec->Epsylon1.append (curr_val_epsylon1);
        pObrazec->EpsylonV.append (curr_val_epsylonv);
        pObrazec->Deviator.append (curr_val_deviator);
        pObrazec->Sigma1  .append (curr_val_sigma1  );

        // !!!ATT!!! возможно, эти строки нужно будет также перенести под условие CTC
        if (curr_val_epsylon1 > max_epsilon1) max_epsilon1 = curr_val_epsylon1;
        if (curr_val_epsylonv > max_epsilonv) max_epsilonv = curr_val_epsylonv;
        if (curr_val_deviator > max_deviator) max_deviator = curr_val_deviator;
        if (curr_val_sigma1   > max_sigma1  ) max_sigma1   = curr_val_sigma1  ;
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
                pObrazec->EpsylonVCTC = curr_val_epsylonv;
                pObrazec->DeviatorCTC = curr_val_deviator;
                pObrazec->Sigma1CTC   = curr_val_sigma1  ;
            }
        }
    }
    pObrazec->Epsylon1Max = max_epsilon1;
    pObrazec->EpsylonVMax = max_epsilonv;
    pObrazec->DeviatorMax = max_deviator;
    pObrazec->Sigma1Max   = max_sigma1  ;

    pObrazec->PorePressMax = max_pore_press;
    pObrazec->PorePressMin = min_pore_press;

//  pObrazec->Epsylon1_50 = pObrazec->Epsylon1CTC + (pObrazec->Epsylon1Max - pObrazec->Epsylon1CTC) / 2.0;
    pObrazec->Deviator_50 = pObrazec->DeviatorCTC + (pObrazec->DeviatorMax - pObrazec->DeviatorCTC) / 2.0;
    pObrazec->Sigma1_50   = pObrazec->Sigma1CTC   + (pObrazec->Sigma1Max   - pObrazec->Sigma1CTC  ) / 2.0;

    return true ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
bool DialogProcessPrs3EUR :: GetPointsForExperiment (int obrazcy_list_idx, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1,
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
void DialogProcessPrs3EUR :: SlotOnTableClicked (int Row, int Column)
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
// !!!ATT!!! переделать сохранение цвета для Eur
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
void DialogProcessPrs3EUR :: SlotPlotCalcEMouseClick (QMouseEvent *Event)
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
//  QList <QCPAbstractPlottable *> sel_graphs = ui->pltSigmaEpsylon_2->selectedPlottables ();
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
        CalcEManual_Point1_Epsylon1 = coord_xg;
        CalcEManual_Point1_Sigma1   = coord_yg;
    }
    else if (MouseClickOnGraphMode == 2)
    {
        CalcEManual_Point2_Epsylon1 = coord_xg;
        CalcEManual_Point2_Sigma1   = coord_yg;
    }

#ifdef __DELETED_FRAGMENT__
    // расчёт значений EpsylonV для выбранных точек
    int sel_idx = GparhsForCalcE[SelectedGraphForCalcE].ObrazecIdxInList;
    if (sel_idx <  0                            ) return;
    if (sel_idx >= ProcessDataForObrazcy.count()) return;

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
#endif /*__DELETED_FRAGMENT__*/

    ui->lblCalcEur->setText (QString("расчёт"));
    CalcEur ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SlotPlotCalcESelectChanged ()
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
//  FlagCalcEtangentCoefB_IsUnknown = true ;
    FlagCalcECoefB_IsUnknown = true ;

    // перерисовка графиков
//  SlotRepaintAndRecalc ();
    ui->lblCalcEur->setText (QString("расчёт"));
    CalcEur ();
}
/*------------------------------------------------------------------*/
/*   расчёт значения E (E касательного)                             */
/*------------------------------------------------------------------*/
bool DialogProcessPrs3EUR :: CalcEur ()
{
    bool result = false;
    double k_a, k_b;
    TMathMethods math_methods;

    if ((SelectedGraphForCalcE < 0) || (SelectedGraphForCalcE >= GparhsForCalcE.count()))
    {
        return false;
    }

    int sel_idx = GparhsForCalcE[SelectedGraphForCalcE].ObrazecIdxInList;
    if (sel_idx <  0                            ) return false;
    if (sel_idx >= ProcessDataForObrazcy.count()) return false;

    // сброс результата перед началом расчёта
    NewCalcVal_Eur = -1.0;

    // ----- расчёт Eur в автоматическом режиме ----- //
    if (CalcModeE == etancalcmodeAUTO)
    {

        int n = ProcessDataForObrazcy[sel_idx].Epsylon1.count ();
        if (ProcessDataForObrazcy[sel_idx].Sigma1  .count () < n) n = ProcessDataForObrazcy[sel_idx].Sigma1  .count ();
//      if (ProcessDataForObrazcy[sel_idx].EpsylonV.count () < n) n = ProcessDataForObrazcy[sel_idx].EpsylonV.count ();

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
            CalcEManual_Point1_Epsylon1 = ProcessDataForObrazcy[sel_idx].Epsylon1 [line_point_idx_first];
            CalcEManual_Point1_Sigma1   = ProcessDataForObrazcy[sel_idx].Sigma1   [line_point_idx_first];
        }
/*
// !!!ATT!!! Временный вариант - проведение прямой через точку начала разгрузки
        if (UnloadParts.count() > 0)
        {
            line_point_idx_second = UnloadParts[0].BeginPoint;
            CalcEManual_Point2_Epsylon1 = ProcessDataForObrazcy[sel_idx].Epsylon1 [line_point_idx_second];
            CalcEManual_Point2_Sigma1   = ProcessDataForObrazcy[sel_idx].Sigma1   [line_point_idx_second];
        }
*/
        // Начиная от точки завершения разгрузки ищем точку пересечения линии
        // повторного нагружения с линией разгрузки
        bool tmp_result = false;
        int cross_point_idx = -1;
        tmp_result = FindUnloadAndReloadCross (sel_idx, cross_point_idx);
        if (!tmp_result || (cross_point_idx < 0)) return false;
        CalcEManual_Point2_Epsylon1 = ProcessDataForObrazcy[sel_idx].Epsylon1 [cross_point_idx];
        CalcEManual_Point2_Sigma1   = ProcessDataForObrazcy[sel_idx].Sigma1   [cross_point_idx];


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
            point_over_sigma  = ProcessDataForObrazcy[sel_idx].Sigma1   [point_over_idx ];
            point_under_sigma = ProcessDataForObrazcy[sel_idx].Sigma1   [point_under_idx];
        }
        while (0);
#endif /*__DELETED_FRAGMENT__*/
    }

    // ----- расчёт E в ручном режиме ----- //
    else if (CalcModeE == etancalcmodeMANUAL)
    {
        // если 2-ая точка левее 1-ой, то меняем их местами
        if (CalcEManual_Point2_Epsylon1 <= CalcEManual_Point1_Epsylon1)
        {
            double tmp1_x, tmp1_y;
            tmp1_x = CalcEManual_Point1_Epsylon1;
            tmp1_y = CalcEManual_Point1_Sigma1  ;
            CalcEManual_Point1_Epsylon1 = CalcEManual_Point2_Epsylon1;
            CalcEManual_Point1_Sigma1   = CalcEManual_Point2_Sigma1  ;
            CalcEManual_Point2_Epsylon1 = tmp1_x;
            CalcEManual_Point2_Sigma1   = tmp1_y;
        }

    }

    double dx = (CalcEManual_Point2_Epsylon1 - CalcEManual_Point1_Epsylon1);
    double dy = (CalcEManual_Point2_Sigma1   - CalcEManual_Point1_Sigma1  );

    // если точки не отличаются по координате x (epsylon1), то
    // расчёт невозможен
    if (dx <= 1.0e-5)
    {
        result = false;
    }
    else
    {
        k_a =  dy / dx;
        NewCalcVal_Eur = (k_a) / 1000.0; // значение переводится из кПа в МПа
        k_b = CalcEManual_Point1_Sigma1   - CalcEManual_Point1_Epsylon1 * k_a;
        CalcECoefB = k_b;
        FlagCalcECoefB_IsUnknown = false;

        result = true ;
    }

    // отрисовка/скрытие линий построений для расчётов на графике

    if (ui->chkShowCalcLines_E->isChecked ())
    {
        // если стоит галочка "отображать построения для расчёта E", то
        // находим координаты и отрисовываем касательную линию

        double epsylon_min = ui->pltSigmaEpsylon_2->xAxis->range ().lower;
        double epsylon_max = ui->pltSigmaEpsylon_2->xAxis->range ().upper / 1.5;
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
        if (GraphCalcE) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcE);
        GraphCalcE = ui->pltSigmaEpsylon_2->addGraph ();
        GraphCalcE->setData (e_x, e_y);
        GraphCalcE->setPen (QColor(Qt::darkRed));

        ui->pltSigmaEpsylon_2->replot ();

        // отрисовка точки начала линейного участка
        QVector <double> e_ur_point1_x;
        QVector <double> e_ur_point1_y;
        e_ur_point1_x.append (CalcEManual_Point1_Epsylon1);
        e_ur_point1_y.append (0.0                        );
        e_ur_point1_x.append (CalcEManual_Point1_Epsylon1);
        e_ur_point1_y.append (CalcEManual_Point1_Sigma1  );
        if (GraphCalcEurPoint1) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEurPoint1);
        GraphCalcEurPoint1 = ui->pltSigmaEpsylon_2->addGraph ();
        GraphCalcEurPoint1->setData (e_ur_point1_x, e_ur_point1_y);
        GraphCalcEurPoint1->setPen (QColor(Qt::lightGray));
        // отрисовка точки завершения линейного участка
        QVector <double> e_ur_point2_x;
        QVector <double> e_ur_point2_y;
        e_ur_point2_x.append (CalcEManual_Point2_Epsylon1);
        e_ur_point2_y.append (0.0                        );
        e_ur_point2_x.append (CalcEManual_Point2_Epsylon1);
        e_ur_point2_y.append (CalcEManual_Point2_Sigma1  );
        if (GraphCalcEurPoint2) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEurPoint2);
        GraphCalcEurPoint2 = ui->pltSigmaEpsylon_2->addGraph ();
        GraphCalcEurPoint2->setData (e_ur_point2_x, e_ur_point2_y);
        GraphCalcEurPoint2->setPen (QColor(Qt::lightGray));

        ui->pltSigmaEpsylon_2->replot ();
    }
    else
    {
        // если галочка "отобразить построения для расчёта E" снята, то
        // график касательной убирается

        if (GraphCalcE) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcE);
        GraphCalcE = 0;
        if (GraphCalcEurPoint1) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEurPoint1);
        if (GraphCalcEurPoint2) ui->pltSigmaEpsylon_2->removeGraph (GraphCalcEurPoint2);
        GraphCalcEurPoint1 = 0;
        GraphCalcEurPoint2 = 0;

        ui->pltSigmaEpsylon_2->replot ();
    }

    // отрисовка значений точек 1 и 2 для ручного расчёта E
    ui->lblCalcParamsE_Point1_x->setText (QString::number (CalcEManual_Point1_Epsylon1));
    ui->lblCalcParamsE_Point1_y->setText (QString::number (CalcEManual_Point1_Sigma1  ));
    ui->lblCalcParamsE_Point2_x->setText (QString::number (CalcEManual_Point2_Epsylon1));
    ui->lblCalcParamsE_Point2_y->setText (QString::number (CalcEManual_Point2_Sigma1  ));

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
        ui->lblCalcEur->setText (QString::number(NewCalcVal_Eur));
    }
    else
    {
//      ui->lblCalcEtangent->setText (QString("???"));
//      ui->lblCalcPuasson ->setText (QString("???"));
        ui->lblCalcEur->setText (QString("???"));
    }

    return result;
}

/*------------------------------------------------------------------*/
// Нахождение всех участков разгрузки в данных эксперимента трёхосного сжатия
void DialogProcessPrs3EUR :: FillUnloadParts (int obrazec_idx)
{
    // первоначальная очистка списка участков разгружения
    UnloadParts.clear ();

    // проверки на то, что данные эксперимента не пустые
    const int minimal_data_points_count = 10;
    int i_max = ProcessDataForObrazcy[obrazec_idx].Sigma1.count();
    if (ProcessDataForObrazcy[obrazec_idx].Epsylon1.count() < i_max) i_max = ProcessDataForObrazcy[obrazec_idx].Epsylon1.count();
    if (i_max < minimal_data_points_count) return;

    // поиск точки максимального и минимального значений sigma1,
    // а также диапазона разброса их значений
    double val_max = -1.0e18, val_min = 1.0e18;
    double d_val = 0.0;
    for (int i=0; i<i_max; i++)
    {
        double val = ProcessDataForObrazcy[obrazec_idx].Sigma1[i];
        if (val > val_max) val_max = val;
        if (val < val_min) val_min = val;
    }
    d_val = val_max - val_min;

    // установка значений верхней и нижней границ, по которым определяются
    // участки разгрузки/повторного нагружения
/*  const double hi_border_ratio = 0.75;
    const double lo_border_ratio = 0.25;
*/  const double hi_border_ratio = CFG_FillUnloadParts_HiRatio;
    const double lo_border_ratio = CFG_FillUnloadParts_LoRatio;
    double val_hi , val_lo ;
    val_hi = val_min + d_val * hi_border_ratio;
    val_lo = val_min + d_val * lo_border_ratio;

    // цикл определения участков разгрузки и занесения их в список
    // первоначально точкой начала поиска делаем 1-ую точку данных
    // первоначально состоянием алгоритма делаем "поиск точки
    // достаточно большого нагружения (верхней границы)"

    enum find_state_tag
    {
        fsBASE_POINT   = 0,
        fsUNLOAD_BEGIN = 1,
        fsUNLOAD_END   = 2,
        fsStub = -1
    }
    find_state = fsBASE_POINT;

    int    curr_unload_begin_idx = -1;
    int    curr_unload_end_idx   = -1;
    double curr_unload_begin     = -1.0e18;
    double curr_unload_end       =  1.0e18;

    for (int i=0; i<i_max; i++)
    {

        double val = ProcessDataForObrazcy[obrazec_idx].Sigma1[i];

        if (0);

        // если сейчас идёт поиск точки достаточно большого нагружения,
        // то идём от текущей точки начала поиска вперёд пока не
        // встретим точку, достигающую верхней границы.
        // Если такая точка достигнута, то запоминаем её как временную
        // точку начала текущего участка разгрузки.
        // Переходим к состоянию поиска начала разгрузки
        else if (find_state == fsBASE_POINT)
        {
            if (val >= val_hi)
            {
                curr_unload_begin_idx = i;
                curr_unload_begin     = val;
                find_state = fsUNLOAD_BEGIN;
            }
        }

        // если сейчас идёт поиск начала разгрузки, то ищем
        // точку, которая достигает нижней границы (достаточно малое
        // нагружение). При этом всё время запоминаем максимальную
        // встретившуюся точку. Если точка, достигающая нижней
        // границы не встретилась, значит эксперимент не содержал
        // этапов разгрузки. Если же такая точка есть, то, значит
        // это, возможнон, этап разгрузки, а встреченная по пути максимальная
        // точка будет точкой начала разгрузки. Запоминаем её и
        // переходим к этапу поиска завершения разгрузки
        else if (find_state == fsUNLOAD_BEGIN)
        {
            if (val <= val_lo)
            {
                curr_unload_end_idx = i;
                curr_unload_end     = val;
                find_state = fsUNLOAD_END;
            }

            if (val > curr_unload_begin)
            {
                curr_unload_begin_idx = i;
                curr_unload_begin     = val;
            }
        }

        // если сейчас идёт поиск завершения разгрузки, то ищем
        // точку, которая достигает верхней границы (достаточно большое
        // нагружение). При этом всё время запоминаем минимальную
        // встретившуюся точку. Если точка, достигающая верхней
        // границы не встретилась, значит эксперимент не содержал
        // этапов разгрузки. Если же такая точка есть, то, значит
        // это этап разгрузки, а встреченная по пути минимальная
        // точка будет точкой завершения разгрузки и начала повторного
        // нагружения. Запоминаем её, записываем пару точек начала/
        // завершения разгрузки в список участков разгрузки.
        // После этого переходим к этапу поиска следующего участка
        // разгрузки (если участков разгрузки может быть несколько
        // в одном эксперименте). Поиск будет продолжен с текущей
        // точки, то есть, с точки верхней границы.
        else if (find_state == fsUNLOAD_END)
        {
            if (val < curr_unload_end)
            {
                curr_unload_end_idx = i;
                curr_unload_end     = val;
            }

            if (val >= val_hi)
            {
                TExperimentDataPart unload_part;
                unload_part.BeginPoint = curr_unload_begin_idx;
                unload_part.EndPoint   = curr_unload_end_idx  ;
                UnloadParts.append (unload_part);

                curr_unload_begin_idx = i;
                curr_unload_begin     = val;
                curr_unload_end_idx = -1;
                curr_unload_end     = val;

                find_state = fsUNLOAD_BEGIN;
            }
        }
    }
}
/*------------------------------------------------------------------*/
/* Поиск точки пересечения линий разгрузки и повторного нагружения  */
/* для выбранного образца                                           */
/* Здесь считается, что выделение участка разгрузки уже сделано     */
/*------------------------------------------------------------------*/
bool DialogProcessPrs3EUR :: FindUnloadAndReloadCross (int obrazec_idx, int &cross_point_idx)
{
    bool result = false;
    cross_point_idx = -1;

    // если участок разгрузки ещё не был выделен, то выход
    if (UnloadParts.count() <= 0) goto END;

    UnloadParts[0].CrossPoint = -1;

#ifdef __DELETED_FRAGMENT__
    // Общий принцип поиска: от завершения разгрузки двигаться
    // вперёд (по линии повторного нагружения), для каждой точки определять
    // абсциссу (отн. деформацию) и ординату (верикальное напряжение),
    // находить какая абсцисса соответствует такой ординате на участке
    // разгрузки. Если находится точка, в которой абсцисса и ордината
    // на разгрузке и на повторном нагружении совпали, то это
    // искомая точка.
    // Совпадение в точках маловероятно, скорее всего пересечение
    // линий проявится в том, что на участке повторного нагружения найдутся
    // две соседние точки с индексами i и i+1, у которых:
    // - абсцисса точки i+1 больше чем у точки i
    // - ордината точки i+1 больше чем у точки i
    // - точка на участке разгрузки (интерполированная), имеющая ту же
    //   ординату, что и точка i+1 на участке повторного нагружения,
    //   имеет абсциссу меньше, чем у неё
    // - точка на участке разгрузки (интерполированная), имеющая ту же
    //   ординату, что и точка i на участке повторного нагружения,
    //   имеет абсциссу больше, чем у неё
    // В связи с тем, что данные эксперимента всегда имеют некоторые
    // случайные составляющие, может получиться, что такая точка встретится
    // прямо возле конца разгрузки и начала повторного нагружения.
    // Чтобы избежать такого влияния случайных помех, поиск пересечения
    // будет начинаться с некоторым отступом от начала повторного
    // нагружения (например, на четверть высоты участка разгрузки)

    // Этап 1: подбор точки, с которой будем начинать поиск
    //         Идём от точки завершения разгрузки вперёд, пока
    //         ордината (напряжение) не достигнет заданного
    //         значения
    double sigma_unload_begin = ProcessDataForObrazcy[obrazec_idx].Sigma1 [UnloadParts[0].BeginPoint];
    double sigma_unload_end   = ProcessDataForObrazcy[obrazec_idx].Sigma1 [UnloadParts[0].EndPoint  ];
    double d_sigma_unload     = sigma_unload_begin - sigma_unload_end;
    double cross_find_start_sigma = sigma_unload_end + CFG_UnReloadCross_FindStartRatio * d_sigma_unload;
    int    cross_find_start_idx = -1;
    for (int i=UnloadParts[0].EndPoint; i<ProcessDataForObrazcy[obrazec_idx].Sigma1.count(); i++)
    {
        double sigma = ProcessDataForObrazcy[obrazec_idx].Sigma1[i];
        if (sigma >= cross_find_start_sigma)
        {
            cross_find_start_idx = i;
            break;
        }
    }
    // если точка начала поиска не определена, то выход
    if (cross_find_start_idx < 0) return;

    // Этап 2: проход вперёд от точки начала поиска и сравнение значений
    //         на ветках разгрузки и повторного нагружения

#endif /*__DELETED_FRAGMENT__*/
    {
    // При описании принципа предполагается, что поиск точки пересечения
    // ветвей разшрузки и повторного нагружения проходит на графике
    // деформация/вертикальноe нагружение, причём ось деформации
    // направлена слева направо, а ось напряжения - снизу вверх.
    // Общий принцип поиска:
    // 1. Убеждаемся, что на высоте начала разгрузки, линия повторного
    //    нагружения проходит правее точки начала разгрузки (то есть,
    //    имеет большую деформацию).
    //    Если это не так, то вместо точки пересечения возвращаем точку
    //    начала разгрузки.
    //    Если всё нормально, то точка начала разгрузки будет верхней
    //    (по величине напряжения) границей диапазона поиска пересеченя.
    // 2. Находим нижнюю (по величине напряжения) точку диапазона поиска.
    //    В идеальном случае нижней границей поиска должна быть точка
    //    завершения разгрузки. Но из-за того, что данные эксперимента
    //    имеют случайную сставляющую, может получиться, что
    //    непосредственно возле точки завершения разгрузки будет
    //    пересечение восходящего и нисходящего участков графика.
    //    Эта случайная точка пересечения (или даже несколько точек) -
    //    не то, что мы ищем. Чтобы не попасть на эти ненастоящие
    //    точки пересечения, для нижней границы диапазона поиска мы
    //    делаем отступ вверх от точки завершения разгрузки.
    //    Сделав отступ, убеждаемся, что линия повторного
    //    нагружения проходит здесь левее точки начала разгрузки.
    //    Если это не так, то, получается, что:
    //    - либо мы уже пропустили истинную точку пересечения,
    //    - либо наоборот - ещё недостаточно отступили снизу и
    //      находимся в зоне пересечения из-за помех
    //    - либо точки пересечения не существует совсем,
    //    - либо график в целом имеет не тот вид, который предполагается.
    //    В таком случае точку пересечения не определяем и возвращаем
    //    отрицательный результат.
    // 3. Проводим поиск точки пересечения в диапазоне от нижней до
    //    верхней границы. Изначально в нижней точкe линия повторного
    //    нагружения проходит левее линии разгрузки, а в верхней точке
    //    правеe. Поиск проводим методом дихотомии - выбираем точку
    //    на середине диапазона и смотрим как расположены в ней
    //    линии разгрузки и повторного нагружения. Если линии здесь
    //    совпадают, то это и будет точка пересечения, возвращаем её.
    //    Если линии не соввпадают, то, в зависимости от их взаимного
    //    расположения, делаем выбранную точку новой точкой либо
    //    начала либо конца диапазона поиска.
    // Повторяем пункт 3 до тех пор, пока не будет найдена точка
    // пересечения.

    bool   tmp_res = false;

    double top_border_sigma  , mid_border_sigma  , bottom_border_sigma  ;
    double top_border_epsylon, mid_border_epsylon, bottom_border_epsylon;
    int    top_border_idx    , mid_border_idx    , bottom_border_idx    ;

    int    point_over_idx    , point_under_idx;
    double point_over_epsylon, point_under_epsylon;

    double sigma_unload_begin;
    double sigma_unload_end  ;
    double d_sigma_unload    ;

    // Этап 1: проверка точки начала разгрузки

    //         Находим на линии повторного нагружения две соседние точки,
    //         одна из которых ниже, а другая выше чем точка начала разгрузки
    top_border_sigma   = ProcessDataForObrazcy[obrazec_idx].Sigma1   [UnloadParts[0].BeginPoint];
    top_border_epsylon = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [UnloadParts[0].BeginPoint];
    tmp_res = FindReloadPointsBySigma (obrazec_idx, top_border_sigma, point_under_idx, point_over_idx);
    if (!tmp_res) goto END;

    //         Если хотя бы одна из этих точек находится левее или совпадаеи
    //         с точкою начала разгрузки, то считаем точку разгрузки местом
    //         пересечения.
    point_over_epsylon  = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [point_over_idx ];
    point_under_epsylon = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [point_under_idx];
    if ((point_over_epsylon  <= top_border_epsylon) || (point_under_epsylon <= top_border_epsylon))
    {
        cross_point_idx = UnloadParts[0].BeginPoint;
        result = true;
        goto END;
    }

    //         Иначе делаем точку начала разгрузки верхней границей диапазона
    //         поиска и переходим к следующему шагу
    top_border_idx = UnloadParts[0].BeginPoint;


    // Этап 2: выбор начальной нижней границы диапаона писка

    //         Идём от точки завершения разгрузки назад (вверх по участку
    //         разгрузки), пока ордината (напряжение) не отойдёт от нижней
    //         точки на заданную величину
    sigma_unload_begin = ProcessDataForObrazcy[obrazec_idx].Sigma1 [UnloadParts[0].BeginPoint];
    sigma_unload_end   = ProcessDataForObrazcy[obrazec_idx].Sigma1 [UnloadParts[0].EndPoint  ];
    d_sigma_unload     = sigma_unload_begin - sigma_unload_end;
    bottom_border_sigma = sigma_unload_end + CFG_UnReloadCross_FindStartRatio * d_sigma_unload;
    bottom_border_idx = -1;
    for (int i=UnloadParts[0].EndPoint; i>UnloadParts[0].BeginPoint; i--)
    {
        double sigma = ProcessDataForObrazcy[obrazec_idx].Sigma1[i];
        if (sigma >= bottom_border_sigma)
        {
            bottom_border_idx     = i;
            bottom_border_sigma   = ProcessDataForObrazcy[obrazec_idx].Sigma1   [bottom_border_idx];
            bottom_border_epsylon = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [bottom_border_idx];
            break;
        }
    }
    // если точка начала поиска не определена, то выход
    if (bottom_border_idx < 0) goto END;

    //         Находим на линии повторного нагружения две соседние точки,
    //         одна из которых ниже, а другая выше выбранной точки
    tmp_res = FindReloadPointsBySigma (obrazec_idx, bottom_border_sigma, point_under_idx, point_over_idx);
    if (!tmp_res) goto END;

    //         Если хотя бы одна из этих точек находится правее или совпадаеи
    //         с выбранной точкой на участке разгрузки, то считаем, что место
    //         пересечения вычислить не удалось, возвращаем отрицательный
    //         результат.
    point_over_epsylon  = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [point_over_idx ];
    point_under_epsylon = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [point_under_idx];
    if ((point_over_epsylon  >= bottom_border_epsylon) || (point_under_epsylon >= bottom_border_epsylon))
    {
        goto END;
    }
    //         Иначе делаем выбранную точку нижней границей диапазона
    //         поиска и переходим к следующему шагу


    // Этап 3: Поиск методом дихотомии

    int max_iteration_count = bottom_border_idx - top_border_idx;
    for (int iteration_counter = 0; iteration_counter < max_iteration_count; iteration_counter ++ )
    {
        //         Выбор на участке разгрузки точки, которая максимально близка
        //         по напряженнию к середине диапазона поиска
        mid_border_sigma = bottom_border_sigma + (top_border_sigma - bottom_border_sigma) / 2.0;
        for (int i=bottom_border_idx; i>top_border_idx; i--)
        {
            double sigma = ProcessDataForObrazcy[obrazec_idx].Sigma1[i];
            if (sigma >= mid_border_sigma)
            {
                mid_border_idx     = i;
                mid_border_sigma   = ProcessDataForObrazcy[obrazec_idx].Sigma1   [mid_border_idx];
                mid_border_epsylon = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [mid_border_idx];
                break;
            }
        }
        // если точка начала поиска не определена, то выход
        if (mid_border_idx < 0) goto END;

        //         Если при расчёте середины диапазона выяснилось, что она оказалась выше
        //         верхней или ниже нижней границ диапазона поиска, то, значит, диапазон
        //         уже настолько узок, что поиск можно считать завершённым
        if (mid_border_idx <= top_border_idx)
        {
            cross_point_idx = top_border_idx;
            result = true;
            goto END;
        }
        if (mid_border_idx >= bottom_border_idx)
        {
            cross_point_idx = bottom_border_idx;
            result = true;
            goto END;
        }

        //         Находим на линии повторного нагружения две соседние точки,
        //         одна из которых ниже, а другая выше выбранной точки
        tmp_res = FindReloadPointsBySigma (obrazec_idx, mid_border_sigma, point_under_idx, point_over_idx);
        if (!tmp_res) goto END;

        //         Если одна из этих точек находится правее или совпадаеи
        //         с выбранной точкой на участке разгрузки, а другая левее или
        //         совпадает, то считаем, что это место и есть пересечения,
        //         возвращаем результат.

        point_over_epsylon  = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [point_over_idx ];
        point_under_epsylon = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [point_under_idx];

        if ( ((point_over_epsylon  <= mid_border_epsylon) && (point_under_epsylon >=  mid_border_epsylon)) ||
             ((point_over_epsylon  >= mid_border_epsylon) && (point_under_epsylon <=  mid_border_epsylon))  )
        {
            cross_point_idx = mid_border_idx;
            result = true;
            goto END;
        }
        //         Иначе, если обе точки на ветке повторного нагружения лежат левее
        //         точки на ветке разгрузки, то, значит, точка пересечения лежит выше.
        //         Делаем текущую точку нижней границей диапазона поиска.
        else if ((point_over_epsylon  < mid_border_epsylon) && (point_under_epsylon <  mid_border_epsylon))
        {
            bottom_border_idx     = mid_border_idx;
            bottom_border_sigma   = ProcessDataForObrazcy[obrazec_idx].Sigma1   [bottom_border_idx];
            bottom_border_epsylon = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [bottom_border_idx];
        }
        //         Иначе (если обе точки на ветке повторного нагружения лежат правee
        //         точки на ветке разгрузки), точка пересечения лежит ниже.
        //         Делаем текущую точку верхней границей диапазона поиска.
        else if ((point_over_epsylon  > mid_border_epsylon) && (point_under_epsylon >  mid_border_epsylon))
        {
            top_border_idx     = mid_border_idx;
            top_border_sigma   = ProcessDataForObrazcy[obrazec_idx].Sigma1   [top_border_idx];
            top_border_epsylon = ProcessDataForObrazcy[obrazec_idx].Epsylon1 [top_border_idx];
        }

        //         Если диапазон оказался уже слишком мал для продолжения поиска,
        //         то завершаем поиск и возвращаем результат.
        //         Иначе повторяем действия этапа 3.
        if (top_border_idx >= (bottom_border_idx-1))
        {
            cross_point_idx = mid_border_idx;
            result = true;
            goto END;
        }
        continue;
    }

    }
END:
    return result;
}
bool DialogProcessPrs3EUR :: FindReloadPointsBySigma (int obrazec_idx, double sigma, int &point_under_idx, int &point_over_idx)
{
    bool result = false;

    point_over_idx  = -1;
    point_under_idx = -1;

    for (int i=UnloadParts[0].EndPoint; i<ProcessDataForObrazcy[obrazec_idx].Sigma1.count()-1; i++)
    {
        double sigma_curr = ProcessDataForObrazcy[obrazec_idx].Sigma1[i];
        double sigma_next = ProcessDataForObrazcy[obrazec_idx].Sigma1[i+1];
        if ( ((sigma_curr >= sigma) && (sigma_next <= sigma)) ||
             ((sigma_curr <= sigma) && (sigma_next >= sigma))  )
        {
            if (sigma_curr >= sigma)
            {
                point_over_idx  = i;
                point_under_idx = i + 1;
            }
            else
            {
                point_over_idx  = i + 1;
                point_under_idx = i;
            }
            result = true ;
            goto END;
        }
    }

END:
    return result;
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: SlotCalcParamsE_AutoK1 ()
{
    CFG_FillUnloadParts_HiRatio = ui->spnCalcParamsE_AutoK1->value ();
    if (ui->rbtCalcParamsE_Auto->isChecked()) CalcEur ();
}
void DialogProcessPrs3EUR :: SlotCalcParamsE_AutoK2 ()
{
    CFG_FillUnloadParts_LoRatio = ui->spnCalcParamsE_AutoK2->value ();
    if (ui->rbtCalcParamsE_Auto->isChecked()) CalcEur ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: ShowReportPanel ()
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
void DialogProcessPrs3EUR :: on_btnReportCreate_clicked ()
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
//      if (ProcessDataForObrazcy[i].UsedFlagFIC || ProcessDataForObrazcy[i].UsedFlagE) {obrazec_idx_for_common_data = i; break;}
        if (                                        ProcessDataForObrazcy[i].UsedFlagE) {obrazec_idx_for_common_data = i; break;}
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
//      TDataManager :: ReportParams_OLD.PlotEtangent = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);
//      TDataManager :: ReportParams_OLD.PlotPuasson  = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);
        TDataManager :: ReportParams_OLD.PlotEur      = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);
/*
        // чтобы в отчёт передать изображение графика девиатор-напряжение (который в окне расчётов обычно не виден)
        // сначала делаем его видимым, потом копируем, потом снова скрываем
        {
        int cur_opened_page_index = ui->stkDiagramms->currentIndex();
        ui->stkDiagramms->setCurrentIndex (5);
        TDataManager :: ReportParams_OLD.PlotDeviatorEpsylon = ui->pltReportDeviatorEpsylon->toPixmap (ui->pltReportDeviatorEpsylon->viewport().width(), ui->pltReportDeviatorEpsylon->viewport().height(), 2.0);
//      TDataManager :: ReportParams_OLD.PlotFiC             = ui->pltReportCoulombMohr    ->toPixmap (ui->pltReportCoulombMohr    ->viewport().width(), ui->pltReportCoulombMohr    ->viewport().height(), 2.0);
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
        TDataManager :: ReportParams_OLD.Puasson = ProcessData.Puasson;
        TDataManager :: ReportParams_OLD.Dilatan = ProcessData.Dilatan;
#endif /*__DELETED_FRAGMENT__*/
        // отображение рассчитанных значений Etangent, Puasson
//      TDataManager :: ReportParams_OLD.Etangent = ProcessData.Get_Etangent ();
//      TDataManager :: ReportParams_OLD.Puasson = ProcessData.Puasson;
        TDataManager :: ReportParams_OLD.Eur = ProcessData.Eur;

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
//          exp_data.UsedInFiC = ProcessDataForObrazcy[i].UsedFlagFIC;
            exp_data.UsedInE50 = ProcessDataForObrazcy[i].UsedFlagE  ;
            exp_data.Color     = ui->tableWidget->item (i, 0)->backgroundColor ();
            TDataManager :: ReportParams_OLD.ExperimentData.append (exp_data);
        }

        TDataManager :: ReportParams_OLD.MakePageE50 = true ;

        ReportParamsDialog_OLD p_dlg (0);
        int dlg_result;
        dlg_result = p_dlg.exec ();
        if (dlg_result != QDialog::Accepted)
        {
            return;
        }
        ProcessData.ReportFileName = p_dlg.GetReportFileName ();
// !!!ATT!!! Внимание! Переделать правильно!
        pMainObject->DBUpdReportFileName_Prs3_E   (&ProcessData);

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
void DialogProcessPrs3EUR::on_btnReportView_clicked()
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
void DialogProcessPrs3EUR::on_btnReportDelete_clicked()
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
void DialogProcessPrs3EUR :: on_btnReportNew_clicked ()
{
    on_btnReportCreate_clicked ();
}
/*------------------------------------------------------------------*/
bool DialogProcessPrs3EUR :: WasReportMade (QString &argReportFileName)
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

void DialogProcessPrs3EUR::on_btnTest1_clicked()
{
    if (ui->stkDiagramms->currentIndex() != 5) ui->stkDiagramms->setCurrentIndex (5);
    else                                       ui->stkDiagramms->setCurrentIndex (4);
}
/*------------------------------------------------------------------*/



void DialogProcessPrs3EUR::on_btnCalcParamE_clicked()
{
    if (CalcParamsEIsVisible) HideCalcParamsE ();
    else                      ShowCalcParamsE ();
}

void DialogProcessPrs3EUR :: ShowCalcParamsE ()
{
    ui->grpCalcParamsE->setVisible (true );
    ui->btnCalcParamE->setText ("Скрыть параметры");

    CalcParamsEIsVisible = true ;
}
void DialogProcessPrs3EUR :: HideCalcParamsE ()
{
    ui->grpCalcParamsE->setVisible (false);
    ui->btnCalcParamE->setText ("Показать параметры");

    CalcParamsEIsVisible = false;
}

void DialogProcessPrs3EUR::on_btnCalcParamsE_Point1_clicked()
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

void DialogProcessPrs3EUR::on_btnCalcParamsE_Point2_clicked()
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

void DialogProcessPrs3EUR::on_rbtCalcParamsE_Auto_clicked()
{
    CalcModeE = etancalcmodeAUTO  ;
    ui->lblCalcEur->setText (QString("расчёт"));

    flagIn_on_rbtCalcParamsE_Auto_clicked   = true ;
    CalcEur ();
    flagIn_on_rbtCalcParamsE_Auto_clicked   = false;
}

void DialogProcessPrs3EUR::on_rbtCalcParamsE_Manual_clicked()
{
    CalcModeE = etancalcmodeMANUAL;
    ui->lblCalcEur->setText (QString("расчёт"));

    flagIn_on_rbtCalcParamsE_Manual_clicked = true ;
    CalcEur ();
    flagIn_on_rbtCalcParamsE_Manual_clicked = false;
}

void DialogProcessPrs3EUR::on_chkShowCalcLines_E_clicked()
{
    CalcEur ();
}
/*------------------------------------------------------------------*/
void DialogProcessPrs3EUR :: MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsPrs3 &argReportPrs3)
{
    if (ProcessDataForObrazcy.count() < 1) return;

    int obrazec_idx_for_common_data = 0; // образец, из данных которого будут взяты некоторые общие данные для отчёта
//  int obrazec_idx_for_sigma3_fic  = 0; // образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к Fi, C
    int obrazec_idx_for_sigma3_e    = 0; // образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к E
//  double sigma3_max;

    // выбираем образец, из данных которого будут взяты некоторые общие данные для отчёта
    // находим первый образец, используемый в вычислениях (хоть Fi, C, хоть E)
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagE) {obrazec_idx_for_common_data = i; break;}
    }
    // выбираем образец, из данных которого будут взята sigma3 для листа отчёта, относящегося к E
    obrazec_idx_for_sigma3_e = obrazec_idx_for_common_data;
    // находим первый образец, используемый в вычислениях E (такой, вообще-то, должен быть один)
    for (int i=0; i<ProcessDataForObrazcy.count(); i++)
    {
        if (ProcessDataForObrazcy[i].UsedFlagE) {obrazec_idx_for_sigma3_e = i; break;}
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
            argReportPrs3.ExperimentCommonParams_EUR.Schema = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e].ExperimentSchema.GetValueStringRusLong ();
        }
        else
        {
            argReportPrs3.ExperimentCommonParams_EUR.Schema = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e].ExperimentSchema.GetValueStringRus ();
        }

        TDataManager :: ReportParams_OLD.ExperimentMode   = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        TDataManager :: ReportParams_OLD.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        TDataManager :: ReportParams_OLD.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
//      TDataManager :: ReportParams_OLD.ConsPressMpa_FiC = ProcessDataForObrazcy[obrazec_idx_for_sigma3_fic ].Sigma3 / 1000.0; // перевод из кПа в МПа
        TDataManager :: ReportParams_OLD.ConsPressMpa_E50 = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e   ].Sigma3 / 1000.0; // перевод из кПа в МПа
        TDataManager :: ReportParams_OLD.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
/*
        argParamsCommon.ExperimentMode   = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        argParamsCommon.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        argParamsCommon.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
//      argParamsCommon.ConsPressMpa_FiC = ProcessDataForObrazcy[obrazec_idx_for_sigma3_fic ].Sigma3 / 1000.0; // перевод из кПа в МПа
//      argParamsCommon.ConsPressMpa_E50 = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e50 ].Sigma3 / 1000.0; // перевод из кПа в МПа
        argParamsCommon.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
*//*
        argReportPrs3.ExperimentMode_EUR   = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        argReportPrs3.ObrazecDiameter_EUR  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        argReportPrs3.ObrazecHeight_EUR    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
        argReportPrs3.ConsPressMpa_EUR     = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e   ].Sigma3 / 1000.0; // перевод из кПа в МПа
        argReportPrs3.EquipmentName_EUR    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
*/
        argReportPrs3.ExperimentCommonParams_EUR.Mode             = ProcessDataForObrazcy[obrazec_idx_for_common_data].ExperimentMode ;
        argReportPrs3.ExperimentCommonParams_EUR.ObrazecDiameter  = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecDiameter * 1000.0; // перевод из м в мм
        argReportPrs3.ExperimentCommonParams_EUR.ObrazecHeight    = ProcessDataForObrazcy[obrazec_idx_for_common_data].ObrazecHeight   * 1000.0; // перевод из м в мм
        argReportPrs3.ExperimentCommonParams_EUR.EquipmentName    = ProcessDataForObrazcy[obrazec_idx_for_common_data].Equipment;
        argReportPrs3.ExperimentCommonParams_EUR.DATE             = ProcessDataForObrazcy[obrazec_idx_for_common_data].DATE;
        argReportPrs3.ConsPressMpa_EUR                            = ProcessDataForObrazcy[obrazec_idx_for_sigma3_e   ].Sigma3 / 1000.0; // перевод из кПа в МПа
        argReportPrs3.ExperimentCommonParams_EUR.SoilState        = ProcessDataForObrazcy[obrazec_idx_for_common_data].GruntState;

        TDataManager :: ReportParams_OLD.PlotE50 = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);

        // чтобы учесть настройкм вывода графиков в отчётах, устанавливаем настройки и вывзываем перерисовку всего
        Report_Plot_Format.EpsylonDirection_Down = (argReportPrs3.AxisDir_Plot_Epsylon == reppltaxisdirDown);
        Report_Plot_Format.Pressure_Unit_MPa     = ((argReportPrs3.Format_Plot_Pressure.UnitName.toUpper() == "MPA") ||
                                                    (argReportPrs3.Format_Plot_Pressure.UnitName.toUpper() == "МПА")  );
        SlotShowProcessedData ();

//      argReportPrs3.PlotEtangent               = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);
//      argReportPrs3.PlotPuasson                = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);
        argReportPrs3.PlotEur                    = ui->pltSigmaEpsylon_0->toPixmap (ui->pltSigmaEpsylon_0->viewport().width(), ui->pltSigmaEpsylon_0->viewport().height(), 2.0);

        // отображение рассчитанных значений Fi, C, E
//      argReportPrs3.Fi  = ProcessData.Fi ;
//      argReportPrs3.C   = ProcessData.C  ;
//      argReportPrs3.E50 = ProcessData.Get_Old_E_E50 ();
//      argReportPrs3.E50      = ProcessData.Get_E50      ();
//      argReportPrs3.Etangent = ProcessData.Get_Etangent ();
//      argReportPrs3.Puasson  = ProcessData.Puasson;
//      argReportPrs3.Dilatan  = ProcessData.Dilatan;
        argReportPrs3.Eur = ProcessData.Eur;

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
//          exp_data.UsedInFiC = ProcessDataForObrazcy[i].UsedFlagFIC;
            exp_data.UsedInE50 = ProcessDataForObrazcy[i].UsedFlagE  ;
            exp_data.Color     = ui->tableWidget->item (i, 0)->backgroundColor ();
*/
            exp_data.Color     = ui->tableWidget->item (i, 0)->backgroundColor ();
            exp_data.UsedInE50 = true ;

            // для расчёта модуля в отчёт в таблице данных экспериментов выводят значения для верхней точки линейного интервала
            exp_data.Sigma1    = (CalcEManual_Point1_Sigma1 > CalcEManual_Point2_Sigma1) ? CalcEManual_Point1_Sigma1   : CalcEManual_Point2_Sigma1  ;
            exp_data.Epsylon1  = (CalcEManual_Point1_Sigma1 > CalcEManual_Point2_Sigma1) ? CalcEManual_Point1_Epsylon1 : CalcEManual_Point2_Epsylon1;

            double h_obr = ProcessDataForObrazcy[i].ObrazecHeight;
            double d_obr = ProcessDataForObrazcy[i].ObrazecDiameter;
            double v_obr = (h_obr > 1.0e-2) ? (3.14159265354 * d_obr * d_obr / 4.0 * h_obr) : 0.0;

            exp_data.DeltaH    = exp_data.Epsylon1 * h_obr;
            exp_data.DeltaV    = exp_data.EpsylonV * v_obr;

            exp_data.Sigma3    = ProcessDataForObrazcy[i].Sigma3;
            exp_data.Deviator  = exp_data.Sigma1 - exp_data.Sigma3;
            exp_data.Ppore     = ProcessDataForObrazcy[i].PorePressMax;

            TDataManager :: ReportParams_OLD.ExperimentData.append (exp_data);
            argReportPrs3.ExperimentData_EUR = exp_data;
        }

}
/*------------------------------------------------------------------*/
