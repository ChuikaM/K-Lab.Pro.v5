#include "widgettwopanels.h"
#include "ui_widgettwopanels.h"
#include "probaofobjectmodel.h"
#include "probaofskvazhinamodel.h"
#include "probadatamodel.h"
#include "dlg_onerecobrazec.h"
#include "dlg_processprs3fce.h"
#include "Style.h"
#include "QStyleOptionButton"
#include "qnumpadspinbox.h"
#include "widgettreeview.h"
#include "datatablestruct.h"
#include "experiment_type_names.h"

static QStyle  *pTableHeaderStyle ;
static QWidget *pTableHeaderWidget;

/*------------------------------------------------------------------*/
/*                           constructor                            */
/*------------------------------------------------------------------*/
WidgetTwoPanels :: WidgetTwoPanels (QWidget *parent) :
//  QWidget(parent),
    QSplitter(parent),
    ui(new Ui::WidgetTwoPanels)
{
    ui->setupUi(this);

    pMainObject   = 0;
    pMainTreeView = 0;

    // элементы для создания таблицы с иерархическим заголовком (HierarchicalHeaderView)
    pProbaOfObjectHeaderModel = (QStandardItemModel   *) 0;
    pProbaOfObjectTableView   = (QgebComplexTableView *) 0;
//  pProbaOfObjectModel       = (QSqlQueryModel       *) 0;
    pProbaOfObjectModel       = (QAbstractItemModel   *) 0;
    pProbaOfSkvazhinaHeaderModel = (QStandardItemModel   *) 0;
    pProbaOfSkvazhinaTableView   = (QgebComplexTableView *) 0;
//  pProbaOfSkvazhinaModel       = (QSqlQueryModel       *) 0;
    pProbaOfSkvazhinaModel       = (QAbstractItemModel   *) 0;

    // элементы для создания таблицы совмещённых данных по пробе и образцам
    pProbaDataModel = (QAbstractItemModel *) 0;
    pProbaDataHeaderModel = (QStandardItemModel   *) 0;
    pProbaDataTableView   = (QgebComplexTableView *) 0;
//  pProbaDataTableView   = (TProbaDataTableView  *) 0;

    // первоначально на правой панели открывается 0-ая страница,
    // соответсвующая ситуации, когда в дереве не выбран ни один элемент
    ui->stackedWidget->setCurrentIndex (0);

    // настройка элементов на правой панели
    ui->tableViewObjects  ->setSelectionBehavior (QAbstractItemView::SelectRows); // Разрешаем выделение строк
    ui->tableViewObjects  ->setSelectionMode (QAbstractItemView::SingleSelection); // Устанавливаем режим выделения лишь одной строки в таблице
    ui->tableViewObjects  ->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tableViewObjects  ->horizontalHeader()->setStretchLastSection (true);
    ui->tableViewObjects  ->setSortingEnabled (false);
    ui->tableViewObjects  ->verticalHeader()->hide ();
    ui->tableViewObjects  ->setAlternatingRowColors (true); // делаем чередующуюся лёгкую подсветку строчек
    ui->tableViewObjects  ->setWordWrap (false); // запрет переноса строк
    ui->tableViewObjects  ->resizeColumnsToContents (); // Устанавливаем размер колонок по содержимому
    ui->tableViewObjects  ->horizontalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);

    ui->tableViewObrazcy  ->setSelectionBehavior (QAbstractItemView::SelectRows);
    ui->tableViewObrazcy  ->setSelectionMode (QAbstractItemView::SingleSelection);
    ui->tableViewObrazcy  ->resizeColumnsToContents ();
    ui->tableViewObrazcy  ->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tableViewObrazcy  ->horizontalHeader()->setStretchLastSection (true);
    ui->tableViewObrazcy  ->setSortingEnabled (true);
    ui->tableViewObrazcy  ->verticalHeader()->hide ();
    ui->tableViewObrazcy  ->setAlternatingRowColors (true);

    // убирание стиля, созданного в QtDesigner
    setStyleSheet ("");

    // скрытие больших кнопок на правой панели (пока принято решение,
    // что большинство из них не нужны)
    ui->btnObjectAdd_0    ->setVisible (true );
    ProbaOfObjectButtonsShowHide    ();
    ProbaOfSkvazhinaButtonsShowHide ();
    ProbaDataButtonsShowHide        ();


    // скрытие тестовых кнопок
    ui->btnTest01->setVisible (false);
    ui->btnTest02->setVisible (false);
    ui->btnTest03->setVisible (false);
    ui->btnTest04->setVisible (false);
    ui->btnTest05->setVisible (false);
    ui->btnTest06->setVisible (false);
    ui->pushButton->setVisible (false);

#ifdef __DELETED_FRAGMENT__
    ProbaDataPrevSelectTimer.stop ();
    QObject :: connect (&ProbaDataPrevSelectTimer, SIGNAL(timeout()), this, SLOT(SlotProbaDataPrevSelectTimer()));
#endif /*__DELETED_FRAGMENT__*/

    HideFlag_CMPRS = false;
    HideFlag_PRS3_NonCombined = true ;
//  HideFlag_PRS3_NonCombined = false;

    pExtraContextMenu = new TExtraContextMenu (this);
    ui->lytExtraContextMenu->addWidget (pExtraContextMenu);

//  this->insertWidget (1, ui->verticalLayout);
    this->widget (0)->setLayout (ui->verticalLayout);
//  this->insertWidget (1, ui->frame );
    this->insertWidget (1, ui->stackedWidget);
    this->setHandleWidth (20);
//  this->setHandleWidth (10);

    ui->stackedWidget->layout()->setMargin (0);
    for (int i=0; i<ui->stackedWidget->count()-1; i++)
    {
        QWidget *p_page = ui->stackedWidget->widget (i);
        if (!p_page) break;
        p_page->layout()->setMargin (0);
    }
}

/*------------------------------------------------------------------*/
/*                            destructor                            */
/*------------------------------------------------------------------*/
WidgetTwoPanels :: ~WidgetTwoPanels ()
{
    // таблица с иерархическим заголовком ProbaOfObject
    // если таблица уже существовала, то она сначала удаляется
    if (pProbaOfObjectTableView != (QTableView *)0)
    {
        delete pProbaOfObjectTableView;
        pProbaOfObjectTableView = 0;
        pProbaOfObjectHeaderModel = 0;
    }
    // если модель заголовка уже существовала, то она сначала удаляется
    if (pProbaOfObjectHeaderModel != (QStandardItemModel *)0)
    {
        delete pProbaOfObjectHeaderModel;
        pProbaOfObjectHeaderModel = 0;
    }

    // таблица с иерархическим заголовком ProbaOfSkvazhina
    // если таблица уже существовала, то она сначала удаляется
    if (pProbaOfSkvazhinaTableView != (QTableView *)0)
    {
        delete pProbaOfSkvazhinaTableView;
        pProbaOfSkvazhinaTableView = 0;
        pProbaOfSkvazhinaHeaderModel = 0;
    }
    // если модель заголовка уже существовала, то она сначала удаляется
    if (pProbaOfSkvazhinaHeaderModel != (QStandardItemModel *)0)
    {
        delete pProbaOfSkvazhinaHeaderModel;
        pProbaOfSkvazhinaHeaderModel = 0;
    }

    // таблица с иерархическим заголовком ProbaData
    // если таблица уже существовала, то она сначала удаляется
    if (pProbaDataTableView != (QTableView *)0)
    {
//      pProbaDataTableView->setHeaderModel (0);
        delete pProbaDataTableView;
        pProbaDataTableView = 0;
        pProbaDataHeaderModel = 0;
    }
    // если модель заголовка уже существовала, то она сначала удаляется
    if (pProbaDataHeaderModel != (QStandardItemModel *)0)
    {
        pProbaDataHeaderModel = 0;
    }

    delete ui;
}

/*------------------------------------------------------------------*/
/* SetMainObject                                                    */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SetMainObject (TDataManager *argpMainObject)
{
    pMainObject = argpMainObject;

    if (pMainObject == 0) return;

    // подключение обработчика событий, связанных с базою данных
    TDBSignals *p_object = pMainObject->GetDBSignals ();

    QObject :: connect (p_object, SIGNAL (SignalDataOpened()) , this, SLOT (SlotOnDataBaseStatusChanged ()));
    QObject :: connect (p_object, SIGNAL (SignalDataClosed()) , this, SLOT (SlotOnDataBaseStatusChanged ()));

    pMainObject->SetCommonParentWidget (this);
    QWidget *p_widget_filter = pMainObject->MakeWidgetTreeFilter ();
//  this->insertWidget (0, p_widget_filter);
    ui->verticalLayout->addWidget (p_widget_filter);

    QWidget *p_widget_tree_view = pMainObject->MakeWidgetTreeView ();
//  this->insertWidget (0, p_widget_tree_view);
    ui->verticalLayout->addWidget (p_widget_tree_view);
    pMainTreeView = p_widget_tree_view;

    ui->verticalLayout->setMargin (0);
    ui->verticalLayout->setSpacing (0);


    QObject :: connect (p_object, SIGNAL (SignalItemSelected()) , this, SLOT (SlotOnMainTreeSelectChanged ()));

    QObject :: connect (ui->btnObjectAdd_0   , SIGNAL (clicked()) , this, SLOT (SlotObjectAdd    ()));
    QObject :: connect (ui->btnObjectAdd_1   , SIGNAL (clicked()) , this, SLOT (SlotObjectAdd    ()));
//  QObject :: connect (ui->btnObjectDel_0   , SIGNAL (clicked()) , this, SLOT (SlotObjectDel    ()));
    QObject :: connect (ui->btnObjectDel_1   , SIGNAL (clicked()) , this, SLOT (SlotObjectDel    ()));
    QObject :: connect (ui->btnSkvazhinaAdd_1, SIGNAL (clicked()) , this, SLOT (SlotSkvazhinaAdd ()));
    QObject :: connect (ui->btnSkvazhinaAdd_2, SIGNAL (clicked()) , this, SLOT (SlotSkvazhinaAdd ()));
//  QObject :: connect (ui->btnSkvazhinaDel_1, SIGNAL (clicked()) , this, SLOT (SlotSkvazhinaDel ()));
    QObject :: connect (ui->btnSkvazhinaDel_2, SIGNAL (clicked()) , this, SLOT (SlotSkvazhinaDel ()));
    QObject :: connect (ui->btnProbaAdd_2    , SIGNAL (clicked()) , this, SLOT (SlotProbaAdd     ()));
    QObject :: connect (ui->btnProbaAdd_3    , SIGNAL (clicked()) , this, SLOT (SlotProbaAdd     ()));
//  QObject :: connect (ui->btnProbaDel_2    , SIGNAL (clicked()) , this, SLOT (SlotProbaDel     ()));
    QObject :: connect (ui->btnProbaDel_3    , SIGNAL (clicked()) , this, SLOT (SlotProbaDel     ()));

    QObject :: connect (ui->btnObjectEdit    , SIGNAL (clicked()) , this, SLOT (SlotObjectEdit   ()));
    QObject :: connect (ui->btnSkvazhinaEdit , SIGNAL (clicked()) , this, SLOT (SlotSkvazhinaEdit()));
    QObject :: connect (ui->btnProbaEdit     , SIGNAL (clicked()) , this, SLOT (SlotProbaEdit    ()));

//  QObject :: connect (ui->btnExperimentAdd_3, SIGNAL(clicked()), this, SLOT(on_actionImport_triggered()));

    pExtraContextMenu->SetMainObject (argpMainObject);
//  pExtraContextMenu->SetHideFlag_PRS3_NonCombined (&HideFlag_PRS3_NonCombined);
    QObject :: connect (pExtraContextMenu, SIGNAL (Signal_PRS3_NonCombined_Show()), this, SLOT (SlotPRS3_NonCombined_Show ()));
    QObject :: connect (pExtraContextMenu, SIGNAL (Signal_PRS3_NonCombined_Hide()), this, SLOT (SlotPRS3_NonCombined_Hide ()));
}

/*------------------------------------------------------------------*/
/* Действия при открытии/закрытии базы данных                       */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotOnDataBaseStatusChanged ()
{
    // проверяем, был ли уже загружен Plugin
    if (pMainObject == 0) return;

    QAbstractItemModel *p_main_model;

    if (pMainObject->IsConnectedDB())
    {
        p_main_model = pMainObject->GetpTreeModel ();

        ui->tableViewObjects  ->setModel (p_main_model);
//      ui->tableViewObrazcy  ->setModel (p_main_model);

        QObject :: connect (ui->tableViewObjects  ->selectionModel(), SIGNAL(currentChanged (const QModelIndex &, const QModelIndex &)), this, SLOT(SlotTableViewObjectsSelectionChanged  ()));
//      QObject :: connect (ui->tableViewObrazcy  ->selectionModel(), SIGNAL(currentChanged (const QModelIndex &, const QModelIndex &)), this, SLOT(SlotTableViewObrazcySelectionChanged  ()));

        // создание модели данных проб для одного объекта
        pProbaOfObjectModel = pMainObject->MakeProbaOfObjectModel ();
        TableViewProbaOfObjectMake ();
        QObject :: connect (pProbaOfObjectModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaOfObjectButtonsShowHide()));
        // создание модели данных проб для одной скважины
        pProbaOfSkvazhinaModel = pMainObject->MakeProbaOfSkvazhinaModel ();
        TableViewProbaOfSkvazhinaMake ();
        QObject :: connect (pProbaOfObjectModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaOfSkvazhinaButtonsShowHide()));
        // создание модели данных для одной пробы и её образцов
        pProbaDataModel = pMainObject->MakeProbaDataModel ();
        TableViewProbaDataMake ();
        QObject :: connect (pProbaDataModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaDataButtonsShowHide()));
//      QObject :: connect (pProbaDataModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(SlotUpdateProbaDataInTree ()));
        QObject :: connect (pProbaDataModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(SetColumnUnionsInProbaDataTable()));
    }
    else
    {
        if (ui->tableViewObjects->selectionModel())
        {
            QObject :: disconnect (ui->tableViewObjects  ->selectionModel(), SIGNAL(currentChanged (const QModelIndex &, const QModelIndex &)), this, SLOT(SlotTableViewObjectsSelectionChanged  ()));
        }
//      QObject :: disconnect (ui->tableViewObrazcy  ->selectionModel(), SIGNAL(currentChanged (const QModelIndex &, const QModelIndex &)), this, SLOT(SlotTableViewObrazcySelectionChanged  ()));

        ui->tableViewObjects  ->setModel (0);
        ui->tableViewObrazcy  ->setModel (0);

        // очистка модели данных проб для одного объекта
//      if (pProbaOfObjectModel) pMainObject->ProbaOfObjectModelSetObjectID (pProbaOfObjectModel, -1);
        if (pProbaOfObjectModel) pMainObject->ProbaOfObjectModelClear       (pProbaOfObjectModel);
//      QObject :: disconnect (pProbaOfObjectModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaOfObjectButtonsShowHide()));
        // создание модели данных проб для одной скважины
//      if (pProbaOfSkvazhinaModel) pMainObject->ProbaOfSkvazhinaModelSetSkvazhinaID (pProbaOfSkvazhinaModel, -1);
        if (pProbaOfSkvazhinaModel) pMainObject->ProbaOfSkvazhinaModelClear          (pProbaOfSkvazhinaModel);
//      TableViewProbaOfSkvazhinaMake ();
//      QObject :: disconnect (pProbaOfObjectModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaOfSkvazhinaButtonsShowHide()));
        // создание модели данных для одной пробы и её образцов
//      if (pProbaDataModel) pMainObject->ProbaDataModelSetProbaID (pProbaDataModel, -1);
        if (pProbaDataModel) pMainObject->ProbaDataModelClear      (pProbaDataModel);
//      TableViewProbaDataMake ();
//      QObject :: disconnect (pProbaDataModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaDataButtonsShowHide()));

        // на правой панели открывается 0-ая страница,
        // соответсвующая ситуации, когда в дереве не выбран ни один элемент
        ui->stackedWidget->setCurrentIndex (0);

    }
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotOnMainTreeSelectChanged ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QAbstractItemModel *p_model             = pMainObject->GetpTreeModel ();
    QModelIndex        selected_element_idx = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    int                element_type         = p_model->data (selected_element_idx, trrltypeTYPE ).toInt ();
    QVariant           element_value        = p_model->data (selected_element_idx, trrltypePDATA);

    ui->tableViewObjects  ->setRootIndex (selected_element_idx);
//  ui->tableViewObrazcy  ->setRootIndex (selected_element_idx);

    if (element_type == trndtypeOBJECT)
    {
        OpenedObject = element_value.value <TDBTableRecordObject> ();
        ui->stackedWidget->setCurrentIndex (1);

        ui->lblObjectID         ->setText ("Идентификатор: " + QString::number(OpenedObject.ID));
        ui->lblObjectName       ->setText (OpenedObject.NAME       );
        ui->lblObjectDescription->setText (OpenedObject.DESCRIPTION);

//      pMainObject->ProbaOfObjectModelSetObjectID (pProbaOfObjectModel, OpenedObject.ID);
        ProbaOfObjectModelSetObjectID (pProbaOfObjectModel, OpenedObject.ID);
    }
    else if (element_type == trndtypeSKVAZHINA)
    {
        OpenedSkvazhina = element_value.value <TDBTableRecordSkvazhina> ();
        ui->stackedWidget->setCurrentIndex (2);

        ui->lblSkvazhinaID         ->setText ("Идентификатор: " + QString::number(OpenedSkvazhina.ID));
        ui->lblSkvazhinaName       ->setText (OpenedSkvazhina.NAME       );
        ui->lblSkvazhinaDescription->setText (OpenedSkvazhina.DESCRIPTION);

//      pMainObject->ProbaOfSkvazhinaModelSetSkvazhinaID (pProbaOfSkvazhinaModel, OpenedSkvazhina.ID);
        ProbaOfSkvazhinaModelSetSkvazhinaID (pProbaOfSkvazhinaModel, OpenedSkvazhina.ID);
    }
    else if (element_type == trndtypePROBA)
    {
//      TDBTableRecordProba proba = element_value.value <TDBTableRecordProba> ();
        OpenedProba = element_value.value <TDBTableRecordProba> ();
        ui->stackedWidget->setCurrentIndex (3);

        ui->lblProbaID  ->setText ("Идентификатор: " + QString::number(OpenedProba.ID));
        ui->lblProbaName->setText (OpenedProba.PROBA_NAME);
        ui->lblProbaDeep->setText (QString::number(OpenedProba.DEEP));
        ui->lblGruntName->setText (OpenedProba.GRUNT_NAME);

//      pMainObject->ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
        ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
//      QObject :: connect (pProbaDataModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaDataButtonsShowHide()));
    }
}

/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotObjectAdd  ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->AddWithDialogObject (index);
    WidgetTreeView *p_tree_view = (WidgetTreeView *) pMainTreeView;
    p_tree_view->SelectElementByIndex (index);
}
void WidgetTwoPanels :: SlotObjectDel  ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->DelWithDialogObject (index);
}
void WidgetTwoPanels :: SlotObjectEdit ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->EditWithDialogObject (index);
}
void WidgetTwoPanels :: SlotObjectView ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->ViewWithDialogObject (index);
}

void WidgetTwoPanels :: SlotSkvazhinaAdd  ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex parent_index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    QModelIndex index;
    pMainObject->AddWithDialogSkvazhina (parent_index, index);
    WidgetTreeView *p_tree_view = (WidgetTreeView *) pMainTreeView;
    p_tree_view->SelectElementByIndex (index);
}
void WidgetTwoPanels :: SlotSkvazhinaDel  ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->DelWithDialogSkvazhina (index);
}
void WidgetTwoPanels :: SlotSkvazhinaEdit ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->EditWithDialogSkvazhina (index);
}
void WidgetTwoPanels :: SlotSkvazhinaView ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->ViewWithDialogSkvazhina (index);
}

void WidgetTwoPanels :: SlotProbaAdd  ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex parent_index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    QModelIndex index;
    pMainObject->AddWithDialogProba (parent_index, index);
}
void WidgetTwoPanels :: SlotProbaDel  ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->DelWithDialogProba (index);
}
void WidgetTwoPanels :: SlotProbaEdit ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->EditWithDialogProba (index);
}
void WidgetTwoPanels :: SlotProbaView ()
{
    if (!pMainObject  ) return;
    if (!pMainTreeView) return;

    QModelIndex index = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    pMainObject->ViewWithDialogProba (index);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotTableViewObjectsSelectionChanged   ()
{
    if (ui->tableViewObjects->hasFocus())
    {
        QModelIndex idx_main;
        idx_main = ui->tableViewObjects->selectionModel()->currentIndex();
        pMainObject->TreeViewSelectElementByIndex (pMainTreeView, idx_main);
    }
}
void WidgetTwoPanels :: SlotTableViewSkvazhinaSelectionChanged ()
{
/*
    if (ui->tableViewSkvazhini->hasFocus())
    {
        QModelIndex idx_main;
        idx_main = ui->tableViewSkvazhini->selectionModel()->currentIndex();
        pMainObject->TreeViewSelectElementByIndex (pMainTreeView, idx_main);
    }
*/
}
void WidgetTwoPanels :: SlotTableViewProbaSelectionChanged     ()
{
/*
    if (ui->tableViewProba->hasFocus())
    {
        QModelIndex idx_main;
        idx_main = ui->tableViewProba->selectionModel()->currentIndex();
        pMainObject->TreeViewSelectElementByIndex (pMainTreeView, idx_main);
    }
*/
}
/*------------------------------------------------------------------*/
/* Создание таблицы с многоуровневым заголовком и замороженными     */
/* (непрокручиваемыми) столбцами для отображения модели             */
/* ProbaOfObject                                                    */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: TableViewProbaOfObjectMake ()
{
    int frozen_columns = 4;

    // !!!ATT!!! в данной функции содержится много повторений и различного
    //           избыточного кода. Это связано с тем, что используемый
    //           сторонний класс QgebComplexTableView не всегда срабатывает
    //           так, как предполагалось. Соответственно, весь шаманский код,
    //           находящийся ниже и полученный опытным путём, позволяет
    //           устойчиво получать от QgebComplexTableView нужный результат

    // таблица с иерархическим заголовком Proba
    // если таблица уже существовала, то она сначала удаляется
    if (pProbaOfObjectTableView != (QgebComplexTableView *)0)
    {
        pProbaOfObjectTableView->saveStateTable (TABLE_HEADER_SETTINGS_PROBA_OF_OBJECT);
        delete pProbaOfObjectTableView;
        pProbaOfObjectTableView = 0;
        pProbaOfObjectHeaderModel = 0;
    }
    // если модель заголовка уже существовала, то она сначала удаляется
    if (pProbaOfObjectHeaderModel != (QStandardItemModel *)0)
    {
        delete pProbaOfObjectHeaderModel;
        pProbaOfObjectHeaderModel = 0;
    }


    // создаем модель заголовка
    pProbaOfObjectHeaderModel = new QStandardItemModel;
    // вызываем функцию формирования заголовка
//  BuildIerarchialHeaderForModelProbaOfObject (*pProbaOfObjectHeaderModel);
    TProbaOfObjectModel :: BuildIerarchialHeader (*pProbaOfObjectHeaderModel);

    // создаем таблицу
    pProbaOfObjectTableView = new QgebComplexTableView (this);
    pProbaOfObjectTableView->setObjectName ("pProbaOfObjectTableView");  //объектное имя таблицы
    pProbaOfObjectTableView->setVisible (true);
//  pProbaOfObjectTableView->setSortingEnabled (true);
    pProbaOfObjectTableView->setSortingEnabled (false);
    // передаем в таблицу модель заголовка (должна быть передана до установки непрокручиваемых колонок)
    pProbaOfObjectTableView->setHeaderModel (pProbaOfObjectHeaderModel);

    pProbaOfObjectTableView->verticalHeader()->hide ();

    // устанавливаем временную модель данных !!!ATT!!! вряд ли это требуется, но пока без этого не работает
    QStandardItemModel * stm = new QStandardItemModel;
    pProbaOfObjectTableView->setModel(stm);

    //устанавливаем значения выравнивания в колонках при представлении таблицы на печати и в HTML файле
//  pTableViewProba->setAlignColumn  (alignColumnText );
//  pTableViewProba->setVAlignColumn (valignColumnText);

    // делаем левые колонки не прокручиваемыми
    pProbaOfObjectTableView->setFrozenColumn (frozen_columns); // число - это количество зафиксированных колонок

    // запрет переносов слов
    pProbaOfObjectTableView->setWordWrap (false);
    // Разрешаем выделение строк
    pProbaOfObjectTableView->setSelectionBehavior (QAbstractItemView::SelectRows);
    // Устанавливаем режим выделения лишь одной строки в таблице
    pProbaOfObjectTableView->setSelectionMode (QAbstractItemView::SingleSelection);

    //разрешаем в случае необходимости горизонтальную и вертикальную прокрутку
    pProbaOfObjectTableView->setHorizontalScrollBarPolicy (Qt::ScrollBarAsNeeded);
    pProbaOfObjectTableView->setVerticalScrollBarPolicy   (Qt::ScrollBarAsNeeded);

    //восстанавливаем сохраненные значения
//  pProbaOfObjectTableView->restoreStateTable (TABLE_HEADER_SETTINGS_PROBA);

    //размещаем таблицу
//  ui->groupBoxObrazcy->layout()->addWidget (pTableViewProba);
    QHBoxLayout *p_layout = (QHBoxLayout*) (ui->groupBoxObjectTables->layout());
    p_layout->insertWidget (0, pProbaOfObjectTableView, 5, 0);

    // устанавливаем модель данных
    pProbaOfObjectTableView->setHeaderModel (pProbaOfObjectHeaderModel);
    // восстанавливаем сохраненные значения
    pProbaOfObjectTableView->restoreStateTable (TABLE_HEADER_SETTINGS_PROBA_OF_OBJECT);

//  pProbaOfObjectTableView->setModel (DataBase.GetpModelProba ());
//  pProbaOfObjectTableView->setModel (pProbaSelectPlugin->GetpTreeModel ());
    pProbaOfObjectTableView->setModel (pProbaOfObjectModel);

    // делаем левые колонки не прокручиваемыми
    pProbaOfObjectTableView->setFrozenColumn (frozen_columns); // число - это количество зафиксированных колонок

    // пример синхронизации представления прокручиваемой и не прокручиваемой таблицы
    // устанавливаем для вертикального заголовка изменение высоты в зависимости от данных
    pProbaOfObjectTableView->verticalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);
    //получаем не прокручиваемую ячейку и устанавливаем для ее вертикального заголовка изменение высоты в зависимости от данных
    pProbaOfObjectTableView->getFrozenTable()->verticalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);

    pProbaOfObjectTableView->horizontalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);

    // привязка обработчика выбора элемента в таблице проб объекта
    QObject :: connect (pProbaOfObjectTableView->selectionModel(), SIGNAL(currentChanged(const QModelIndex &, const QModelIndex &)), this, SLOT(SlotProbaOfObjectCurrentChanged()));
    QObject :: connect (pProbaOfObjectTableView,                   SIGNAL(SignalMouseClicked                                    ()), this, SLOT(SlotProbaOfObjectCurrentChanged()));

    pProbaOfObjectTableView->setStyle (new Style);
    pProbaOfObjectTableView->getFrozenTable()->setStyle (new Style);

    pTableHeaderStyle  = pProbaOfObjectTableView->horizontalHeader()->style();
    pTableHeaderWidget = pProbaOfObjectTableView->horizontalHeader();

    // установка делегата для отображения 0-й строки, в которой содержатся номера столбцов
    ColNumberDelegate *p_col_number_delegate = new ColNumberDelegate (pProbaOfObjectTableView);
    pProbaOfObjectTableView->                  setItemDelegateForRow (0, p_col_number_delegate);
    pProbaOfObjectTableView->getFrozenTable()->setItemDelegateForRow (0, p_col_number_delegate);

    // установка делегата combobox для выбора типа грунта
    GruntChoiceDelegate *p_grunt_delegate = new GruntChoiceDelegate (this);
    if (frozen_columns > 3)
        pProbaOfObjectTableView->getFrozenTable()->setItemDelegateForColumn (3, p_grunt_delegate); // вот собственно установка делегата в столбец "тип грунта"
    else
        pProbaOfObjectTableView                  ->setItemDelegateForColumn (3, p_grunt_delegate); // вот собственно установка делегата в столбец "тип грунта"

    pProbaOfObjectTableView->getFrozenTable()->setSelectionMode (pProbaOfObjectTableView->selectionMode());

    // скрытие столбца E при пасчёте Fi, C и столбцов Fi, C при расчёте E
    int col_offset = 4;
    pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colPRS3_FC_E, true );
    pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colPRS3_E_FI, true );
    pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colPRS3_E_C , true );

    if (HideFlag_PRS3_NonCombined) ///< флаг, позволяющий скрыть в ведомостях столбцы, относящиеся к компрессионному сжатию
    {
        for (int tmp_col = (col_offset + TProbaOfObjectModel::colPRS3_FIRST); tmp_col <= (col_offset + TProbaOfObjectModel::colPRS3_DILATAN); tmp_col++)
        {
            pProbaOfObjectTableView->setColumnHidden (tmp_col, true );
        }
    }

    if (HideFlag_CMPRS) ///< флаг, позволяющий скрыть в ведомостях столбцы, относящиеся к компрессионному сжатию
    {
        pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colCMPRS_EOED   , true );
        pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colCMPRS_EOEDREF, true );
        pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colCMPRS_EK     , true );
        pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colCMPRS_M      , true );
    }
}

/*------------------------------------------------------------------*/
/* Создание таблицы с многоуровневым заголовком и замороженными     */
/* (непрокручиваемыми) столбцами для отображения модели             */
/* ProbaOfSkvazhina                                                 */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: TableViewProbaOfSkvazhinaMake ()
{
    int frozen_columns = 4;

    // !!!ATT!!! в данной функции содержится много повторений и различного
    //           избыточного кода. Это связано с тем, что используемый
    //           сторонний класс QgebComplexTableView не всегда срабатывает
    //           так, как предполагалось. Соответственно, весь шаманский код,
    //           находящийся ниже и полученный опытным путём, позволяет
    //           устойчиво получать от QgebComplexTableView нужный результат

    // таблица с иерархическим заголовком Proba
    // если таблица уже существовала, то она сначала удаляется
    if (pProbaOfSkvazhinaTableView != (QgebComplexTableView *)0)
    {
        pProbaOfSkvazhinaTableView->saveStateTable (TABLE_HEADER_SETTINGS_PROBA_OF_SKVAZHINA);
        delete pProbaOfSkvazhinaTableView;
        pProbaOfSkvazhinaTableView = 0;
        pProbaOfSkvazhinaHeaderModel = 0;
    }
    // если модель заголовка уже существовала, то она сначала удаляется
    if (pProbaOfSkvazhinaHeaderModel != (QStandardItemModel *)0)
    {
        delete pProbaOfSkvazhinaHeaderModel;
        pProbaOfSkvazhinaHeaderModel = 0;
    }


    // создаем модель заголовка
    pProbaOfSkvazhinaHeaderModel = new QStandardItemModel;
    // вызываем функцию формирования заголовка
//  BuildIerarchialHeaderForModelProbaOfSkvazhina (*pProbaOfSkvazhinaHeaderModel);
    TProbaOfObjectModel :: BuildIerarchialHeader (*pProbaOfSkvazhinaHeaderModel);

    // создаем таблицу
    pProbaOfSkvazhinaTableView = new QgebComplexTableView (this);
    pProbaOfSkvazhinaTableView->setObjectName ("pProbaOfSkvazhinaTableView");  //объектное имя таблицы
    pProbaOfSkvazhinaTableView->setVisible (true);
//  pProbaOfSkvazhinaTableView->setSortingEnabled (true);
    pProbaOfSkvazhinaTableView->setSortingEnabled (false);
    // передаем в таблицу модель заголовка (должна быть передана до установки непрокручиваемых колонок)
    pProbaOfSkvazhinaTableView->setHeaderModel (pProbaOfSkvazhinaHeaderModel);

    pProbaOfSkvazhinaTableView->verticalHeader()->hide ();

    // устанавливаем временную модель данных !!!ATT!!! вряд ли это требуется, но пока без этого не работает
    QStandardItemModel * stm = new QStandardItemModel;
    pProbaOfSkvazhinaTableView->setModel(stm);

    //устанавливаем значения выравнивания в колонках при представлении таблицы на печати и в HTML файле
//  pTableViewProba->setAlignColumn  (alignColumnText );
//  pTableViewProba->setVAlignColumn (valignColumnText);

    // делаем левые колонки не прокручиваемыми
    pProbaOfSkvazhinaTableView->setFrozenColumn (frozen_columns); // число - это количество зафиксированных колонок

    // запрет переносов слов
    pProbaOfSkvazhinaTableView->setWordWrap (false);
    // Разрешаем выделение строк
    pProbaOfSkvazhinaTableView->setSelectionBehavior (QAbstractItemView::SelectRows);
    // Устанавливаем режим выделения лишь одной строки в таблице
    pProbaOfSkvazhinaTableView->setSelectionMode (QAbstractItemView::SingleSelection);

    //разрешаем в случае необходимости горизонтальную и вертикальную прокрутку
    pProbaOfSkvazhinaTableView->setHorizontalScrollBarPolicy (Qt::ScrollBarAsNeeded);
    pProbaOfSkvazhinaTableView->setVerticalScrollBarPolicy   (Qt::ScrollBarAsNeeded);

    //восстанавливаем сохраненные значения
//  pProbaOfSkvazhinaTableView->restoreStateTable (TABLE_HEADER_SETTINGS_PROBA_OF_SKVAZHINA);

    //размещаем таблицу
    QHBoxLayout *p_layout = (QHBoxLayout*) (ui->groupBoxSkvazhinaTables->layout());
    p_layout->insertWidget (0, pProbaOfSkvazhinaTableView, 5, 0);

    // устанавливаем модель данных
    pProbaOfSkvazhinaTableView->setHeaderModel (pProbaOfSkvazhinaHeaderModel);
    // восстанавливаем сохраненные значения
    pProbaOfSkvazhinaTableView->restoreStateTable (TABLE_HEADER_SETTINGS_PROBA_OF_SKVAZHINA);

//  pProbaOfSkvazhinaTableView->setModel (DataBase.GetpModelProba ());
//  pProbaOfSkvazhinaTableView->setModel (pProbaSelectPlugin->GetpTreeModel ());
    pProbaOfSkvazhinaTableView->setModel (pProbaOfSkvazhinaModel);

    // делаем левые колонки не прокручиваемыми
    pProbaOfSkvazhinaTableView->setFrozenColumn (frozen_columns); // число - это количество зафиксированных колонок

    // пример синхронизации представления прокручиваемой и не прокручиваемой таблицы
    // устанавливаем для вертикального заголовка изменение высоты в зависимости от данных
    pProbaOfSkvazhinaTableView->verticalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);
    //получаем не прокручиваемую ячейку и устанавливаем для ее вертикального заголовка изменение высоты в зависимости от данных
    pProbaOfSkvazhinaTableView->getFrozenTable()->verticalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);

    pProbaOfSkvazhinaTableView->horizontalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);

    // привязка обработчика выбора элемента в совмещённой таблице пробы/образцов
    QObject :: connect (pProbaOfSkvazhinaTableView->selectionModel(), SIGNAL(currentChanged(const QModelIndex &, const QModelIndex &)), this, SLOT(SlotProbaOfSkvazhinaCurrentChanged()));
    QObject :: connect (pProbaOfSkvazhinaTableView,                   SIGNAL(SignalMouseClicked                                    ()), this, SLOT(SlotProbaOfSkvazhinaCurrentChanged()));

    pProbaOfSkvazhinaTableView->setStyle (new Style);
    pProbaOfSkvazhinaTableView->getFrozenTable()->setStyle (new Style);

    pTableHeaderStyle  = pProbaOfSkvazhinaTableView->horizontalHeader()->style();
    pTableHeaderWidget = pProbaOfSkvazhinaTableView->horizontalHeader();

    // установка делегата для отображения 0-й строки, в которой содержатся номера столбцов
    ColNumberDelegate *p_col_number_delegate = new ColNumberDelegate (pProbaOfSkvazhinaTableView);
    pProbaOfSkvazhinaTableView->                  setItemDelegateForRow (0, p_col_number_delegate);
    pProbaOfSkvazhinaTableView->getFrozenTable()->setItemDelegateForRow (0, p_col_number_delegate);

    // установка делегата combobox для выбора типа грунта
    GruntChoiceDelegate *p_grunt_delegate = new GruntChoiceDelegate (this);
    if (frozen_columns > 3)
        pProbaOfSkvazhinaTableView->getFrozenTable()->setItemDelegateForColumn (3, p_grunt_delegate); // вот собственно установка делегата в столбец "тип грунта"
    else
        pProbaOfSkvazhinaTableView                  ->setItemDelegateForColumn (3, p_grunt_delegate); // вот собственно установка делегата в столбец "тип грунта"

    pProbaOfSkvazhinaTableView->getFrozenTable()->setSelectionMode (pProbaOfSkvazhinaTableView->selectionMode());

    // скрытие столбца E при пасчёте Fi, C и столбцов Fi, C при расчёте E
    int col_offset = 4;
    pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colPRS3_FC_E, true );
    pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colPRS3_E_FI, true );
    pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colPRS3_E_C , true );

    if (HideFlag_PRS3_NonCombined) ///< флаг, позволяющий скрыть в ведомостях столбцы, относящиеся к компрессионному сжатию
    {
        for (int tmp_col = (col_offset + TProbaOfSkvazhinaModel::colPRS3_FIRST); tmp_col <= (col_offset + TProbaOfSkvazhinaModel::colPRS3_DILATAN); tmp_col++)
        {
            pProbaOfSkvazhinaTableView->setColumnHidden (tmp_col, true );
        }
    }

    if (HideFlag_CMPRS) ///< флаг, позволяющий скрыть в ведомостях столбцы, относящиеся к компрессионному сжатию
    {
        pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colCMPRS_EOED   , true );
        pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colCMPRS_EOEDREF, true );
        pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colCMPRS_EK     , true );
        pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colCMPRS_M      , true );
    }
}

/*------------------------------------------------------------------*/
/* Создание таблицы с многоуровневым заголовком и замороженными     */
/* (непрокручиваемыми) столбцами для отображения модели ProbaData   */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: TableViewProbaDataMake ()
{
    int frozen_columns = 2;

    // !!!ATT!!! в данной функции содержится много повторений и различного
    //           избыточного кода. Это связано с тем, что используемый
    //           сторонний класс QgebComplexTableView не всегда срабатывает
    //           так, как предполагалось. Соответственно, весь шаманский код,
    //           находящийся ниже и полученный опытным путём, позволяет
    //           устойчиво получать от QgebComplexTableView нужный результат

    // таблица с иерархическим заголовком Proba
    // если таблица уже существовала, то она сначала удаляется
    if (pProbaDataTableView != (QgebComplexTableView *)0)
//  if (pProbaDataTableView != (TProbaDataTableView *)0)
    {
        pProbaDataTableView->saveStateTable (TABLE_HEADER_SETTINGS_PROBA_DATA);
        delete pProbaDataTableView;
        pProbaDataTableView = 0;
        pProbaDataHeaderModel = 0;
    }
    // если модель заголовка уже существовала, то она сначала удаляется
    if (pProbaDataHeaderModel != (QStandardItemModel *)0)
    {
//      delete pProbaDataHeaderModel;
        pProbaDataHeaderModel = 0;
    }


    // создаем модель заголовка
//  pProbaDataHeaderModel = pMainObject->GetProbaDataHeader ();
    pProbaDataHeaderModel = new QStandardItemModel;
    // вызываем функцию формирования заголовка
//  BuildIerarchialHeaderForModelProbaData (*pProbaDataHeaderModel);
    TProbaDataModel :: BuildIerarchialHeader (*pProbaDataHeaderModel);


    // создаем таблицу
    pProbaDataTableView = new QgebComplexTableView (this);
//  pProbaDataTableView = new TProbaDataTableView  (this);
    pProbaDataTableView->setObjectName ("pProbaDataTableView");  //объектное имя таблицы
    pProbaDataTableView->setVisible (true);
//  pProbaDataTableView->setSortingEnabled (true);
    pProbaDataTableView->setSortingEnabled (false);
    // передаем в таблицу модель заголовка (должна быть передана до установки непрокручиваемых колонок)
//  pProbaDataTableView->setHeaderModel (pProbaDataHeaderModel);
    pProbaDataTableView->setHeaderModel (pProbaDataHeaderModel);

    pProbaDataTableView->verticalHeader()->hide ();

    // устанавливаем временную модель данных !!!ATT!!! вряд ли это требуется, но пока без этого не работает
    QStandardItemModel * stm = new QStandardItemModel;
    pProbaDataTableView->setModel(stm);

    //устанавливаем значения выравнивания в колонках при представлении таблицы на печати и в HTML файле
//  pTableViewProba->setAlignColumn  (alignColumnText );
//  pTableViewProba->setVAlignColumn (valignColumnText);

    // делаем левые колонки не прокручиваемыми
    pProbaDataTableView->setFrozenColumn (frozen_columns); // число - это количество зафиксированных колонок

    // запрет переносов слов
    pProbaDataTableView->setWordWrap (false);
    // Разрешаем выделение строк
    pProbaDataTableView->setSelectionBehavior (QAbstractItemView::SelectRows);
    // Устанавливаем режим выделения лишь одной строки в таблице
    pProbaDataTableView->setSelectionMode (QAbstractItemView::SingleSelection);

    //разрешаем в случае необходимости горизонтальную и вертикальную прокрутку
    pProbaDataTableView->setHorizontalScrollBarPolicy (Qt::ScrollBarAsNeeded);
    pProbaDataTableView->setVerticalScrollBarPolicy   (Qt::ScrollBarAsNeeded);

    //восстанавливаем сохраненные значения
//  pProbaDataTableView->restoreStateTable (TABLE_HEADER_SETTINGS_PROBA_DATA);

    //размещаем таблицу
//  ui->groupBoxObrazcy->layout()->addWidget (pTableViewProba);
    QLayout *p_layout = (QLayout*) (ui->groupBoxProbaTables->layout());
//  p_layout->insertWidget (0, pProbaDataTableView, 5, 0);
    p_layout->addWidget (pProbaDataTableView);

    // устанавливаем модель данных
    pProbaDataTableView->setHeaderModel (pProbaDataHeaderModel);
    // восстанавливаем сохраненные значения
    pProbaDataTableView->restoreStateTable (TABLE_HEADER_SETTINGS_PROBA_DATA);

    pProbaDataTableView->setModel (pProbaDataModel);

    // делаем левые колонки не прокручиваемыми
    pProbaDataTableView->setFrozenColumn (frozen_columns); // число - это количество зафиксированных колонок
/*
    // разрешаем в случае необходимости горизонтальную и вертикальную прокрутку
    pProbaDataTableView->setHorizontalScrollBarPolicy (Qt::ScrollBarAsNeeded);
    pProbaDataTableView->setVerticalScrollBarPolicy   (Qt::ScrollBarAsNeeded);

    // !!!ATT!!! повторное восстановление ширины колонок (без этого оно почему-то сбрасывается)
    pProbaDataTableView->restoreStateTable (TABLE_HEADER_SETTINGS_PROBA_DATA);

    pProbaDataTableView->setFrozenColumn (frozen_columns); // число - это количество зафиксированных колонок
*/
    // пример синхронизации представления прокручиваемой и не прокручиваемой таблицы
    // устанавливаем для вертикального заголовка изменение высоты в зависимости от данных
    pProbaDataTableView->verticalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);
    //получаем не прокручиваемую ячейку и устанавливаем для ее вертикального заголовка изменение высоты в зависимости от данных
    pProbaDataTableView->getFrozenTable()->verticalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);

    pProbaDataTableView->horizontalHeader()->setSectionResizeMode (QHeaderView::ResizeToContents);

    // привязка обработчика выбора элемента в совмещённой таблице пробы/образцов
//  QObject :: connect (pProbaDataTableView->selectionModel(), SIGNAL(currentChanged(const QModelIndex &, const QModelIndex &)), this, SLOT(SlotProbaDataCurrentChanged()));
    QObject :: connect (pProbaDataTableView->selectionModel(), SIGNAL(currentChanged(const QModelIndex &, const QModelIndex &)), this, SLOT(SlotProbaDataCurrentChanged(const QModelIndex &, const QModelIndex &)));

    pProbaDataTableView->setStyle (new Style);
    pProbaDataTableView->getFrozenTable()->setStyle (new Style);

    pTableHeaderStyle  = pProbaDataTableView->horizontalHeader()->style();
    pTableHeaderWidget = pProbaDataTableView->horizontalHeader();

    // установка делегата для отображения 0-й строки, в которой содержатся номера столбцов
    ColNumberDelegate *p_col_number_delegate = new ColNumberDelegate (pProbaDataTableView);
    pProbaDataTableView->                  setItemDelegateForRow (0, p_col_number_delegate);
    pProbaDataTableView->getFrozenTable()->setItemDelegateForRow (0, p_col_number_delegate);

    // установка делегата combobox для выбора типа грунта
    GruntChoiceDelegate *p_grunt_delegate = new GruntChoiceDelegate (this);
    if (frozen_columns > 2)
        pProbaDataTableView->getFrozenTable()->setItemDelegateForColumn (2, p_grunt_delegate); // вот собственно установка делегата в столбец "тип грунта"
    else
        pProbaDataTableView                  ->setItemDelegateForColumn (2, p_grunt_delegate); // вот собственно установка делегата в столбец "тип грунта"

    NumpadSpinBoxDelegate *p_spinbox_delegate = new NumpadSpinBoxDelegate (this);
    int first_experiment_data_col = pProbaDataModel->data(QModelIndex(), pdrltypeFIRST_EXPERIMENT_DATA_COLUMN).toInt();
    for (int i=frozen_columns+1; i<first_experiment_data_col; i++) pProbaDataTableView->setItemDelegateForColumn (i, p_spinbox_delegate);

    DeepEditSpinBoxDelegate *p_deep_edit_delegate = new DeepEditSpinBoxDelegate (this);
    if (frozen_columns > 1)
        pProbaDataTableView->getFrozenTable()->setItemDelegateForColumn (1, p_deep_edit_delegate);
    else
        pProbaDataTableView                  ->setItemDelegateForColumn (1, p_deep_edit_delegate);

    ProbaNameEditDelegate *p_proba_name_edit_delegate = new ProbaNameEditDelegate (this);
    if (frozen_columns > 0)
        pProbaDataTableView->getFrozenTable()->setItemDelegateForColumn (0, p_proba_name_edit_delegate);
    else
        pProbaDataTableView                  ->setItemDelegateForColumn (0, p_proba_name_edit_delegate);

    // установка дополнительного обработчика события выбора ячейки, который
    // учитывает, что в таблице есть непрокручиваемая часть и что в таблице
    // есть строки, не предназначенные для навигации
//  QObject :: connect (pProbaDataTableView->selectionModel(), SIGNAL(currentChanged(QModelIndex const&,QModelIndex const&)), this, SLOT(SlotProbaDataCurrentControl(QModelIndex const&,QModelIndex const&)));
//  QObject :: connect (pProbaDataTableView                  , SIGNAL(currentChanged(QModelIndex const&,QModelIndex const&)), this, SLOT(SlotProbaDataCurrentControl(QModelIndex const&,QModelIndex const&)));

    pProbaDataTableView->getFrozenTable()->setSelectionMode (pProbaDataTableView->selectionMode());

    // установка контекстного меню для ячеек, связанных с данными экспериментов
    pProbaDataTableView->setContextMenuPolicy (Qt::CustomContextMenu);
    QObject :: connect (pProbaDataTableView, SIGNAL(customContextMenuRequested(const QPoint &)),
                        this,
                        SLOT(SlotProbaDataContextMenu()));
    QObject :: connect (pProbaDataTableView, SIGNAL(SignalMouseDoubleClicked()), this, SLOT(SlotProbaDataDoubleClickAction()));
//  QObject :: connect (pProbaDataTableView, SIGNAL(SignalMouseClicked      ()), this, SLOT(SlotProbaDataContextMenu()));

//  pProbaDataTableView->setEditTriggers (QAbstractItemView::AllEditTriggers);

    // скрытие столбца E при пасчёте Fi, C и столбцов Fi, C при расчёте E
    int col_offset = 6;
    pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colPRS3_FC_E, true );
    pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colPRS3_E_C , true );
    pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colPRS3_E_FI, true );

    if (HideFlag_PRS3_NonCombined) ///< флаг, позволяющий скрыть в ведомостях столбцы, относящиеся к трёхосному сжатию (старый вариант). Останется только новый трёхосный - комбинированный
    {
        for (int tmp_col = (col_offset + TProbaDataModel::colPRS3_FIRST); tmp_col <= (col_offset + TProbaDataModel::colPRS3_DILATAN); tmp_col++)
        {
            pProbaDataTableView->setColumnHidden (tmp_col, true );
        }
    }

    if (HideFlag_CMPRS) ///< флаг, позволяющий скрыть в ведомостях столбцы, относящиеся к компрессионному сжатию
    {
        pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colCMPRS_EOED   , true );
        pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colCMPRS_EOEDREF, true );
        pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colCMPRS_EK     , true );
        pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colCMPRS_M      , true );
    }
}

/*------------------------------------------------------------------*/
/*              контекстное меню для таблицы ProbaData              */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotProbaDataContextMenu ()
{
//  Q_UNUSED (Point)

    QMenu menu (this);
    bool need_menu = false;

    // Находим индекс
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();

    // Определяем тип выбранной ячейки
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if ((row_type != pdrectypePROBA) && (row_type != pdrectypeOBRAZEC)) return;
    int first_experiment_data_col = pProbaDataModel->data(QModelIndex(), pdrltypeFIRST_EXPERIMENT_DATA_COLUMN).toInt();
    if (index.column() < first_experiment_data_col) return;

    // считываем содержимое ячейки и формируем соответствующее ей контекстное меню
    QString text = pProbaDataModel->data (index).toString ();
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba   proba  ;
    TDBTableRecordObrazec obrazec;

    QString selected_param_name = pProbaDataModel->data (index, pdrltypePARAM_SHORT_NAME).toString ();

    if (row_type == pdrectypeOBRAZEC)
    {
        obrazec = v.value <TDBTableRecordObrazec> ();

        if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool())
        {
            need_menu = true;

//          if (!obrazec.PRS3_IS_EXPERIMENT_DATA)
            if (!obrazec.PRS3_IS_EXPERIMENT_DATA ())
            {
                // меню полей образцов, для которых нет данных экспериментов
                menu.addAction (QIcon(":/PICS/Add_m.png" ), "Импорт данных эксперимента"  , this, SLOT(SlotImportDataOfExperiment_Prs3  ()));
            }
            else if ((obrazec.USED_IN_PROC_PRS3_FCE) || (obrazec.USED_IN_PROC_PRS3_FC) || (obrazec.USED_IN_PROC_PRS3_E) || (obrazec.USED_IN_PROC_PRS3_CU))
//          else if (obrazec.USED_IN_PROC_PRS3)
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_Prs3    ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_Prs3  ()));
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_Prs3    ()));
                menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка описания эксперимента", this, SLOT(SlotCorrectDataOfExperiment_Prs3 ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_Prs3  ()));
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool())
        {
            need_menu = true;

//          if (!obrazec.CMPRS_IS_EXPERIMENT_DATA)
            if (!obrazec.CMPRS_IS_EXPERIMENT_DATA ())
            {
                // меню полей образцов, для которых нет данных экспериментов
                menu.addAction (QIcon(":/PICS/Add_m.png" ), "Импорт данных эксперимента"  , this, SLOT(SlotImportDataOfExperiment_Cmprs  ()));
            }
            else if ((obrazec.USED_IN_PROC_CMPRS))
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_Cmprs    ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_Cmprs  ()));
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_Cmprs    ()));
                menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка описания эксперимента", this, SLOT(SlotCorrectDataOfExperiment_Cmprs ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_Cmprs  ()));
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool())
        {
            need_menu = true;

//          if (!obrazec.SHEAR_IS_EXPERIMENT_DATA)
            if (!obrazec.SHEAR_IS_EXPERIMENT_DATA ())
            {
                // меню полей образцов, для которых нет данных экспериментов
                menu.addAction (QIcon(":/PICS/Add_m.png" ), "Импорт данных эксперимента"  , this, SLOT(SlotImportDataOfExperiment_Shear  ()));
            }
            else if ((obrazec.USED_IN_PROC_SHEAR))
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_Shear    ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_Shear  ()));
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_Shear    ()));
                menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка описания эксперимента", this, SLOT(SlotCorrectDataOfExperiment_Shear ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_Shear  ()));
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool())
        {
            need_menu = true;

            if (!obrazec.FROZENCMPRS_IS_EXPERIMENT_DATA ())
            {
                // меню полей образцов, для которых нет данных экспериментов
                menu.addAction (QIcon(":/PICS/Add_m.png" ), "Импорт данных эксперимента"  , this, SLOT(SlotImportDataOfExperiment_FrozenCmprs  ()));
            }
            else if ((obrazec.USED_IN_PROC_FROZENCMPRS))
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_FrozenCmprs    ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_FrozenCmprs  ()));
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_FrozenCmprs    ()));
                menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка описания эксперимента", this, SLOT(SlotCorrectDataOfExperiment_FrozenCmprs ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_FrozenCmprs  ()));
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool())
        {
            need_menu = true;

            if (!obrazec.IS_EXPERIMENT_DATA_ByType (EXPERIMENT_TYPE_SHORTNAME_SLUMP))
            {
                // меню полей образцов, для которых нет данных экспериментов
                menu.addAction (QIcon(":/PICS/Add_m.png" ), "Импорт данных эксперимента"  , this, SLOT(SlotImportDataOfExperiment_Slump  ()));
            }
            else if ((obrazec.USED_IN_PROC.GetVal (EXPERIMENT_TYPE_SHORTNAME_SLUMP)))
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_Slump    ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_Slump  ()));
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                menu.addAction (QIcon(":/PICS/View_m.png"), "Просмотр данных эксперимента", this, SLOT(SlotViewDataOfExperiment_Slump    ()));
                menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка описания эксперимента", this, SLOT(SlotCorrectDataOfExperiment_Slump ()));
                menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление данных эксперимента", this, SLOT(SlotDeleteDataOfExperiment_Slump  ()));
            }
        }

    }
    else if (row_type == pdrectypePROBA)
    {
        if (!pMainObject->IsProcessingEnabled ())
        {
            pMainObject->ShowWrn ("Внимание! Обработка данных экспериментов\nв данной версии программы не предусмотрена");
            return;
        }

        proba = v.value <TDBTableRecordProba> ();

        QVariant              proc_data_var = pProbaDataModel->data (index, pdrltypeGET_PROCESS_DATA_OF_PROBA);
        TDBAllProcessOfProba  proc_data = proc_data_var.value <TDBAllProcessOfProba> ();
        if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool())
        {
            need_menu = true;

            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

            flag_processed = proc_data.IsProcess_ByParamName (selected_param_name);
            flag_reported  = proc_data.IsReport_ByParamName  (selected_param_name);

#ifdef __DELETED_FRAGMENT__
            if (0);

            else if (is_fce)
            {
//              if (proba.PRS3_FCE_ReportFileName != "")                                                                       flag_reported  = true ;
                if (proba.IsReported_Prs3_FCE ())                                                                              flag_reported  = true ;
            }
            else if (is_fc )
            {
//              if (proba.PRS3_FC_ReportFileName  != "")                                                                       flag_reported  = true ;
                if (proba.IsReported_Prs3_FC  ())                                                                              flag_reported  = true ;
            }
            else if (is_e  )
            {
//              if (proba.PRS3_E_ReportFileName   != "")                                                                       flag_reported  = true ;
                if (proba.IsReported_Prs3_E   ())                                                                              flag_reported  = true ;
            }
            else if (is_cu )
            {
                if (proba.IsReported_Prs3_CU  ())                                                                              flag_reported  = true ;
            }
#endif /*__DELETED_FRAGMENT__*/
            if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;

            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"        ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_Prs3_All ()));
//              if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Prs3_FC_E  ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Prs3_All   ()));
                menu.addAction (QIcon(":/PICS/report_view_m1.png"), "Просмотр отчёта", this, SLOT(SlotViewReportOfProcess_Prs3_All   ()));
                menu.addAction (QIcon(":/PICS/report_edit_m1.png"), "Правка отчёта"  , this, SLOT(SlotEditReportOfProcess_Prs3_All   ()));
                menu.addAction (QIcon(":/PICS/report_del_m1.png" ), "Удаление отчёта", this, SLOT(SlotDeleteReportOfProcess_Prs3_All ()));
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"        ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_Prs3_All ()));
//              if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка обработки эксперимента"  , this, SLOT(SlotCorrectProcessOfExperiment_Prs3_FC_E ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка обработки эксперимента"  , this, SLOT(SlotCorrectProcessOfExperiment_Prs3_All  ()));
//              if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Prs3_FC_E  ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Prs3_All   ()));
                menu.addAction (QIcon(":/PICS/report_add_m1.png" ), "Создать отчёт по обработке"     , this, SLOT(SlotMakeReportOfProcess_Prs3_All  ()));
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
//              if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Add_m.png" ), "Обработать данные экспериментов", this, SLOT(SlotMakeProcessOfExperiment_Prs3_FC_E()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Add_m.png" ), "Обработать данные экспериментов", this, SLOT(SlotMakeProcessOfExperiment_Prs3_All     ()));
                if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool())
                {
                    if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Add_m.png" ), "Обработать данные экспериментов (срез)", this, SLOT(SlotMakeProcessOfExperiment_Shear()));
                }
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool())
        {
            need_menu = true;

            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

            if (proba.IsReported_Cmprs()) flag_reported  = true ;
//          if ((proba.IsProcessed_Cmprs_EOED()) || (proba.IsProcessed_Cmprs_EOEDREF()) || (proba.IsProcessed_Cmprs_EK()) || (proba.IsProcessed_Cmprs_M())) flag_processed = true ;
            if ((proc_data.HasValue_CMPRS_EOED()) || (proc_data.HasValue_CMPRS_EOEDREF()) || (proc_data.HasValue_CMPRS_EK()) || (proc_data.HasValue_CMPRS_M())) flag_processed = true ;
            if (proba.CMPRS_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;

            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"        ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_Cmprs ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Cmprs  ()));
                menu.addAction (QIcon(":/PICS/report_view_m1.png"), "Просмотр отчёта", this, SLOT(SlotViewReportOfProcess_Cmprs   ()));
                menu.addAction (QIcon(":/PICS/report_edit_m1.png"), "Правка отчёта"  , this, SLOT(SlotEditReportOfProcess_Cmprs   ()));
                menu.addAction (QIcon(":/PICS/report_del_m1.png" ), "Удаление отчёта", this, SLOT(SlotDeleteReportOfProcess_Cmprs ()));
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"       ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_Cmprs ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка обработки эксперимента"  , this, SLOT(SlotCorrectProcessOfExperiment_Cmprs ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Cmprs  ()));
                menu.addAction (QIcon(":/PICS/report_add_m1.png" ), "Создать отчёт по обработке"    , this, SLOT(SlotMakeReportOfProcess_Cmprs  ()));
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Add_m.png" ), "Обработать данные экспериментов", this, SLOT(SlotMakeProcessOfExperiment_Cmprs    ()));
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool())
        {
            need_menu = true;

            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

            if (proba.IsReported_Shear()) flag_reported  = true ;
//          if ((proba.IsProcessed_Shear_Fi()) || (proba.IsProcessed_Shear_C())) flag_processed = true ;
            if ((proc_data.HasValue_SHEAR_FI()) || (proc_data.HasValue_SHEAR_C())) flag_processed = true ;
            if (proba.SHEAR_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;

            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"        ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_Shear ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Shear ()));
                menu.addAction (QIcon(":/PICS/report_view_m1.png"), "Просмотр отчёта", this, SLOT(SlotViewReportOfProcess_Shear   ()));
                menu.addAction (QIcon(":/PICS/report_edit_m1.png"), "Правка отчёта"  , this, SLOT(SlotEditReportOfProcess_Shear   ()));
                menu.addAction (QIcon(":/PICS/report_del_m1.png" ), "Удаление отчёта", this, SLOT(SlotDeleteReportOfProcess_Shear ()));
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"        ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_Shear ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка обработки эксперимента"  , this, SLOT(SlotCorrectProcessOfExperiment_Shear ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Shear  ()));
                menu.addAction (QIcon(":/PICS/report_add_m1.png" ), "Создать отчёт по обработке"     , this, SLOT(SlotMakeReportOfProcess_Shear  ()));
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Add_m.png" ), "Обработать данные экспериментов", this, SLOT(SlotMakeProcessOfExperiment_Shear    ()));
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool())
        {
            need_menu = true;

            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

            if (proba.IsReported_FrozenCmprs()) flag_reported  = true ;
            if ((proc_data.HasValue_FROZENCMPRS_EF ()) || (proc_data.HasValue_FROZENCMPRS_MF ()) || (proc_data.HasValue_FROZENCMPRS_KPORIST()) ||
                (proc_data.HasValue_FROZENCMPRS_ATH()) || (proc_data.HasValue_FROZENCMPRS_MTH()) || (proc_data.HasValue_FROZENCMPRS_ANY   ())) flag_processed = true ;
            if (proba.FROZENCMPRS_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;

            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"        ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_FrozenCmprs ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_FrozenCmprs  ()));
                menu.addAction (QIcon(":/PICS/report_view_m1.png"), "Просмотр отчёта", this, SLOT(SlotViewReportOfProcess_FrozenCmprs   ()));
                menu.addAction (QIcon(":/PICS/report_edit_m1.png"), "Правка отчёта"  , this, SLOT(SlotEditReportOfProcess_FrozenCmprs   ()));
                menu.addAction (QIcon(":/PICS/report_del_m1.png" ), "Удаление отчёта", this, SLOT(SlotDeleteReportOfProcess_FrozenCmprs ()));
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"        ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_FrozenCmprs ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка обработки эксперимента"  , this, SLOT(SlotCorrectProcessOfExperiment_FrozenCmprs ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_FrozenCmprs  ()));
                menu.addAction (QIcon(":/PICS/report_add_m1.png" ), "Создать отчёт по обработке"     , this, SLOT(SlotMakeReportOfProcess_FrozenCmprs  ()));
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Add_m.png" ), "Обработать данные экспериментов", this, SLOT(SlotMakeProcessOfExperiment_FrozenCmprs    ()));
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool())
        {
            need_menu = true;

            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

//          if (proba.IsReported_Slump()) flag_reported  = true ;
            if (proba.IsReported_ExpType (EXPERIMENT_TYPE_SHORTNAME_SLUMP)) flag_reported  = true ;
//          if ((proc_data.HasValue_SLUMP_EF ()) || (proc_data.HasValue_SLUMP_MF ()) || (proc_data.HasValue_SLUMP_KPORIST()) ||
//              (proc_data.HasValue_SLUMP_ATH()) || (proc_data.HasValue_SLUMP_MTH()) || (proc_data.HasValue_SLUMP_ANY   ())) flag_processed = true ;
            if (proc_data.HasValue_SLUMP_ANY ()) flag_processed = true ;
//          if (proba.SLUMP_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
            if (proba.EXPERIMENT_DATA_CNT.GetVal (EXPERIMENT_TYPE_SHORTNAME_SLUMP) > 0) flag_exp_data = true;

            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"        ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_Slump ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Slump  ()));
                menu.addAction (QIcon(":/PICS/report_view_m1.png"), "Просмотр отчёта", this, SLOT(SlotViewReportOfProcess_Slump   ()));
                menu.addAction (QIcon(":/PICS/report_edit_m1.png"), "Правка отчёта"  , this, SLOT(SlotEditReportOfProcess_Slump   ()));
                menu.addAction (QIcon(":/PICS/report_del_m1.png" ), "Удаление отчёта", this, SLOT(SlotDeleteReportOfProcess_Slump ()));
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
                menu.addAction (QIcon(":/PICS/View_m.png"        ), "Просмотр обработки эксперимента", this, SLOT(SlotViewProcessOfExperiment_Slump ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Edit_m.png"), "Правка обработки эксперимента"  , this, SLOT(SlotCorrectProcessOfExperiment_Slump ()));
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Del_m.png" ), "Удаление обработки эксперимента", this, SLOT(SlotDeleteProcessOfExperiment_Slump  ()));
                menu.addAction (QIcon(":/PICS/report_add_m1.png" ), "Создать отчёт по обработке"     , this, SLOT(SlotMakeReportOfProcess_Slump  ()));
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
                if (pMainObject->IsProcessingEnabled()) menu.addAction (QIcon(":/PICS/Add_m.png" ), "Обработать данные экспериментов", this, SLOT(SlotMakeProcessOfExperiment_Slump    ()));
            }
        }

    }

    if (need_menu) menu.exec (QCursor::pos());
}
/*------------------------------------------------------------------*/
/*         действия по двойному щелчку для таблицы ProbaData        */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotProbaDataDoubleClickAction ()
{
    // Находим индекс
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();

    // Определяем тип выбранной ячейки
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if ((row_type != pdrectypePROBA) && (row_type != pdrectypeOBRAZEC)) return;
    int first_experiment_data_col = pProbaDataModel->data(QModelIndex(), pdrltypeFIRST_EXPERIMENT_DATA_COLUMN).toInt();
    if (index.column() < first_experiment_data_col) return;

    // считываем содержимое ячейки и формируем соответствующее ей контекстное меню
    QString text = pProbaDataModel->data (index).toString ();
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba   proba  ;
    TDBTableRecordObrazec obrazec;

    bool is_fce = false;
    bool is_fc  = false;
    bool is_e   = false;
    bool is_cu  = false;
    if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool())
    {
        is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
        is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
        is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
        is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();
    }

    QString selected_param_name = pProbaDataModel->data (index, pdrltypePARAM_SHORT_NAME).toString ();

    if (row_type == pdrectypeOBRAZEC)
    {
        obrazec = v.value <TDBTableRecordObrazec> ();

        if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool())
        {
//          if (!obrazec.PRS3_IS_EXPERIMENT_DATA)
            if (!obrazec.PRS3_IS_EXPERIMENT_DATA ())
            {
                // действие для образцов, для которых нет данных экспериментов
                SlotImportDataOfExperiment_Prs3  (); // "Импорт данных эксперимента"
            }
            else if ((obrazec.USED_IN_PROC_PRS3_FCE) || (obrazec.USED_IN_PROC_PRS3_FC) || (obrazec.USED_IN_PROC_PRS3_E))
//          else if (obrazec.USED_IN_PROC_PRS3)
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                SlotViewDataOfExperiment_Prs3    (); // "Просмотр данных эксперимента"
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                SlotCorrectDataOfExperiment_Prs3 (); // "Правка описания эксперимента"
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool())
        {
//          if (!obrazec.CMPRS_IS_EXPERIMENT_DATA)
            if (!obrazec.CMPRS_IS_EXPERIMENT_DATA ())
            {
                // действие для образцов, для которых нет данных экспериментов
                SlotImportDataOfExperiment_Cmprs  (); // "Импорт данных эксперимента"
            }
            else if ((obrazec.USED_IN_PROC_CMPRS))
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                SlotViewDataOfExperiment_Cmprs    (); // "Просмотр данных эксперимента"
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                SlotCorrectDataOfExperiment_Cmprs (); // "Правка описания эксперимента"
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool())
        {
//          if (!obrazec.SHEAR_IS_EXPERIMENT_DATA)
            if (!obrazec.SHEAR_IS_EXPERIMENT_DATA ())
            {
                // действие для образцов, для которых нет данных экспериментов
                SlotImportDataOfExperiment_Shear  (); // "Импорт данных эксперимента"
            }
            else if ((obrazec.USED_IN_PROC_SHEAR))
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                SlotViewDataOfExperiment_Shear    (); // "Просмотр данных эксперимента"
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                SlotCorrectDataOfExperiment_Shear (); // "Правка описания эксперимента"
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool())
        {
            if (!obrazec.FROZENCMPRS_IS_EXPERIMENT_DATA ())
            {
                // действие для образцов, для которых нет данных экспериментов
                SlotImportDataOfExperiment_FrozenCmprs  (); // "Импорт данных эксперимента"
            }
            else if ((obrazec.USED_IN_PROC_FROZENCMPRS))
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                SlotViewDataOfExperiment_FrozenCmprs    (); // "Просмотр данных эксперимента"
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                SlotCorrectDataOfExperiment_FrozenCmprs (); // "Правка описания эксперимента"
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool())
        {
//          if (!obrazec.SLUMP_IS_EXPERIMENT_DATA ())
            if (!obrazec.IS_EXPERIMENT_DATA_ByType (EXPERIMENT_TYPE_SHORTNAME_SLUMP))
            {
                // действие для образцов, для которых нет данных экспериментов
                SlotImportDataOfExperiment_Slump  (); // "Импорт данных эксперимента"
            }
//          else if ((obrazec.USED_IN_PROC_SLUMP))
            else if ((obrazec.USED_IN_PROC.GetVal (EXPERIMENT_TYPE_SHORTNAME_SLUMP)))
            {
                // меню полей образцов, для которых есть данные экспериментов и обработка выполнена
                SlotViewDataOfExperiment_Slump    (); // "Просмотр данных эксперимента"
            }
            else
            {
                // меню полей образцов, для которых есть данные экспериментов, но обработка ещё не выполнена
                SlotCorrectDataOfExperiment_Slump (); // "Правка описания эксперимента"
            }
        }
    }
    else if (row_type == pdrectypePROBA)
    {
        if (!pMainObject->IsProcessingEnabled ())
        {
            pMainObject->ShowWrn ("Внимание! Обработка данных экспериментов\nв данной версии программы не предусмотрена");
            return;
        }

        proba = v.value <TDBTableRecordProba> ();

        QVariant              proc_data_var = pProbaDataModel->data (index, pdrltypeGET_PROCESS_DATA_OF_PROBA);
        TDBAllProcessOfProba  proc_data = proc_data_var.value <TDBAllProcessOfProba> ();

        if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool())
        {
            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

            bool flag_sel_prs3_param_processed = false;

            flag_processed = proc_data.IsProcess_ByParamName (selected_param_name);
            flag_reported  = proc_data.IsReport_ByParamName  (selected_param_name);


            // для трёхосного сжатия, где расчёт разных параметров производится в разных окнах,
            // имеет определять признак наличия расчёта для каждого конкретного параметра.
            if (flag_processed)
            {
                TDBTableProcess_Prs3 process_prs3 = proc_data.GetProcess_PRS3_ByParamName  (selected_param_name);

                if (0);

                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_FCE_FI          ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Fi        ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_FCE_C           ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_C         ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_FCE_E_E50       ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Old_E_E50 ();

                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_FC_FI           ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Fi        ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_FC_C            ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_C         ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_FC_E_E50        ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Old_E_E50 ();

                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_E_FI            ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Fi        ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_E_C             ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_C         ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_E_E_E50         ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Old_E_E50 ();

                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_CU_Old          ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Cu        ();

                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_FI              ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Fi        ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_C               ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_C         ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_E               ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Etangent  ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_E50             ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_E50       ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_EUR             ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Eur       ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_CU              ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Cu        ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_PUASSON         ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Puasson   ();
                else if (selected_param_name == PARAM_SHORT_NAME_PRS3_DILATAN         ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Dilatan   ();

                else if (selected_param_name == PARAM_SHORT_NAME_COMBINED_PRS3_FI     ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Fi        ();
                else if (selected_param_name == PARAM_SHORT_NAME_COMBINED_PRS3_C      ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_C         ();
                else if (selected_param_name == PARAM_SHORT_NAME_COMBINED_PRS3_E      ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Etangent  ();
                else if (selected_param_name == PARAM_SHORT_NAME_COMBINED_PRS3_E50    ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_E50       ();
                else if (selected_param_name == PARAM_SHORT_NAME_COMBINED_PRS3_EUR    ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Eur       ();
                else if (selected_param_name == PARAM_SHORT_NAME_COMBINED_PRS3_CU     ) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Cu        ();
                else if (selected_param_name == PARAM_SHORT_NAME_COMBINED_PRS3_PUASSON) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Puasson   ();
                else if (selected_param_name == PARAM_SHORT_NAME_COMBINED_PRS3_DILATAN) flag_sel_prs3_param_processed = process_prs3.IsProcessed_Dilatan   ();
            }

#ifdef __DELETED_FRAGMENT__

переделано 19.06.2020 г.

            if      (is_fce)
            {
                if (proba.PRS3_FCE_ReportFileName != "")                                                                       flag_reported  = true ;
                if ((proba.IsProcessed_Prs3_FCE_Fi()) || (proba.IsProcessed_Prs3_FCE_C()) || (proba.IsProcessed_Prs3_FCE_E())) flag_processed = true ;
            }
            else if (is_fc )
            {
                if (proba.PRS3_FC_ReportFileName  != "")                                                                       flag_reported  = true ;
                if ((proba.IsProcessed_Prs3_FC_Fi ()) || (proba.IsProcessed_Prs3_FC_C ()) || (proba.IsProcessed_Prs3_FC_E ())) flag_processed = true ;
            }
            else if (is_e  )
            {
                if (proba.PRS3_E_ReportFileName   != "")                                                                       flag_reported  = true ;
                if ((proba.IsProcessed_Prs3_E_Fi  ()) || (proba.IsProcessed_Prs3_E_C  ()) || (proba.IsProcessed_Prs3_E_E  ())) flag_processed = true ;
            }
            else if (is_cu )
            {
                if (proba.PRS3_CU_ReportFileName  != "")                                                                       flag_reported  = true ;
                if ((proba.IsProcessed_Prs3_CU    ())                                                                        ) flag_processed = true ;
            }
#endif /*__DELETED_FRAGMENT__*/

#ifdef __DELETED_FRAGMENT__
            if      (is_fce)
            {
                if (proba.IsReported_Prs3_FCE ())                                                                                     flag_reported  = true ;
                if ((proc_data.HasValue_PRS3_FCE_FI()) || (proc_data.HasValue_PRS3_FCE_C()) || (proc_data.HasValue_PRS3_FCE_E_E50())) flag_processed = true ;
            }
            else if (is_fc )
            {
                if (proba.IsReported_Prs3_FC  ())                                                                                     flag_reported  = true ;
                if ((proc_data.HasValue_PRS3_FC_FI()) || (proc_data.HasValue_PRS3_FC_C()) || (proc_data.HasValue_PRS3_FC_E_E50()))    flag_processed = true ;
            }
            else if (is_e  )
            {
                if (proba.IsReported_Prs3_E   ())                                                                                     flag_reported  = true ;
                if ((proc_data.HasValue_PRS3_E_FI()) || (proc_data.HasValue_PRS3_E_C()) || (proc_data.HasValue_PRS3_E_E_E50()))       flag_processed = true ;
            }
            else if (is_cu )
            {
                if (proba.IsReported_Prs3_CU  ())                                                                                     flag_reported  = true ;
                if ((proc_data.HasValue_PRS3_CU_Old())                                                                        )       flag_processed = true ;
            }
            if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
#endif /*__DELETED_FRAGMENT__*/

#ifdef __DELETED_FRAGMENT__
            if (0);

            else if (is_fce)
            {
                if (proba.IsReported_Prs3_FCE ()) flag_reported  = true ;
            }
            else if (is_fc )
            {
                if (proba.IsReported_Prs3_FC  ()) flag_reported  = true ;
            }
            else if (is_e  )
            {
                if (proba.IsReported_Prs3_E   ()) flag_reported  = true ;
            }
            else if (is_cu )
            {
                if (proba.IsReported_Prs3_CU  ()) flag_reported  = true ;
            }
#endif /*__DELETED_FRAGMENT__*/
            if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;


            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                SlotViewProcessOfExperiment_Prs3_All (); // "Просмотр обработки эксперимента"
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
//              SlotViewProcessOfExperiment_Prs3_All (); // "Просмотр обработки эксперимента"
                if (flag_sel_prs3_param_processed) SlotViewProcessOfExperiment_Prs3_All    (); // "Просмотр обработки эксперимента"
                else                               SlotCorrectProcessOfExperiment_Prs3_All (); // "Правка обработки эксперимента"
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
                if (pMainObject->IsProcessingEnabled()) SlotMakeProcessOfExperiment_Prs3_All (); // "Обработать данные экспериментов"
                else                                    SlotViewProcessOfExperiment_Prs3_All (); // "Просмотр обработки эксперимента"
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool())
        {
            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

            if (proba.IsReported_Cmprs()) flag_reported  = true ;
//          if ((proba.IsProcessed_Cmprs_EOED()) || (proba.IsProcessed_Cmprs_EOEDREF()) || (proba.IsProcessed_Cmprs_EK()) || (proba.IsProcessed_Cmprs_M())) flag_processed = true ;
            if ((proc_data.HasValue_CMPRS_EOED()) || (proc_data.HasValue_CMPRS_EOEDREF()) || (proc_data.HasValue_CMPRS_EK()) || (proc_data.HasValue_CMPRS_M())) flag_processed = true ;
            if (proba.CMPRS_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                SlotViewProcessOfExperiment_Cmprs (); // "Просмотр обработки эксперимента"
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
                SlotViewProcessOfExperiment_Cmprs (); // "Просмотр обработки эксперимента"
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
                if (pMainObject->IsProcessingEnabled()) SlotMakeProcessOfExperiment_Cmprs (); // "Обработать данные экспериментов"
                else                                    SlotViewProcessOfExperiment_Cmprs (); // "Просмотр обработки эксперимента"
            }

        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool())
        {
            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

            if (proba.IsReported_Shear()) flag_reported  = true ;
//          if ((proba.IsProcessed_Shear_Fi()) || (proba.IsProcessed_Shear_C())) flag_processed = true ;
            if ((proc_data.HasValue_SHEAR_FI()) || (proc_data.HasValue_SHEAR_C())) flag_processed = true ;
            if (proba.SHEAR_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;

            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                SlotViewProcessOfExperiment_Shear (); // "Просмотр обработки эксперимента"
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
                SlotViewProcessOfExperiment_Shear (); // "Просмотр обработки эксперимента"
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
                if (pMainObject->IsProcessingEnabled()) SlotMakeProcessOfExperiment_Shear (); // "Обработать данные экспериментов"
                else                                    SlotViewProcessOfExperiment_Shear (); // "Просмотр обработки эксперимента"
            }
        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool())
        {
            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

            if (proba.IsReported_FrozenCmprs()) flag_reported  = true ;
            if ((proc_data.HasValue_FROZENCMPRS_EF ()) || (proc_data.HasValue_FROZENCMPRS_MF ()) || (proc_data.HasValue_FROZENCMPRS_KPORIST()) ||
                (proc_data.HasValue_FROZENCMPRS_ATH()) || (proc_data.HasValue_FROZENCMPRS_MTH()) || (proc_data.HasValue_FROZENCMPRS_ANY   ())) flag_processed = true ;
            if (proba.FROZENCMPRS_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                SlotViewProcessOfExperiment_FrozenCmprs (); // "Просмотр обработки эксперимента"
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
                SlotViewProcessOfExperiment_FrozenCmprs (); // "Просмотр обработки эксперимента"
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
                if (pMainObject->IsProcessingEnabled()) SlotMakeProcessOfExperiment_FrozenCmprs (); // "Обработать данные экспериментов"
                else                                    SlotViewProcessOfExperiment_FrozenCmprs (); // "Просмотр обработки эксперимента"
            }

        }
        else if (pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool())
        {
            bool flag_reported  = false;
            bool flag_processed = false;
            bool flag_exp_data  = false;

//          if (proba.IsReported_Slump()) flag_reported  = true ;
            if (proba.IsReported_ExpType (EXPERIMENT_TYPE_SHORTNAME_SLUMP)) flag_reported  = true ;
//          if ((proc_data.HasValue_SLUMP_EF ()) || (proc_data.HasValue_SLUMP_MF ()) || (proc_data.HasValue_SLUMP_KPORIST()) ||
//              (proc_data.HasValue_SLUMP_ATH()) || (proc_data.HasValue_SLUMP_MTH()) || (proc_data.HasValue_SLUMP_ANY   ())) flag_processed = true ;
            if (proc_data.HasValue_SLUMP_ANY ()) flag_processed = true ;
//          if (proba.SLUMP_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
            if (proba.EXPERIMENT_DATA_CNT.GetVal (EXPERIMENT_TYPE_SHORTNAME_SLUMP) > 0) flag_exp_data = true;
            if (flag_reported)
            {
                // контекстное меню для случая, когда по данным уже создавался отчёт (можно только просматривать расчёты)
                SlotViewProcessOfExperiment_Slump (); // "Просмотр обработки эксперимента"
            }
            else if (flag_processed)
            {
                // контекстное меню для случая, когда по данным уже есть обработка, но отчёт ещё не создавался (можно просматривать править и удалять расчёты)
                SlotViewProcessOfExperiment_Slump (); // "Просмотр обработки эксперимента"
            }
            else if (flag_exp_data)
            {
                // контекстное меню для случая, когда данные уже есть, но обработка ещё не проводилась (можно только обрабатывать - создавать расчёты)
                if (pMainObject->IsProcessingEnabled()) SlotMakeProcessOfExperiment_Slump (); // "Обработать данные экспериментов"
                else                                    SlotViewProcessOfExperiment_Slump (); // "Просмотр обработки эксперимента"
            }

        }
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* добавление нового образца                                        */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: on_btnObrazecAdd_3_clicked()
{
/*  ----- вариант добавления методами древовидной модели  -----
 *  ----- сейчас не используется, так как принято решение -----
 *  ----- не показывать образцы в древовидной модели      -----

    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    QModelIndex           idx_main_new   ; // индекс добавленного элемента в основной модели
    QModelIndex           idx_main_parent; // индекс элемента (в основной модели), который будет Родительским для добавляемого

    if (!GetSelectedInTreeIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypePROBA)
    {
        idx_main_parent = idx_main;
        pMainObject->AddWithDialogObrazec (idx_main_parent, idx_main_new);
    }
    else if (item_type == trndtypeOBRAZEC)
    {
        idx_main_parent = idx_main.parent ();
        pMainObject->AddWithDialogObrazec (idx_main_parent, idx_main_new);
    }

//  pMainObject->ProbaDataModelRefresh (pProbaDataModel);
    pMainObject->ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
*/
    /* ----- вариант добавления образца напрямую через базу ----- */
    /* ----- данных, без использования древовидной модели   ----- */

    // проверка того, что указатель на DataManager задан
    if (pMainObject == 0) return;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return;

    QModelIndex           idx_main ; // индекс выделенного элемента в основной древовидной модели
    TDataBaseTreeNodeType item_type;
    if (!GetSelectedInTreeIdxMainAndType (idx_main, item_type)) return;
    if (item_type != trndtypePROBA)
    {
        pMainObject->ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E5A45");
        return;
    }

    TDBTableRecordObrazec rec;
    bool void_record_result = pMainObject->NewVoidRecordObrazec (idx_main, rec);
    if (!void_record_result)
    {
        pMainObject->ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E5A40");
        return;
    }

    // вызов диалога добавления элемента типа образец
    DBOneRecDialogObrazec dlg (this);
    dlg.setWindowTitle ("Образец");
    dlg.SetMainTitle ("Добавление образца");
    dlg.SetModeEdit ();
    dlg.SetData (&rec);

    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь подтвердил сохранение изменений, то
        // считываем отредактированную запись
        dlg.GetData (&rec);

        bool db_result;
        // создаём новую запись в базе данных
        db_result = pMainObject->DBAddRecObrazec (&rec);
        if (!db_result)
        {
            pMainObject->ShowErr ("Ошибка при добавлении записи!\nКод ошибки E5A41");
            return;
        }
        // запись структуры образца в базу данных
        db_result = pMainObject->DBUpdRecObrazec (&rec);
        if (!db_result)
        {
            pMainObject->ShowErr ("Ошибка при добавлении записи!\nКод ошибки E5A43");
            return;
        }
    }
//  pMainObject->ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
//  pProbaDataTableView->selectionModel()->setCurrentIndex (idx_proba, QItemSelectionModel::Select);
}
/*------------------------------------------------------------------*/
/* редактирование выбранного образца                                */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: on_btnObrazecEdit_3_clicked()
{
    // проверка того, что указатель на DataManager задан
    if (pMainObject == 0) return;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return;

    QModelIndex           idx_main ; // индекс выделенного элемента в основной древовидной модели
    TDataBaseTreeNodeType item_type;
    if (!GetSelectedInTreeIdxMainAndType (idx_main, item_type)) return;
    if (item_type != trndtypePROBA)
    {
        pMainObject->ShowErr ("Ошибка при редактировании записи!\nКод ошибки E5E45");
        return;
    }

//  QModelIndex idx_proba = pProbaDataTableView->selectionModel()->currentIndex ();
    QModelIndex idx_proba;
    QModelIndexList sel_indexes = pProbaDataTableView->selectionModel ()->selectedIndexes ();
    if (sel_indexes.count () <= 0)
    {
//      pMainObject->ShowErr ("Ошибка при редактировании записи!\nКод ошибки E5E42");
        pMainObject->ShowWrn ("Не выбран образец для редактирования\n");
        return;
    }
    idx_proba = sel_indexes [0];
    int type = pProbaDataModel->data (idx_proba, pdrltypeTYPE).toInt ();
    if (type != pdrectypeOBRAZEC)
    {
//      pMainObject->ShowErr ("Ошибка при редактировании записи!\nКод ошибки E5E41");
        pMainObject->ShowWrn ("Выбранный элемент не является образцом\n");
        return;
    }

    // считывание текущих значений для выделенной записи
    QVariant v = pProbaDataModel->data (idx_proba, pdrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordObrazec rec = v.value <TDBTableRecordObrazec> ();

    // запись текущих значений в диалог просмотра и его открытие
    DBOneRecDialogObrazec dlg (this);
    dlg.setWindowTitle ("Образец");
    dlg.SetMainTitle ("Редактирование данных образца");
    dlg.SetData (&rec);
    dlg.SetModeEdit ();
    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь подтвердил сохранение изменений, то
        // считываем отредактированную запись
        dlg.GetData (&rec);
        // и заносим её в базу данных
        v.setValue (rec);
        // запись структуры образца в базу данных
        bool db_result = pMainObject->DBUpdRecObrazec (&rec);
        if (!db_result)
        {
            pMainObject->ShowErr ("Ошибка при редактировании записи!\nКод ошибки E5E43");
            return;
        }
    }
//  pMainObject->ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (idx_proba, QItemSelectionModel::Select);
}
/*------------------------------------------------------------------*/
/* удаление выбранного образца                                      */
/*------------------------------------------------------------------*/

/// @todo !!!ATT!!! произвести унификацию всех подобных процедур, убрать
///                 дублирование. В частности, используемая здесь процедура
///                 удаления образца есть также в datamanager.cpp (да ещё
///                 и не одна).
///                 Нужно сделать чтобы реализация была только в datamanager,
///                 а здесь находился только вызов

void WidgetTwoPanels::on_btnObrazecDel_3_clicked()
{
    // проверка того, что указатель на DataManager задан
    if (pMainObject == 0) return;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return;

    QModelIndex           idx_main ; // индекс выделенного элемента в основной древовидной модели
    TDataBaseTreeNodeType item_type;
    if (!GetSelectedInTreeIdxMainAndType (idx_main, item_type)) return;
    if (item_type != trndtypePROBA)
    {
        pMainObject->ShowErr ("Ошибка при удалении записи!\nКод ошибки E5D45");
        return;
    }

//  QModelIndex idx_proba = pProbaDataTableView->selectionModel()->currentIndex ();
    QModelIndex idx_proba;
    QModelIndexList sel_indexes = pProbaDataTableView->selectionModel ()->selectedIndexes ();
    if (sel_indexes.count () <= 0)
    {
//      pMainObject->ShowErr ("Ошибка при редактировании записи!\nКод ошибки E5E42");
        pMainObject->ShowWrn ("Не выбран образец для удаления\n");
        return;
    }
    idx_proba = sel_indexes [0];
    int type = pProbaDataModel->data (idx_proba, pdrltypeTYPE).toInt ();
    if (type != pdrectypeOBRAZEC)
    {
//      pMainObject->ShowErr ("Ошибка при удалении записи!\nКод ошибки E5D41");
//      pMainObject->ShowWrn ("Не выбран образец для удаления\n");
        pMainObject->ShowWrn ("Выбранный элемент не является образцом\n");
        return;
    }

    // считывание текущих значений для выделенной записи
    QVariant v = pProbaDataModel->data (idx_proba, pdrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordObrazec rec = v.value <TDBTableRecordObrazec> ();

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Внимание!\nВы уверены, что хотите удалить данные образца \"" + QString::number(rec.OBRAZEC_NO) + "\" (дата эксперимента " + rec.DATE.toString() + ")" + "?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return;

    // предварительная проверка на наличие у образца данных эксперимента и на участие
    // образца (его данных) в расчётах/обработках
    QString force_query_text = "";
    pMainObject->NeedConfirmToDelete_Obrazec  (rec, force_query_text);

    // собственно удаление записи

    bool db_result = false;

    if (force_query_text != "")
    {
        // если есть причины, мешающие удалению образца, то делается запрос пользователю
        // на подтверждение "жёсткого" удаления. Если пользователь согласен, то
        // удаляется и сам образец и все ссылающиеся на него элементы

        force_query_text = force_query_text + "\nУдаление образца приведёт к удалению всех"    +
                                              "\nссылающихся на него данных/расчётов/отчётов." +
                                              "\nВсё равно удалить образец?";
        QMessageBox msgBox;
        msgBox.setText (force_query_text);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Critical);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return;

        db_result = pMainObject->DBForcedDelDataSinceObrazec (rec);
    }
    else
    {
        // если не нашлось причин, мешающих удалению образца, то он
        // просто удаляется
        db_result = pMainObject->DBDelRecObrazec (&rec);
    }

    // проверка результата удаления
    if (!db_result)
    {
        QString err_text = pMainObject->DBGetLastErrText ();
        if (err_text == "") err_text = "Ошибка при удалении записи!\nКод ошибки E5D43";
        pMainObject->ShowErr (err_text);
        return;
    }

//  pMainObject->ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
}
/*------------------------------------------------------------------*/
/*                                                                  */
/*------------------------------------------------------------------*/
bool WidgetTwoPanels :: GetSelectedInTreeIdxMainAndType (QModelIndex &IdxMain, TDataBaseTreeNodeType &Type)
{
    IdxMain = QModelIndex ();
    Type    = trndtypeROOT  ;

    // проверка того, что Plugin подключен
    if (pMainObject == 0) return false;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return false;
    // проверка того, что элемент отображения древовидной структуры выбран
    if (pMainTreeView == 0) return false;

    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy; // индекс выделенного элемента (отностися к Proxy-модели)
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();

    Q_UNUSED (p_mod_proxy)
    Q_UNUSED (idx_proxy)

    // смотрим, какой элемент древовидной структуры сейчас выбран.
    // Если ничего не выбрано, то производится выход
    idx_main  = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    if (!idx_main.isValid()) {/*ShowErr ("Ошибка E0V01"); */ return false;}
    item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();

    IdxMain = idx_main ;
    Type    = item_type;

    return true;
}
/*------------------------------------------------------------------*/
/* обработчик выбора элемента в таблице проб выбранного объекта     */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotProbaOfObjectCurrentChanged ()
{
    if (pProbaOfObjectTableView == 0) return;
    QModelIndex idx;
    QModelIndexList sel_indexes = pProbaOfObjectTableView->selectionModel ()->selectedIndexes ();
    if (sel_indexes.count () <= 0) return;
    idx = sel_indexes [0];
    if (!idx.isValid()) return;
    int proba_id = -1;

//  emit SignalCurrentChanged ();

    TProbaOfObjectNodeType item_type;
    item_type = (TProbaOfObjectNodeType) pProbaOfObjectModel->data (idx, porltypeTYPE).toInt ();

    // формирование сигналов о выборе элемента с передачей данных этого элемента
    if (item_type == porectypePROBA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = pProbaOfObjectModel->data (idx, porltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordProba rec = v.value<TDBTableRecordProba>();
        proba_id = rec.ID;
        emit SignalCurrChangedToProba (rec);
    }

    ProbaOfObjectButtonsShowHide ();

    WidgetTreeView *p_tree_view = static_cast <WidgetTreeView *> (pMainTreeView);
    p_tree_view->SelectProbaByID (proba_id);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: ProbaOfObjectButtonsShowHide ()
{
    // проверка наличия несохранённых изменений
    bool unsaved_changes = false;

    if (pProbaOfObjectModel) unsaved_changes = pProbaOfObjectModel->data (QModelIndex(), porltypeIS_CHANGED).toBool ();

    ui->btnProbaOfObjectSave  ->setVisible (unsaved_changes);
    ui->btnProbaOfObjectCancel->setVisible (unsaved_changes);

    // скрытие больших кнопок на правой панели (пока принято решение,
    // что большинство из них не нужны)
    ui->btnObjectEdit     ->setVisible (false);
    ui->btnSkvazhinaAdd_1 ->setVisible (false);
    ui->btnObjectAdd_1    ->setVisible (!unsaved_changes);
    ui->btnObjectDel_1    ->setVisible (false);
}

/*------------------------------------------------------------------*/
/* обработчик выбора элемента в таблице проб выбранной скважины     */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotProbaOfSkvazhinaCurrentChanged ()
{
    if (pProbaOfSkvazhinaTableView == 0) return;
    QModelIndex idx;
    QModelIndexList sel_indexes = pProbaOfSkvazhinaTableView->selectionModel ()->selectedIndexes ();
    if (sel_indexes.count () <= 0) return;
    idx = sel_indexes [0];
    if (!idx.isValid()) return;
    int proba_id = -1;

//  emit SignalCurrentChanged ();

    TProbaOfSkvazhinaNodeType item_type;
    item_type = (TProbaOfSkvazhinaNodeType) pProbaOfSkvazhinaModel->data (idx, psrltypeTYPE).toInt ();

    // формирование сигналов о выборе элемента с передачей данных этого элемента
    if (item_type == psrectypePROBA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = pProbaOfSkvazhinaModel->data (idx, psrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordProba rec = v.value<TDBTableRecordProba>();
        proba_id = rec.ID;
        emit SignalCurrChangedToProba (rec);
    }

    ProbaOfSkvazhinaButtonsShowHide ();

    WidgetTreeView *p_tree_view = static_cast <WidgetTreeView *> (pMainTreeView);
    p_tree_view->SelectProbaByID (proba_id);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: ProbaOfSkvazhinaButtonsShowHide ()
{
    // проверка наличия несохранённых изменений
    bool unsaved_changes = false;

    if (pProbaOfSkvazhinaModel) unsaved_changes = pProbaOfSkvazhinaModel->data (QModelIndex(), psrltypeIS_CHANGED).toBool ();

    ui->btnProbaOfSkvazhinaSave  ->setVisible (unsaved_changes);
    ui->btnProbaOfSkvazhinaCancel->setVisible (unsaved_changes);

    // скрытие больших кнопок на правой панели (пока принято решение,
    // что большинство из них не нужны)
    ui->btnSkvazhinaEdit  ->setVisible (false);
    ui->btnProbaAdd_2     ->setVisible (false);
    ui->btnSkvazhinaAdd_2 ->setVisible (false);
    ui->btnSkvazhinaDel_2 ->setVisible (false);
    ui->btnProbaEdit      ->setVisible (false);
}

/*------------------------------------------------------------------*/
/* обработчик выбора элемента в совмещённой таблице пробы/образцов  */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotProbaDataCurrentChanged ()
{
    if (pProbaDataTableView == 0) return;
/*
    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy; // индекс выделенного элемента (отностися к Proxy-модели)
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();

    // смотрим, какой элемент модели сейчас выбран
    // Если ничего не выбрано, то производится выход
    idx_proxy = ui->treeView->selectionModel()->currentIndex (); // индекс выбранного элемента в proxy-модели
    if (!idx_proxy.isValid())
    {
//      ShowWrn ("Не выбран элемент для редактирования!");
        return;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         // индекс выбранного элемента в основной модели данных
        if (!idx_main.isValid()) return; //{ShowErr ("Ошибка E0V01"); return;}
        item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
    }
*/
//  QModelIndex idx = pProbaDataTableView->selectionModel()->currentIndex ();
    QModelIndex idx;
    QModelIndexList sel_indexes = pProbaDataTableView->selectionModel ()->selectedIndexes ();
    if (sel_indexes.count () <= 0) return;
    idx = sel_indexes [0];
    if (!idx.isValid()) return;

//  emit SignalCurrentChanged ();

    TProbaDataNodeType item_type;
    item_type = (TProbaDataNodeType) pProbaDataModel->data (idx, pdrltypeTYPE).toInt ();

    // формирование сигналов о выборе элемента с передачей данных этого элемента
    if (item_type == pdrectypePROBA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = pProbaDataModel->data (idx, pdrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordProba rec = v.value<TDBTableRecordProba>();
        emit SignalCurrChangedToProba (rec);
    }
    else if (item_type == pdrectypeOBRAZEC)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = pProbaDataModel->data (idx, pdrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObrazec rec = v.value<TDBTableRecordObrazec>();
        emit SignalCurrChangedToObrazec (rec);
    }

    ProbaDataButtonsShowHide ();

}
/*------------------------------------------------------------------*/
/* обработчик выбора элемента в совмещённой таблице пробы/образцов  */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotProbaDataCurrentChanged (const QModelIndex & CurrIdx, const QModelIndex & PrevIdx)
{
    if (pProbaDataTableView == 0) return;

    QModelIndex idx;
    idx = CurrIdx;
    if (!idx.isValid()) return;

    Q_UNUSED (PrevIdx)

//  emit SignalCurrentChanged ();

    TProbaDataNodeType item_type;
    item_type = (TProbaDataNodeType) pProbaDataModel->data (idx, pdrltypeTYPE).toInt ();

    // формирование сигналов о выборе элемента с передачей данных этого элемента
    if (item_type == pdrectypePROBA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = pProbaDataModel->data (idx, pdrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordProba rec = v.value<TDBTableRecordProba>();
        emit SignalCurrChangedToProba (rec);
    }
    else if (item_type == pdrectypeOBRAZEC)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = pProbaDataModel->data (idx, pdrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObrazec rec = v.value<TDBTableRecordObrazec>();
        emit SignalCurrChangedToObrazec (rec);
    }

    ProbaDataButtonsShowHide ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: ProbaDataButtonsShowHide ()
{
    // проверка наличия несохранённых изменений
    bool unsaved_changes = false;

    if (pProbaDataModel) unsaved_changes = pProbaDataModel->data (QModelIndex(), pdrltypeIS_CHANGED).toBool ();

    ui->btnProbaDataSave  ->setVisible (unsaved_changes);
    ui->btnProbaDataCancel->setVisible (unsaved_changes);

    // скрытие больших кнопок на правой панели (пока принято решение,
    // что большинство из них не нужны)
    ui->btnExperimentAdd_3->setVisible (false);
    ui->btnProbaAdd_3     ->setVisible (false);
    ui->btnProbaDel_3     ->setVisible (false);
    ui->btnObrazecView_3  ->setVisible (false);
    ui->btnObrazecEdit_3  ->setVisible (false);
    ui->btnObrazecDel_3   ->setVisible (!unsaved_changes);
    ui->btnObrazecAdd_3   ->setVisible (!unsaved_changes);

    // если выбран образец, то становится доступной кнопка его выбора
    ui->btnSelectObrazec->setEnabled (false);

    do
    {
        if (pProbaDataTableView == 0) break;

        QModelIndex idx;
        idx = pProbaDataTableView->selectionModel()->currentIndex ();
        if (!idx.isValid()) break;

        TProbaDataNodeType item_type;
        item_type = (TProbaDataNodeType) pProbaDataModel->data (idx, pdrltypeTYPE).toInt ();

        // формирование сигналов о выборе элемента с передачей данных этого элемента
        if (item_type == pdrectypeOBRAZEC) ui->btnSelectObrazec->setEnabled (true);
    }
    while (0);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SetColumnUnionsInProbaDataTable ()
{
    /* попытка объединить ячейки данных экспериментов для образцов (по типам экспериментов) */

    QVariant                           field_groups_v = pProbaDataModel->data (QModelIndex (), pdrltypeEXPERIMENT_FIELD_GROUPS);
    TProbaDataExperimentFieldGroups    field_groups;
//  TProbaDataExperimentFieldGroups *p_field_groups;
//  p_field_groups = field_groups_v.value <TProbaDataExperimentFieldGroups*> ();
    field_groups   = field_groups_v.value <TProbaDataExperimentFieldGroups>  ();

//  int groups_count = p_field_groups->GetGroupsCount ();
    int groups_count = field_groups.GetGroupsCount ();

    for (int i=0; i<groups_count; i++)
    {
//      int col_begin = p_field_groups->GetColBegin (i);
//      int col_count = p_field_groups->GetColCount (i);
        int col_begin = field_groups.GetColBegin (i);
        int col_count = field_groups.GetColCount (i);

        // промежуточная строка между данными пробы и образцов
        if (col_count > 1) pProbaDataTableView->setSpan (2, col_begin, 1, col_count);

        // для каждой строки образца (если они есть) производится объединение
        // всех ячеек, относящихся к одному типу эксперимента
        int obrazcy_count = pProbaDataModel->rowCount () - 3; // число образцов равно числу строк, минус строку с номерами, минус строку пробы и минус строку пром.заголовка
        for (int j=0; j<obrazcy_count; j++)
        {
            if (col_count > 1) pProbaDataTableView->setSpan ((j+3), col_begin, 1, col_count);
        }
    }

}
/*------------------------------------------------------------------*/



/*------------------------------------------------------------------*/
/* Обработка нажатий кнопок сохранения/отмены изменений в таблицах  */
/* ProbaOfObject, ProbaOfSkvazhina и ProbaData                      */
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
void WidgetTwoPanels :: on_btnProbaOfObjectSave_clicked ()
{
    if (!pMainObject  ) return;

    // запоминание текущего выделенного элемента на таблице ProbaOfObject
    QModelIndex cur = pProbaOfObjectTableView->selectionModel()->currentIndex ();

    pMainObject->ProbaOfObjectModelSaveData (pProbaOfObjectModel);
    ProbaOfObjectModelSetObjectID (pProbaOfObjectModel, OpenedObject.ID);
    ProbaOfObjectButtonsShowHide ();

    // восстановление текущего выделенного элемента на таблице ProbaOfObject
    for (int i=0; i<pProbaOfObjectModel->columnCount(); i++)
    {
        QModelIndex sel_idx = pProbaOfObjectModel->index (cur.row(), i);
        pProbaOfObjectTableView->selectionModel()->select (sel_idx, QItemSelectionModel::Select);
    }
    pProbaOfObjectTableView->selectionModel()->setCurrentIndex (cur, QItemSelectionModel::Select);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: on_btnProbaOfObjectCancel_clicked ()
{
    // запоминание текущего выделенного элемента на таблице ProbaOfObject
    QModelIndex cur = pProbaOfObjectTableView->selectionModel()->currentIndex ();

    ProbaOfObjectModelSetObjectID (pProbaOfObjectModel, OpenedObject.ID);
    ProbaOfObjectButtonsShowHide ();

    // восстановление текущего выделенного элемента на таблице ProbaObject
    for (int i=0; i<pProbaOfObjectModel->columnCount(); i++)
    {
        QModelIndex sel_idx = pProbaOfObjectModel->index (cur.row(), i);
        pProbaOfObjectTableView->selectionModel()->select (sel_idx, QItemSelectionModel::Select);
    }
    pProbaOfObjectTableView->selectionModel()->setCurrentIndex (cur, QItemSelectionModel::Select);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: on_btnProbaOfSkvazhinaSave_clicked ()
{
    if (!pMainObject  ) return;

    // запоминание текущего выделенного элемента на таблице ProbaOfSkvazhina
    QModelIndex cur = pProbaOfSkvazhinaTableView->selectionModel()->currentIndex ();

    pMainObject->ProbaOfSkvazhinaModelSaveData (pProbaOfSkvazhinaModel);
    ProbaOfSkvazhinaModelSetSkvazhinaID (pProbaOfSkvazhinaModel, OpenedSkvazhina.ID);
    ProbaOfSkvazhinaButtonsShowHide ();

    // восстановление текущего выделенного элемента на таблице ProbaOfSkvazhina
    for (int i=0; i<pProbaOfSkvazhinaModel->columnCount(); i++)
    {
        QModelIndex sel_idx = pProbaOfSkvazhinaModel->index (cur.row(), i);
        pProbaOfSkvazhinaTableView->selectionModel()->select (sel_idx, QItemSelectionModel::Select);
    }
    pProbaOfSkvazhinaTableView->selectionModel()->setCurrentIndex (cur, QItemSelectionModel::Select);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: on_btnProbaOfSkvazhinaCancel_clicked ()
{
    // запоминание текущего выделенного элемента на таблице ProbaOfSkvazhina
    QModelIndex cur = pProbaOfSkvazhinaTableView->selectionModel()->currentIndex ();

    ProbaOfSkvazhinaModelSetSkvazhinaID (pProbaOfSkvazhinaModel, OpenedSkvazhina.ID);
    ProbaOfSkvazhinaButtonsShowHide ();

    // восстановление текущего выделенного элемента на таблице ProbaOfSkvazhina
    for (int i=0; i<pProbaOfSkvazhinaModel->columnCount(); i++)
    {
        QModelIndex sel_idx = pProbaOfSkvazhinaModel->index (cur.row(), i);
        pProbaOfSkvazhinaTableView->selectionModel()->select (sel_idx, QItemSelectionModel::Select);
    }
    pProbaOfSkvazhinaTableView->selectionModel()->setCurrentIndex (cur, QItemSelectionModel::Select);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: on_btnProbaDataSave_clicked ()
{
    if (!pMainObject  ) return;

    // запоминание текущего выделенного элемента на таблице ProbaData
    QModelIndex cur = pProbaDataTableView->selectionModel()->currentIndex ();

    pMainObject->ProbaDataModelSaveData (pProbaDataModel);
//  pMainObject->ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    ProbaDataButtonsShowHide ();

    // считываем обновлённые данные по пробе
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    TDBTableRecordProba  proba = v.value <TDBTableRecordProba> ();

    // занесение обновлённых данных по пробе в
    // древовидную модель данных
    // для этого сначала узнаём proxy-модельный индекс выделенной записи
    QAbstractItemModel *p_model             = pMainObject->GetpTreeModel ();
    QModelIndex        selected_element_idx = pMainObject->TreeViewSelectedElementIndex (pMainTreeView);
    int                element_type         = p_model->data (selected_element_idx, trrltypeTYPE ).toInt ();
    QVariant           element_value        = p_model->data (selected_element_idx, trrltypePDATA);
    // если выделенная запись - проба (монолит), то записываем в неё обновлённые данные
    if (element_type == trndtypePROBA)
    {
        p_model->setData (selected_element_idx, v);
    }

    // вызов метода принудительного обновления отображения древовидной структуры
    // так как без этого данные на нём почему-то сами не обновятся
    WidgetTreeView *p_wgt = static_cast <WidgetTreeView *> (pMainTreeView);
    p_wgt->TreeViewUpdate ();

    // восстановление текущего выделенного элемента на таблице ProbaData
    for (int i=0; i<pProbaDataModel->columnCount(); i++)
    {
        QModelIndex sel_idx = pProbaDataModel->index (cur.row(), i);
        pProbaDataTableView->selectionModel()->select (sel_idx, QItemSelectionModel::Select);
    }
    pProbaDataTableView->selectionModel()->setCurrentIndex (cur, QItemSelectionModel::Select);

    pProbaDataModel->setData (QModelIndex(), "", pdrltypeWARNED_FLAG_RESET);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: on_btnProbaDataCancel_clicked ()
{
    // запоминание текущего выделенного элемента на таблице ProbaData
    QModelIndex cur = pProbaDataTableView->selectionModel()->currentIndex ();

//  pMainObject->ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    ProbaDataButtonsShowHide ();

    // восстановление текущего выделенного элемента на таблице ProbaData
    for (int i=0; i<pProbaDataModel->columnCount(); i++)
    {
        QModelIndex sel_idx = pProbaDataModel->index (cur.row(), i);
        pProbaDataTableView->selectionModel()->select (sel_idx, QItemSelectionModel::Select);
    }
    pProbaDataTableView->selectionModel()->setCurrentIndex (cur, QItemSelectionModel::Select);

    pProbaDataModel->setData (QModelIndex(), "", pdrltypeWARNED_FLAG_RESET);
}
/*------------------------------------------------------------------*/



/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
void WidgetTwoPanels :: ProbaOfObjectModelSetObjectID (QAbstractItemModel *pModel, int ObjectID)
{
    if (!pMainObject) return;
    QObject :: disconnect (pProbaOfObjectModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaOfObjectButtonsShowHide()));
    pMainObject->ProbaOfObjectModelSetObjectID (pModel, ObjectID);
    QObject ::    connect (pProbaOfObjectModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaOfObjectButtonsShowHide()));
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: ProbaOfSkvazhinaModelSetSkvazhinaID (QAbstractItemModel *pModel, int SkvazhinaID)
{
    if (!pMainObject) return;
    QObject :: disconnect (pProbaOfSkvazhinaModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaOfSkvazhinaButtonsShowHide()));
    pMainObject->ProbaOfSkvazhinaModelSetSkvazhinaID (pModel, SkvazhinaID);
    QObject ::    connect (pProbaOfSkvazhinaModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaOfSkvazhinaButtonsShowHide()));
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: ProbaDataModelSetProbaID (QAbstractItemModel *pModel, int ProbaID)
{
    if (!pMainObject) return;
    QObject :: disconnect (pProbaDataModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaDataButtonsShowHide()));
    pMainObject->ProbaDataModelSetProbaID (pModel, ProbaID);
    QObject ::    connect (pProbaDataModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)), this, SLOT(ProbaDataButtonsShowHide()));
}
/*------------------------------------------------------------------*/



/*------------------------------------------------------------------*/
/* Слоты импорта данных экспериментов различных типов               */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotImportDataOfExperiment_Prs3 ()
{
//  qDebug() << "Import";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Prs3 experiment_meta_data;
    tmp_result = pMainObject->ImportWithDialogDataOfExperiment_Prs3 (obrazec, experiment_meta_data);

    // если в процессе импорта данных эксперимента были
    // считаны значения размеров образца (а ранее у образца
    // эти данные указаны не были), то считанные значения
    // записываются в структуру данных образца.
    // Такая ситуация возникает когда данные импортируются
    // из источников, которые могут содержать размеры образца,
    // например, из файлов ГеоТек
    double new_height   = -1.0;
    double new_diameter = -1.0;
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   )) new_height   = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM)) new_diameter = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    double old_height   = -1.0;
    double old_diameter = -1.0;
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_H   )) old_height   = obrazec.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_DIAM)) old_diameter = obrazec.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    if ((new_height >  1.0) && (new_diameter >  1.0) &&
        (old_height <= 1.0) && (old_diameter <= 1.0)  )
    {
/*
        obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
        obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;
*/
        // запрос пользователю на применение новых размеров образца
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nУстановить размеры образца в соответствии со значениями, указанными в источнике данных эксперимента?"; // + QString::number(rec.OBRAZEC_NO) + "\" (дата эксперимента " + rec.DATE.toString() + ")" + "?";
        msgBox.setText (wrn);
//      msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res == QMessageBox::Ok)
        {
            obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
            obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;

            QModelIndex index_height   = pProbaDataModel->index (index.row(), 3); // 3-й столбец: 4 - высота образца
            QModelIndex index_diameter = pProbaDataModel->index (index.row(), 4); // 4-й столбец: 5 - диаметр образца
            pProbaDataModel->setData (index_height  , new_height  );
            pProbaDataModel->setData (index_diameter, new_diameter);
            on_btnProbaDataSave_clicked ();
        }
    }


    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotImportDataOfExperiment_Cmprs ()
{
//  qDebug() << "Import";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Cmprs experiment_meta_data;
    tmp_result = pMainObject->ImportWithDialogDataOfExperiment_Cmprs (obrazec, experiment_meta_data);


    // если в процессе импорта данных эксперимента были
    // считаны значения размеров образца (а ранее у образца
    // эти данные указаны не были), то считанные значения
    // записываются в структуру данных образца.
    // Такая ситуация возникает когда данные импортируются
    // из источников, которые могут содержать размеры образца,
    // например, из файлов ГеоТек
    double new_height   = -1.0;
    double new_diameter = -1.0;
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   )) new_height   = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM)) new_diameter = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    double old_height   = -1.0;
    double old_diameter = -1.0;
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_H   )) old_height   = obrazec.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_DIAM)) old_diameter = obrazec.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    if ((new_height >  1.0) && (new_diameter >  1.0) &&
        (old_height <= 1.0) && (old_diameter <= 1.0)  )
    {
/*
        obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
        obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;
*/
        // запрос пользователю на применение новых размеров образца
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nУстановить размеры образца в соответствии со значениями, указанными в источнике данных эксперимента?"; // + QString::number(rec.OBRAZEC_NO) + "\" (дата эксперимента " + rec.DATE.toString() + ")" + "?";
        msgBox.setText (wrn);
//      msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res == QMessageBox::Ok)
        {
            obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
            obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;

            QModelIndex index_height   = pProbaDataModel->index (index.row(), 3); // 3-й столбец: 4 - высота образца
            QModelIndex index_diameter = pProbaDataModel->index (index.row(), 4); // 4-й столбец: 5 - диаметр образца
            pProbaDataModel->setData (index_height  , new_height  );
            pProbaDataModel->setData (index_diameter, new_diameter);
            on_btnProbaDataSave_clicked ();
        }
    }

    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotImportDataOfExperiment_Shear ()
{
//  qDebug() << "Import";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам одноплоскостного среза
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
//  TDBTableExperimentMetaData_Prs3 experiment_meta_data;
//  tmp_result = pMainObject->ImportWithDialogDataOfExperiment_Prs3 (obrazec, experiment_meta_data);
    TDBTableExperimentMetaData_Shear experiment_meta_data;
    tmp_result = pMainObject->ImportWithDialogDataOfExperiment_Shear (obrazec, experiment_meta_data);

    // если в процессе импорта данных эксперимента были
    // считаны значения размеров образца (а ранее у образца
    // эти данные указаны не были), то считанные значения
    // записываются в структуру данных образца.
    // Такая ситуация возникает когда данные импортируются
    // из источников, которые могут содержать размеры образца,
    // например, из файлов ГеоТек
    double new_height   = -1.0;
    double new_diameter = -1.0;
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   )) new_height   = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM)) new_diameter = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    double old_height   = -1.0;
    double old_diameter = -1.0;
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_H   )) old_height   = obrazec.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_DIAM)) old_diameter = obrazec.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    if ((new_height >  1.0) && (new_diameter >  1.0) &&
        (old_height <= 1.0) && (old_diameter <= 1.0)  )
    {
/*
        obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
        obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;
*/
        // запрос пользователю на применение новых размеров образца
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nУстановить размеры образца в соответствии со значениями, указанными в источнике данных эксперимента?"; // + QString::number(rec.OBRAZEC_NO) + "\" (дата эксперимента " + rec.DATE.toString() + ")" + "?";
        msgBox.setText (wrn);
//      msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res == QMessageBox::Ok)
        {
            obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
            obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;

            QModelIndex index_height   = pProbaDataModel->index (index.row(), 3); // 3-й столбец: 4 - высота образца
            QModelIndex index_diameter = pProbaDataModel->index (index.row(), 4); // 4-й столбец: 5 - диаметр образца
            pProbaDataModel->setData (index_height  , new_height  );
            pProbaDataModel->setData (index_diameter, new_diameter);
            on_btnProbaDataSave_clicked ();
        }
    }


    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotImportDataOfExperiment_FrozenCmprs ()
{
//  qDebug() << "Import";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам компрессионного сжатию мерзл. грунтов
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_FrozenCmprs experiment_meta_data;
    tmp_result = pMainObject->ImportWithDialogDataOfExperiment_FrozenCmprs (obrazec, experiment_meta_data);


    // если в процессе импорта данных эксперимента были
    // считаны значения размеров образца (а ранее у образца
    // эти данные указаны не были), то считанные значения
    // записываются в структуру данных образца.
    // Такая ситуация возникает когда данные импортируются
    // из источников, которые могут содержать размеры образца,
    // например, из файлов ГеоТек
    double new_height   = -1.0;
    double new_diameter = -1.0;
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   )) new_height   = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM)) new_diameter = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    double old_height   = -1.0;
    double old_diameter = -1.0;
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_H   )) old_height   = obrazec.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_DIAM)) old_diameter = obrazec.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    if ((new_height >  1.0) && (new_diameter >  1.0) &&
        (old_height <= 1.0) && (old_diameter <= 1.0)  )
    {
/*
        obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
        obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;
*/
        // запрос пользователю на применение новых размеров образца
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nУстановить размеры образца в соответствии со значениями, указанными в источнике данных эксперимента?"; // + QString::number(rec.OBRAZEC_NO) + "\" (дата эксперимента " + rec.DATE.toString() + ")" + "?";
        msgBox.setText (wrn);
//      msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res == QMessageBox::Ok)
        {
            obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
            obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;

            QModelIndex index_height   = pProbaDataModel->index (index.row(), 3); // 3-й столбец: 4 - высота образца
            QModelIndex index_diameter = pProbaDataModel->index (index.row(), 4); // 4-й столбец: 5 - диаметр образца
            pProbaDataModel->setData (index_height  , new_height  );
            pProbaDataModel->setData (index_diameter, new_diameter);
            on_btnProbaDataSave_clicked ();
        }
    }

    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotImportDataOfExperiment_Slump ()
{
//  qDebug() << "Import";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам компрессионного сжатию мерзл. грунтов
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Universal experiment_meta_data;
    tmp_result = pMainObject->ImportWithDialogDataOfExperiment_Slump (obrazec, experiment_meta_data);


    // если в процессе импорта данных эксперимента были
    // считаны значения размеров образца (а ранее у образца
    // эти данные указаны не были), то считанные значения
    // записываются в структуру данных образца.
    // Такая ситуация возникает когда данные импортируются
    // из источников, которые могут содержать размеры образца,
    // например, из файлов ГеоТек
    double new_height   = -1.0;
    double new_diameter = -1.0;
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   )) new_height   = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM)) new_diameter = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    double old_height   = -1.0;
    double old_diameter = -1.0;
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_H   )) old_height   = obrazec.BEGIN_SIZE_H    * 1000.0; // хранится в метрах, а анализируем в мм
    if (TVoidValueWork::HasValue(obrazec.BEGIN_SIZE_DIAM)) old_diameter = obrazec.BEGIN_SIZE_DIAM * 1000.0; // хранится в метрах, а анализируем в мм
    if ((new_height >  1.0) && (new_diameter >  1.0) &&
        (old_height <= 1.0) && (old_diameter <= 1.0)  )
    {
/*
        obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
        obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;
*/
        // запрос пользователю на применение новых размеров образца
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nУстановить размеры образца в соответствии со значениями, указанными в источнике данных эксперимента?"; // + QString::number(rec.OBRAZEC_NO) + "\" (дата эксперимента " + rec.DATE.toString() + ")" + "?";
        msgBox.setText (wrn);
//      msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res == QMessageBox::Ok)
        {
            obrazec.BEGIN_SIZE_H    = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H   ;
            obrazec.BEGIN_SIZE_DIAM = experiment_meta_data.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM;

            QModelIndex index_height   = pProbaDataModel->index (index.row(), 3); // 3-й столбец: 4 - высота образца
            QModelIndex index_diameter = pProbaDataModel->index (index.row(), 4); // 4-й столбец: 5 - диаметр образца
            pProbaDataModel->setData (index_height  , new_height  );
            pProbaDataModel->setData (index_diameter, new_diameter);
            on_btnProbaDataSave_clicked ();
        }
    }

    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
/*------------------------------------------------------------------*/
/* Слоты удаления данных экспериментов различных типов              */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotDeleteDataOfExperiment_Prs3 ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
//  TDBTableExperimentMetaData_Prs3 experiment_meta_data;
    tmp_result = pMainObject->DelWithDialogDataOfExperiment_Prs3 (obrazec);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotDeleteDataOfExperiment_Cmprs ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
//  TDBTableExperimentMetaData_Prs3 experiment_meta_data;
    tmp_result = pMainObject->DelWithDialogDataOfExperiment_Cmprs (obrazec);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
}
void WidgetTwoPanels :: SlotDeleteDataOfExperiment_Shear ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
//  TDBTableExperimentMetaData_Shear experiment_meta_data;
    tmp_result = pMainObject->DelWithDialogDataOfExperiment_Shear (obrazec);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotDeleteDataOfExperiment_FrozenCmprs ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
//  TDBTableExperimentMetaData_Prs3 experiment_meta_data;
    tmp_result = pMainObject->DelWithDialogDataOfExperiment_FrozenCmprs (obrazec);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotDeleteDataOfExperiment_Slump ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
//  TDBTableExperimentMetaData_Prs3 experiment_meta_data;
    tmp_result = pMainObject->DelWithDialogDataOfExperiment_Slump (obrazec);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
}
/*------------------------------------------------------------------*/
/* Слоты просмотра данных экспериментов различных типов             */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotViewDataOfExperiment_Prs3   ()
{
//  qDebug() << "View  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Prs3 experiment_meta_data;
    tmp_result = pMainObject->ViewWithDialogDataOfExperiment_Prs3 (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotViewDataOfExperiment_Cmprs   ()
{
//  qDebug() << "View  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Cmprs experiment_meta_data;
    tmp_result = pMainObject->ViewWithDialogDataOfExperiment_Cmprs (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}
void WidgetTwoPanels :: SlotViewDataOfExperiment_Shear  ()
{
//  qDebug() << "View  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам одноплоскостного среза
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Shear experiment_meta_data;
    tmp_result = pMainObject->ViewWithDialogDataOfExperiment_Shear (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotViewDataOfExperiment_FrozenCmprs   ()
{
//  qDebug() << "View  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_FrozenCmprs experiment_meta_data;
    tmp_result = pMainObject->ViewWithDialogDataOfExperiment_FrozenCmprs (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotViewDataOfExperiment_Slump   ()
{
//  qDebug() << "View  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Universal experiment_meta_data;
    tmp_result = pMainObject->ViewWithDialogDataOfExperiment_Slump (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}
/*------------------------------------------------------------------*/
/* Слоты правки данных экспериментов различных типов                */
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotCorrectDataOfExperiment_Prs3 ()
{
//  qDebug() << "Edit  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Prs3 experiment_meta_data;
    tmp_result = pMainObject->EditWithDialogDataOfExperiment_Prs3 (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotCorrectDataOfExperiment_Cmprs ()
{
//  qDebug() << "Edit  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Cmprs experiment_meta_data;
    tmp_result = pMainObject->EditWithDialogDataOfExperiment_Cmprs (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}
void WidgetTwoPanels :: SlotCorrectDataOfExperiment_Shear ()
{
//  qDebug() << "Edit  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Shear experiment_meta_data;
    tmp_result = pMainObject->EditWithDialogDataOfExperiment_Shear (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotCorrectDataOfExperiment_FrozenCmprs ()
{
//  qDebug() << "Edit  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_FrozenCmprs experiment_meta_data;
    tmp_result = pMainObject->EditWithDialogDataOfExperiment_FrozenCmprs (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotCorrectDataOfExperiment_Slump ()
{
//  qDebug() << "Edit  ";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбран действительно
    // образец, а в нём параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypeOBRAZEC) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordObrazec obrazec = v.value <TDBTableRecordObrazec> ();

    bool tmp_result = false;
    TDBTableExperimentMetaData_Universal experiment_meta_data;
    tmp_result = pMainObject->EditWithDialogDataOfExperiment_Slump (obrazec, experiment_meta_data);
    Q_UNUSED (tmp_result)
}

/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
void WidgetTwoPanels :: SlotMakeProcessOfExperiment_Prs3_FC_E    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

    bool is_combined_fc      = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED_FC     ).toBool();
    bool is_combined_e       = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED_E      ).toBool();
    bool is_combined_e50     = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED_E50    ).toBool();
    bool is_combined_eur     = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED_EUR    ).toBool();
    bool is_combined_cu      = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED_CU     ).toBool();
    bool is_combined_puasson = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED_PUASSON).toBool();
    bool is_combined_dilatan = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED_DILATAN).toBool();


    bool tmp_result = false;
    TDBTableProcess_Prs3 process_data;

//  tmp_result = pMainObject->AddWithDialogProcess_Prs3_FCE (pProbaDataModel, process_data);
    if (0);
/*
    else if (is_combined_fc ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_Combined (pProbaDataModel, process_data, "fc" );
    else if (is_combined_e  ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_Combined (pProbaDataModel, process_data, "e"  );
    else if (is_combined_e50) tmp_result = pMainObject->AddWithDialogProcess_Prs3_Combined (pProbaDataModel, process_data, "e50");
    else if (is_combined_cu ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_Combined (pProbaDataModel, process_data, "cu" );
*/
    else if (is_fce) tmp_result = pMainObject->AddWithDialogProcess_Prs3_FCE (pProbaDataModel, process_data);
    else if (is_fc ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_FC  (pProbaDataModel, process_data);
    else if (is_e  ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_E   (pProbaDataModel, process_data);
    else if (is_cu ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_CU  (pProbaDataModel, process_data);

    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
#endif /*__DELETED_FRAGMENT__*/

#ifdef __DELETED_FRAGMENT__
void WidgetTwoPanels :: SlotViewProcessOfExperiment_Prs3_FC_E    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

    // могут быть два варианта отображения параметров трёхосного сжатия - старый и новый
    // старый - когда есть отдельно fce, fc, e, cu
    // новый  - когда есть вместе f,c,e,e50,eur,cu,puasson,dilatan
    // нужно понять, какой вариант сейчас выбран и, в зависимости от этого,
    // вызывать соотвествующую функцию из DataManager
    bool is_prs3_common = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED).toBool();


    bool tmp_result = false;
    TDBTableProcess_Prs3 process_data;
    if (! is_prs3_common)
    {
        // старый вариант - когда есть отдельно fce, fc, e, cu

//      tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
        if (is_fce) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
        if (is_fc ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FC  (pProbaDataModel/*, process_data*/);
        if (is_e  ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_E   (pProbaDataModel/*, process_data*/);
        if (is_cu ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_CU  (pProbaDataModel/*, process_data*/);
    }
    else
    {
        // новый вариант - когда есть вместе f,c,e,e50,eur,cu,puasson,dilatan

        QString param_short_name = pProbaDataModel->data (index, pdrltypePARAM_SHORT_NAME).toString ();

        if (param_short_name == "C"      ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel);
        if (param_short_name == "FI"     ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel);
        if (param_short_name == "E"      ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel);
        if (param_short_name == "E50"    ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel);
        if (param_short_name == "EUR"    ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel);
        if (param_short_name == "CU"     ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_CU  (pProbaDataModel);
        if (param_short_name == "PUASSON") tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel);
        if (param_short_name == "DILATAN") tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel);
    }
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
#endif /*__DELETED_FRAGMENT__*/

#ifdef __DELETED_FRAGMENT__
void WidgetTwoPanels :: SlotCorrectProcessOfExperiment_Prs3_FC_E ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

    bool tmp_result = false;
    TDBTableProcess_Prs3 process_data;
//  tmp_result = pMainObject->EditWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fce) tmp_result = pMainObject->EditWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fc ) tmp_result = pMainObject->EditWithDialogProcess_Prs3_FC  (pProbaDataModel/*, process_data*/);
    if (is_e  ) tmp_result = pMainObject->EditWithDialogProcess_Prs3_E   (pProbaDataModel/*, process_data*/);
    if (is_cu ) tmp_result = pMainObject->EditWithDialogProcess_Prs3_CU  (pProbaDataModel/*, process_data*/);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
#endif /*__DELETED_FRAGMENT__*/

#ifdef __DELETED_FRAGMENT__
void WidgetTwoPanels :: SlotDeleteProcessOfExperiment_Prs3_FC_E  ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

    bool tmp_result = false;
//  tmp_result = pMainObject->DelWithDialogProcess_Prs3_FCE (proba.ID);
    if (is_fce) tmp_result = pMainObject->DelWithDialogProcess_Prs3_FCE (proba.ID);
    if (is_fc ) tmp_result = pMainObject->DelWithDialogProcess_Prs3_FC  (proba.ID);
    if (is_e  ) tmp_result = pMainObject->DelWithDialogProcess_Prs3_E   (proba.ID);
    if (is_cu ) tmp_result = pMainObject->DelWithDialogProcess_Prs3_CU  (proba.ID);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
#endif /*__DELETED_FRAGMENT__*/

#ifdef __DELETED_FRAGMENT__
void WidgetTwoPanels :: SlotDeleteReportOfProcess_Prs3_FCE_FC_FC_E ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

    bool tmp_result = false;
    if (is_fce) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_FCE (pProbaDataModel);
    if (is_fc ) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_FC  (pProbaDataModel);
    if (is_e  ) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_E   (pProbaDataModel);
    if (is_cu ) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_CU  (pProbaDataModel);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotMakeReportOfProcess_Prs3_FCE_FC_FC_E   ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

    bool tmp_result = false;
    TDBTableProcess_Prs3 process_data;
//  tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fce) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fc ) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_FC  (pProbaDataModel/*, process_data*/);
    if (is_e  ) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_E   (pProbaDataModel/*, process_data*/);
    if (is_cu ) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_CU  (pProbaDataModel/*, process_data*/);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
#endif /*__DELETED_FRAGMENT__*/



void WidgetTwoPanels :: SlotDeleteReportOfProcess_Prs3_All ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    // могут быть два варианта отображения параметров трёхосного сжатия - старый и новый
    // и ещё один вариант - комбинированный, в котором находятся данные, выбранные из
    // первого и второго вариантов
    // старый - когда есть отдельно fce, fc, e, cu
    // новый  - когда есть вместе f,c,e,e50,eur,cu,puasson,dilatan
    // нужно понять, какой вариант сейчас выбран и, в зависимости от этого,
    // вызывать соотвествующую функцию из DataManager
    bool is_prs3_common   = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMMON  ).toBool();
    bool is_prs3_combined = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED).toBool();

    TDBTableProcess_Prs3 process_data;
    bool tmp_result = false;
    if ((!is_prs3_common) && (!is_prs3_combined))
    {
        // старый вариант - когда есть отдельно fce, fc, e, cu

        bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
        bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
        bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
        bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

        if (0);
        else if (is_fce) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_FCE (pProbaDataModel);
        else if (is_fc ) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_FC  (pProbaDataModel);
        else if (is_e  ) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_E   (pProbaDataModel);
        else if (is_cu ) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_CU  (pProbaDataModel);
    }
    else if (is_prs3_common)
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3 (pProbaDataModel, param_name);
    }
    else
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_Combined (pProbaDataModel, param_name);
    }

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotMakeReportOfProcess_Prs3_All   ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    // могут быть два варианта отображения параметров трёхосного сжатия - старый и новый
    // и ещё один вариант - комбинированный, в котором находятся данные, выбранные из
    // первого и второго вариантов
    // старый - когда есть отдельно fce, fc, e, cu
    // новый  - когда есть вместе f,c,e,e50,eur,cu,puasson,dilatan
    // нужно понять, какой вариант сейчас выбран и, в зависимости от этого,
    // вызывать соотвествующую функцию из DataManager
    bool is_prs3_common   = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMMON  ).toBool();
    bool is_prs3_combined = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED).toBool();

    // вызовы диалогов добавления обработки данных эксперимента в зависимости от того,
    // какой вариант обработки требуется
    bool tmp_result = false;
    if ((!is_prs3_common) && (!is_prs3_combined))
    {
        // старый вариант - когда есть отдельно fce, fc, e, cu

        bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
        bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
        bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
        bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

        if (0);
        else if (is_fce) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
        else if (is_fc ) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_FC  (pProbaDataModel/*, process_data*/);
        else if (is_e  ) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_E   (pProbaDataModel/*, process_data*/);
        else if (is_cu ) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_CU  (pProbaDataModel/*, process_data*/);
    }
    else if (is_prs3_common)
    {
        TDBTableProcess_Prs3 process_data;
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3 (pProbaDataModel, process_data, param_name);
    }
    else
    {
        TDBTableProcess_Prs3 process_data;
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_Combined (pProbaDataModel, process_data, param_name);
    }

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}


void WidgetTwoPanels :: SlotViewReportOfProcess_Prs3_All ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    // могут быть два варианта отображения параметров трёхосного сжатия - старый и новый
    // и ещё один вариант - комбинированный, в котором находятся данные, выбранные из
    // первого и второго вариантов
    // старый - когда есть отдельно fce, fc, e, cu
    // новый  - когда есть вместе f,c,e,e50,eur,cu,puasson,dilatan
    // нужно понять, какой вариант сейчас выбран и, в зависимости от этого,
    // вызывать соотвествующую функцию из DataManager
    bool is_prs3_common   = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMMON  ).toBool();
    bool is_prs3_combined = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED).toBool();

    TDBTableProcess_Prs3 process_data;
    bool tmp_result = false;
    if ((!is_prs3_common) && (!is_prs3_combined))
    {
        // старый вариант - когда есть отдельно fce, fc, e, cu

        bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
        bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
        bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
        bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

        if (0);
        else if (is_fce) tmp_result = pMainObject->ViewWithDialogReportOfProcess_Prs3_FCE (pProbaDataModel);
        else if (is_fc ) tmp_result = pMainObject->ViewWithDialogReportOfProcess_Prs3_FC  (pProbaDataModel);
        else if (is_e  ) tmp_result = pMainObject->ViewWithDialogReportOfProcess_Prs3_E   (pProbaDataModel);
        else if (is_cu ) tmp_result = pMainObject->ViewWithDialogReportOfProcess_Prs3_CU  (pProbaDataModel);
    }
    else if (is_prs3_common)
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->ViewWithDialogReportOfProcess_Prs3 (pProbaDataModel, param_name);
    }
    else
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->ViewWithDialogReportOfProcess_Prs3_Combined (pProbaDataModel, param_name);
    }

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotEditReportOfProcess_Prs3_All ()
{
    SlotMakeReportOfProcess_Prs3_All   ();
}

/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
void WidgetTwoPanels :: SlotMakeProcessOfExperiment_Prs3    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

#ifdef __DELETED_FRAGMENT__
    bool tmp_result = false;
    TDBTableProcess_Prs3 process_data;
    tmp_result = pMainObject->AddWithDialogProcess_Prs3 (pProbaDataModel, process_data);
    Q_UNUSED (tmp_result)
#endif /*__DELETED_FRAGMENT__*/

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
#endif /*__DELETED_FRAGMENT__*/

void WidgetTwoPanels :: SlotMakeProcessOfExperiment_Prs3_All    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    // могут быть два варианта отображения параметров трёхосного сжатия - старый и новый
    // и ещё один вариант - комбинированный, в котором находятся данные, выбранные из
    // первого и второго вариантов
    // старый - когда есть отдельно fce, fc, e, cu
    // новый  - когда есть вместе f,c,e,e50,eur,cu,puasson,dilatan
    // нужно понять, какой вариант сейчас выбран и, в зависимости от этого,
    // вызывать соотвествующую функцию из DataManager
    bool is_prs3_common   = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMMON  ).toBool();
    bool is_prs3_combined = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED).toBool();

    // вызовы диалогов добавления обработки данных эксперимента в зависимости от того,
    // какой вариант обработки требуется
    TDBTableProcess_Prs3 process_data;
    bool tmp_result = false;
    if ((!is_prs3_common) && (!is_prs3_combined))
    {
        // старый вариант - когда есть отдельно fce, fc, e, cu

        bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
        bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
        bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
        bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

        if (0);
        else if (is_fce) tmp_result = pMainObject->AddWithDialogProcess_Prs3_FCE (pProbaDataModel, process_data);
        else if (is_fc ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_FC  (pProbaDataModel, process_data);
        else if (is_e  ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_E   (pProbaDataModel, process_data);
        else if (is_cu ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_CU  (pProbaDataModel, process_data);
    }
    else if (is_prs3_common)
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->AddWithDialogProcess_Prs3 (pProbaDataModel, process_data, param_name);
    }
    else
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->AddWithDialogProcess_Prs3_Combined (pProbaDataModel, process_data, param_name);
    }

    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotViewProcessOfExperiment_Prs3_All    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    // могут быть два варианта отображения параметров трёхосного сжатия - старый и новый
    // и ещё один вариант - комбинированный, в котором находятся данные, выбранные из
    // первого и второго вариантов
    // старый - когда есть отдельно fce, fc, e, cu
    // новый  - когда есть вместе f,c,e,e50,eur,cu,puasson,dilatan
    // нужно понять, какой вариант сейчас выбран и, в зависимости от этого,
    // вызывать соотвествующую функцию из DataManager
    bool is_prs3_common   = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMMON  ).toBool();
    bool is_prs3_combined = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED).toBool();

    // вызовы диалогов просмотра обработки данных эксперимента в зависимости от того,
    // какой вариант обработки требуется
    bool tmp_result = false;
    if ((!is_prs3_common) && (!is_prs3_combined))
    {
        // старый вариант - когда есть отдельно fce, fc, e, cu

        bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
        bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
        bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
        bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

//      tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
        if (is_fce) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
        if (is_fc ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FC  (pProbaDataModel/*, process_data*/);
        if (is_e  ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_E   (pProbaDataModel/*, process_data*/);
        if (is_cu ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_CU  (pProbaDataModel/*, process_data*/);
    }
    else if (is_prs3_common)
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->ViewWithDialogProcess_Prs3 (pProbaDataModel, param_name);
    }
    else
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->ViewWithDialogProcess_Prs3_Combined (pProbaDataModel, param_name);
    }

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotCorrectProcessOfExperiment_Prs3_All ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    // могут быть два варианта отображения параметров трёхосного сжатия - старый и новый
    // и ещё один вариант - комбинированный, в котором находятся данные, выбранные из
    // первого и второго вариантов
    // старый - когда есть отдельно fce, fc, e, cu
    // новый  - когда есть вместе f,c,e,e50,eur,cu,puasson,dilatan
    // нужно понять, какой вариант сейчас выбран и, в зависимости от этого,
    // вызывать соотвествующую функцию из DataManager
    bool is_prs3_common   = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMMON  ).toBool();
    bool is_prs3_combined = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED).toBool();

    // вызовы диалогов просмотра обработки данных эксперимента в зависимости от того,
    // какой вариант обработки требуется
    TDBTableProcess_Prs3 process_data;
    bool tmp_result = false;
    if ((!is_prs3_common) && (!is_prs3_combined))
    {
        // старый вариант - когда есть отдельно fce, fc, e, cu

        bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
        bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
        bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
        bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

//      tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
        if (is_fce) tmp_result = pMainObject->EditWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
        if (is_fc ) tmp_result = pMainObject->EditWithDialogProcess_Prs3_FC  (pProbaDataModel/*, process_data*/);
        if (is_e  ) tmp_result = pMainObject->EditWithDialogProcess_Prs3_E   (pProbaDataModel/*, process_data*/);
        if (is_cu ) tmp_result = pMainObject->EditWithDialogProcess_Prs3_CU  (pProbaDataModel/*, process_data*/);
    }
    else if (is_prs3_common)
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->EditWithDialogProcess_Prs3 (pProbaDataModel, process_data, param_name);
    }
    else
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->EditWithDialogProcess_Prs3_Combined (pProbaDataModel, process_data, param_name);
    }

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotDeleteProcessOfExperiment_Prs3_All  ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_PRS3).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    // могут быть два варианта отображения параметров трёхосного сжатия - старый и новый
    // и ещё один вариант - комбинированный, в котором находятся данные, выбранные из
    // первого и второго вариантов
    // старый - когда есть отдельно fce, fc, e, cu
    // новый  - когда есть вместе f,c,e,e50,eur,cu,puasson,dilatan
    // нужно понять, какой вариант сейчас выбран и, в зависимости от этого,
    // вызывать соотвествующую функцию из DataManager
    bool is_prs3_common   = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMMON  ).toBool();
    bool is_prs3_combined = pProbaDataModel->data (index, pdrltypeIS_PRS3_COMBINED).toBool();

    // вызовы функций удаления обработки данных эксперимента в зависимости от того,
    // какой вариант обработки требуется
    bool tmp_result = false;
    if ((!is_prs3_common) && (!is_prs3_combined))
    {
        // старый вариант - когда есть отдельно fce, fc, e, cu

        bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
        bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
        bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
        bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();

        bool tmp_result = false;
//      tmp_result = pMainObject->DelWithDialogProcess_Prs3_FCE (proba.ID);
        if (is_fce) tmp_result = pMainObject->DelWithDialogProcess_Prs3_FCE (proba.ID);
        if (is_fc ) tmp_result = pMainObject->DelWithDialogProcess_Prs3_FC  (proba.ID);
        if (is_e  ) tmp_result = pMainObject->DelWithDialogProcess_Prs3_E   (proba.ID);
        if (is_cu ) tmp_result = pMainObject->DelWithDialogProcess_Prs3_CU  (proba.ID);
        Q_UNUSED (tmp_result)
    }
    else if (is_prs3_common)
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->DelWithDialogProcess_Prs3 (pProbaDataModel, param_name);
    }
    else
    {
        QString param_name = pProbaDataModel->data(index, pdrltypePARAM_SHORT_NAME).toString ();
        tmp_result = pMainObject->DelWithDialogProcess_Prs3_Combined (pProbaDataModel, param_name);
    }

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotMakeProcessOfExperiment_Cmprs    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    TDBTableProcess_Cmprs process_data;
    tmp_result = pMainObject->AddWithDialogProcess_Cmprs (pProbaDataModel, process_data);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotViewProcessOfExperiment_Cmprs    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    TDBTableProcess_Cmprs process_data;
    tmp_result = pMainObject->ViewWithDialogProcess_Cmprs (pProbaDataModel/*, process_data*/);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotCorrectProcessOfExperiment_Cmprs ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    TDBTableProcess_Cmprs process_data;
    tmp_result = pMainObject->EditWithDialogProcess_Cmprs (pProbaDataModel/*, process_data*/);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotDeleteProcessOfExperiment_Cmprs  ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    tmp_result = pMainObject->DelWithDialogProcess_Cmprs (proba.ID);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotDeleteReportOfProcess_Cmprs ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    tmp_result = pMainObject->DelWithDialogReportOfProcess_Cmprs (pProbaDataModel);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotMakeReportOfProcess_Cmprs   ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    TDBTableProcess_Cmprs process_data;
    tmp_result = pMainObject->MakeWithDialogReportOfProcess_Cmprs (pProbaDataModel, process_data);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotEditReportOfProcess_Cmprs ()
{
    SlotMakeReportOfProcess_Cmprs ();
}

void WidgetTwoPanels :: SlotViewReportOfProcess_Cmprs ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    tmp_result = pMainObject->ViewWithDialogReportOfProcess_Cmprs (pProbaDataModel);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotMakeProcessOfExperiment_Shear    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам одноплоскостного среза
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();
/*
    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();
*/
    bool tmp_result = false;
    TDBTableProcess_Shear process_data;
/*
//  tmp_result = pMainObject->AddWithDialogProcess_Prs3_FCE (pProbaDataModel, process_data);
    if (is_fce) tmp_result = pMainObject->AddWithDialogProcess_Prs3_FCE (pProbaDataModel, process_data);
    if (is_fc ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_FC  (pProbaDataModel, process_data);
    if (is_e  ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_E   (pProbaDataModel, process_data);
    if (is_cu ) tmp_result = pMainObject->AddWithDialogProcess_Prs3_CU  (pProbaDataModel, process_data);
    Q_UNUSED (tmp_result)
*/
//  if (is_fc ) tmp_result = pMainObject->AddWithDialogProcess_Shear  (pProbaDataModel, process_data);
    tmp_result = pMainObject->AddWithDialogProcess_Shear  (pProbaDataModel, process_data);

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
/*
    Q_UNUSED (is_fce);
    Q_UNUSED (is_e  );
    Q_UNUSED (is_cu );
    Q_UNUSED (tmp_result);
*/
}
void WidgetTwoPanels :: SlotViewProcessOfExperiment_Shear    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам одноплоскостного среза
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();
/*
    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();
*/
    bool tmp_result = false;
    TDBTableProcess_Shear process_data;
#ifdef __DELETED_FRAGMENT__
//  tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fce) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fc ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FC  (pProbaDataModel/*, process_data*/);
    if (is_e  ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_E   (pProbaDataModel/*, process_data*/);
    if (is_cu ) tmp_result = pMainObject->ViewWithDialogProcess_Prs3_CU  (pProbaDataModel/*, process_data*/);
#endif /*__DELETED_FRAGMENT__*/
    Q_UNUSED (tmp_result)
    tmp_result = pMainObject->ViewWithDialogProcess_Shear (pProbaDataModel/*, process_data*/);

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotCorrectProcessOfExperiment_Shear ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам одноплоскостного среза
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();
/*
    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();
*/
    bool tmp_result = false;
    TDBTableProcess_Shear process_data;
#ifdef __DELETED_FRAGMENT__
//  tmp_result = pMainObject->EditWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fce) tmp_result = pMainObject->EditWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fc ) tmp_result = pMainObject->EditWithDialogProcess_Prs3_FC  (pProbaDataModel/*, process_data*/);
    if (is_e  ) tmp_result = pMainObject->EditWithDialogProcess_Prs3_E   (pProbaDataModel/*, process_data*/);
    if (is_cu ) tmp_result = pMainObject->EditWithDialogProcess_Prs3_CU  (pProbaDataModel/*, process_data*/);
#endif /*__DELETED_FRAGMENT__*/
    tmp_result = pMainObject->EditWithDialogProcess_Shear (pProbaDataModel/*, process_data*/);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotDeleteProcessOfExperiment_Shear  ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам одноплоскостного среза
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();
/*
    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();
*/
    bool tmp_result = false;
//  tmp_result = pMainObject->DelWithDialogProcess_Prs3_FCE (proba.ID);
/*
    if (is_fce) tmp_result = pMainObject->DelWithDialogProcess_Prs3_FCE (proba.ID);
    if (is_fc ) tmp_result = pMainObject->DelWithDialogProcess_Prs3_FC  (proba.ID);
    if (is_e  ) tmp_result = pMainObject->DelWithDialogProcess_Prs3_E   (proba.ID);
    if (is_cu ) tmp_result = pMainObject->DelWithDialogProcess_Prs3_CU  (proba.ID);
*/
    tmp_result = pMainObject->DelWithDialogProcess_Shear (proba.ID);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotDeleteReportOfProcess_Shear ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам одноплоскостного среза
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();
/*
    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();
*/
    bool tmp_result = false;
/*
    if (is_fce) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_FCE (pProbaDataModel);
    if (is_fc ) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_FC  (pProbaDataModel);
    if (is_e  ) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_E   (pProbaDataModel);
    if (is_cu ) tmp_result = pMainObject->DelWithDialogReportOfProcess_Prs3_CU  (pProbaDataModel);
*/
    tmp_result = pMainObject->DelWithDialogReportOfProcess_Shear (pProbaDataModel);

    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotMakeReportOfProcess_Shear   ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам трёхосного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();
/*
    bool is_fce = pProbaDataModel->data (index, pdrltypeIS_PRS3_FCE).toBool();
    bool is_fc  = pProbaDataModel->data (index, pdrltypeIS_PRS3_FC ).toBool();
    bool is_e   = pProbaDataModel->data (index, pdrltypeIS_PRS3_E  ).toBool();
    bool is_cu  = pProbaDataModel->data (index, pdrltypeIS_PRS3_CU ).toBool();
*/
    bool tmp_result = false;
    TDBTableProcess_Shear process_data;
#ifdef __DELETED_FRAGMENT__
//  tmp_result = pMainObject->ViewWithDialogProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fce) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_FCE (pProbaDataModel/*, process_data*/);
    if (is_fc ) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_FC  (pProbaDataModel/*, process_data*/);
    if (is_e  ) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_E   (pProbaDataModel/*, process_data*/);
    if (is_cu ) tmp_result = pMainObject->MakeWithDialogReportOfProcess_Prs3_CU  (pProbaDataModel/*, process_data*/);
#endif /*__DELETED_FRAGMENT__*/
    tmp_result = pMainObject->MakeWithDialogReportOfProcess_Shear (pProbaDataModel, process_data);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotEditReportOfProcess_Shear ()
{
    SlotMakeReportOfProcess_Shear ();
}

void WidgetTwoPanels :: SlotViewReportOfProcess_Shear ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    tmp_result = pMainObject->ViewWithDialogReportOfProcess_Shear (pProbaDataModel);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotMakeProcessOfExperiment_FrozenCmprs    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    TDBTableProcess_FrozenCmprs process_data;
    tmp_result = pMainObject->AddWithDialogProcess_FrozenCmprs (pProbaDataModel, process_data);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotViewProcessOfExperiment_FrozenCmprs    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    TDBTableProcess_FrozenCmprs process_data;
    tmp_result = pMainObject->ViewWithDialogProcess_FrozenCmprs (pProbaDataModel/*, process_data*/);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotCorrectProcessOfExperiment_FrozenCmprs ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    TDBTableProcess_FrozenCmprs process_data;
    tmp_result = pMainObject->EditWithDialogProcess_FrozenCmprs (pProbaDataModel/*, process_data*/);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotDeleteProcessOfExperiment_FrozenCmprs  ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    tmp_result = pMainObject->DelWithDialogProcess_FrozenCmprs (proba.ID);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotDeleteReportOfProcess_FrozenCmprs ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    tmp_result = pMainObject->DelWithDialogReportOfProcess_FrozenCmprs (pProbaDataModel);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotMakeReportOfProcess_FrozenCmprs   ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    TDBTableProcess_FrozenCmprs process_data;
    tmp_result = pMainObject->MakeWithDialogReportOfProcess_FrozenCmprs (pProbaDataModel, process_data);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotEditReportOfProcess_FrozenCmprs ()
{
    SlotMakeReportOfProcess_FrozenCmprs ();
}

void WidgetTwoPanels :: SlotViewReportOfProcess_FrozenCmprs ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    tmp_result = pMainObject->ViewWithDialogReportOfProcess_FrozenCmprs (pProbaDataModel);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotMakeProcessOfExperiment_Slump    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
//  TDBTableProcess_Slump process_data;
    TDBTableProcess_Universal process_data;
    tmp_result = pMainObject->AddWithDialogProcess_Slump (pProbaDataModel, process_data);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotViewProcessOfExperiment_Slump    ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
//  TDBTableProcess_Slump process_data;
    TDBTableProcess_Universal process_data;
    tmp_result = pMainObject->ViewWithDialogProcess_Slump (pProbaDataModel/*, process_data*/);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotCorrectProcessOfExperiment_Slump ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
//  TDBTableProcess_Slump process_data;
    TDBTableProcess_Universal process_data;
    tmp_result = pMainObject->EditWithDialogProcess_Slump (pProbaDataModel/*, process_data*/);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}
void WidgetTwoPanels :: SlotDeleteProcessOfExperiment_Slump  ()
{
//  qDebug() << "Delete";

    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    tmp_result = pMainObject->DelWithDialogProcess_Slump (proba.ID);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotDeleteReportOfProcess_Slump ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
    tmp_result = pMainObject->DelWithDialogReportOfProcess_Slump (pProbaDataModel);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotMakeReportOfProcess_Slump   ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам компрессионного сжатию
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    bool tmp_result = false;
//  TDBTableProcess_Slump process_data;
    TDBTableProcess_Universal process_data;
    tmp_result = pMainObject->MakeWithDialogReportOfProcess_Slump (pProbaDataModel, process_data);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}

void WidgetTwoPanels :: SlotEditReportOfProcess_Slump ()
{
    SlotMakeReportOfProcess_Slump ();
}

void WidgetTwoPanels :: SlotViewReportOfProcess_Slump ()
{
    if (!pMainObject) return;

    // на всякий случай проверяем, что в модели pProbaDataModel выбрана действительно
    // проба, а в ней параметр, относящийся к экспериментам определения свойств просадочности
    QModelIndex index = pProbaDataTableView->selectionModel()->currentIndex ();
    TProbaDataNodeType row_type = (TProbaDataNodeType) pProbaDataModel->data(index, pdrltypeTYPE).toInt();
    if (row_type != pdrectypePROBA) return;
    if (!pProbaDataModel->data (index, pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP).toBool()) return;

    // считываем содержимое ячейки (А ЗАЧЕМ?)
    QVariant v = pProbaDataModel->data (index, pdrltypePDATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    // вызов просмотра отчёта для текущего монолита по эксперименту данного типа
    bool tmp_result = false;
    tmp_result = pMainObject->ViewWithDialogReportOfProcess_Slump (pProbaDataModel);
    Q_UNUSED (tmp_result)

    ProbaDataModelSetProbaID (pProbaDataModel, OpenedProba.ID);
    pProbaDataTableView->selectionModel()->setCurrentIndex (index, QItemSelectionModel::Select);
}



/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* делегат Combobox для выбора типа грунта в пробах (монолитах)     */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

//GruntChoiceDelegate :: GruntChoiceDelegate (QObject *parent) : QItemDelegate (parent)
GruntChoiceDelegate :: GruntChoiceDelegate (QObject *parent) : QStyledItemDelegate (parent)
{
}

/*------------------------------------------------------------------*/
QWidget *GruntChoiceDelegate :: createEditor (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED (option)
    Q_UNUSED (index )
/*
    InLineButtons *p_buttons = new InLineButtons (index, parent);
    return p_buttons;
*/
    // Определяем тип выбранной ячейки
    TProbaDataNodeType row_type = (TProbaDataNodeType) index.data (pdrltypeTYPE).toInt();
//  if (row_type == pdrectypePROBA)
    Q_UNUSED (row_type)
    {
        // если это проба, то смотрим, не формировались ли ещё по ней отчёты.
        // если отчётов не было, то можно смело править пробу, иначе
        // если ещё не давалось предупреждений, то они выдаются.

        QVariant v = index.data (pdrltypeGET_PROBA_DATA);
        TDBTableRecordProba   proba = v.value <TDBTableRecordProba> ();

//      if ( ( (proba.IsReported_Prs3_FCE () || proba.IsReported_Prs3_FC () || proba.IsReported_Prs3_E ()) ) )
        if (proba.IsReported_AnyType ())
        {
            QMessageBox msgBox;
            QString     wrn;
            wrn = "Внимание!\nПо данному монолиту есть сформированные отчёты.\nБез удаления отчётов редактирование основных параметров невозможно!";
            msgBox.setText (wrn);
            msgBox.setStandardButtons (QMessageBox::Ok);
            msgBox.setIcon            (QMessageBox::Critical);
            msgBox.setDefaultButton   (QMessageBox::Cancel);
            msgBox.exec(); // собственно выполнение запроса пользователю

            QAbstractItemModel *p_model = (QAbstractItemModel *) index.model();
            p_model->setData (index, "", pdrltypeWARNED_FLAG_RESET);

            return 0;
        }
    }

    QComboBox *p_combobox = new QComboBox (parent);
    FillGruntsComboBox (p_combobox);

//QStyle * pstyle = parent->style();
    p_combobox->setStyle (pTableHeaderStyle);

    return p_combobox;
}

/*------------------------------------------------------------------*/
void GruntChoiceDelegate :: setEditorData (QWidget *editor, const QModelIndex &index) const
{
    // в этой функции на входе данные из модели и указатель на виджет редактора
/*
    QString value = index.model()->data(index).toString();   // получаем что уже есть в модели
    InLineButtons *p_buttons = static_cast <InLineButtons *> (editor);
    p_buttons->SetLabelText ("    " + value);
*/
    QComboBox *p_combobox = static_cast <QComboBox *> (editor);
    int grunt_type = index.model()->data (index, GRUNT_ROLE).toInt();
    SelectGruntsInComboBoxByID (p_combobox, grunt_type);
}

/*------------------------------------------------------------------*/
void GruntChoiceDelegate :: setModelData (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    // сюда попадаем когда редактор делегата теряем фокус/закрывается

    Q_UNUSED (editor)
    Q_UNUSED (model )
    Q_UNUSED (index )
/*
    TmpLineEdit *fileDialog = static_cast <TmpLineEdit*> (editor);
    if (!fileDialog->getChoice().isEmpty())
    model->setData (index, fileDialog->getChoice()); // устанавливаем новое значение в модель
*/
    QComboBox *p_combobox = static_cast <QComboBox *> (editor);
    int cmb_idx    = p_combobox->currentIndex ();
    int grunt_type = p_combobox->itemData (cmb_idx).toInt ();
    model->setData (index, grunt_type, GRUNT_ROLE); // устанавливаем новое значение в модель
}
/*------------------------------------------------------------------*/
/*
void  GruntChoiceDelegate :: updateEditorGeometry (QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
}
*/
/*------------------------------------------------------------------*/
void GruntChoiceDelegate :: FillGruntsComboBox (QComboBox *pComboBox) const
{
/*
    QList <TGrunts::TGruntData> grunts;
    TGrunts :: GetGruntsData (grunts);

    pComboBox->clear ();
    for (int i=0; i<grunts.count(); i++)
    {
        pComboBox->addItem (grunts[i].Name, grunts[i].TypeID);
    }
*/
    pComboBox->clear ();
    for (int i=0; i<Soil::Count(); i++)
    {
        int     type_id = Soil::type(i).TypeID;
        QString name    = Soil::nameByTypeID(type_id);
        pComboBox->addItem (name, type_id);
    }
}
/*------------------------------------------------------------------*/
void GruntChoiceDelegate :: SelectGruntsInComboBoxByID (QComboBox *pComboBox, int TypeID) const
{
    int index = pComboBox->findData (TypeID);
    pComboBox->setCurrentIndex (index);
}

/*------------------------------------------------------------------*/
void GruntChoiceDelegate :: paint (QPainter *painter, const QStyleOptionViewItem &option,
                                   const QModelIndex &index) const
{
    QString grunt_name_text = index.data().toString ();



    QStyleOptionViewItem option1 = option;
//  option1.palette = Pallete;
    QStyledItemDelegate :: paint (painter, option1, index);
//  QItemDelegate :: paint (painter, option1, index);

/*
    QPen old_pen = painter->pen ();
//  painter->setPen (GridPen);

    // paint vertical lines
    painter->drawLine (option.rect.topRight(), option.rect.bottomRight());
    // paint horizontal lines
    if (index.column()!=1) //<-- check if column need horizontal grid lines
        painter->drawLine (option.rect.bottomLeft(), option.rect.bottomRight());

    painter->setPen (old_pen);

    QApplication::style()->drawItemText (painter,
                                        option.rect,
                                        Qt::AlignCenter,
                                        option1.palette,
                                        true,
                                        grunt_name_text);
*/

/*  пример взят с http://www.cyberforum.ru/qt/thread1696850.html
*/

    QStyleOptionComboBox t_style_option_combo_box;
    t_style_option_combo_box.currentText = QString("text");
    t_style_option_combo_box.rect = option.rect;
/*
    QApplication::style()->drawComplexControl(QStyle::CC_ComboBox, &t_style_option_combo_box, painter);
    QApplication::style()->drawItemText(painter,
                                        t_style_option_combo_box.rect,
                                        Qt::AlignCenter,
                                        QApplication::palette(),
                                        true,
//                                      t_style_option_combo_box.currentText
                                        col_number_text);

*/

/*
    QLabel label;
    label.setGeometry (option.rect);
    label.setText (QString::number(index.column() + 1));
    label.setStyle (pTableHeaderStyle);
//  label.show ();
*/

/*
    QStyleOptionHeader t_style_option_header;
    t_style_option_header.text = QString(" ");
    t_style_option_header.rect = option.rect;
    t_style_option_header.palette = Pallete;
    t_style_option_header.initFrom (pTableHeaderWidget);

//  QApplication::style()->drawControl (QStyle::CE_PushButton, &t_style_option_button, painter);
    QApplication::style()->drawControl (QStyle::CE_HeaderSection, &t_style_option_header, painter);
*/
    QStyleOptionFocusRect focus_rect;
    focus_rect.backgroundColor = QApplication::palette().color (QPalette::Background);
    focus_rect.palette = QApplication::palette();
//  pTableHeaderStyle->drawPrimitive (QStyle::PE_FrameFocusRect, &focus_rect, painter);
/*
    QApplication::style()->drawItemText (painter,
                                        t_style_option_header.rect,
                                        Qt::AlignCenter,
                                        QApplication::palette(),
                                        true,
                                        col_number_text);

*/

    /* !!!ATT!!! пример взят с http://qaru.site/questions/1742890/how-can-i-set-the-line-style-of-a-specific-cell-in-a-qtableview */
/*
    QStyleOptionViewItem option1 = option;
    option1.palette = Pallete;
    QStyledItemDelegate :: paint (painter, option1, index);

    QPen old_pen = painter->pen ();
    painter->setPen (GridPen);

    // paint vertical lines
    painter->drawLine (option.rect.topRight(), option.rect.bottomRight());
    // paint horizontal lines
    if (index.column()!=1) //<-- check if column need horizontal grid lines
        painter->drawLine (option.rect.bottomLeft(), option.rect.bottomRight());

    painter->setPen (old_pen);

    QApplication::style()->drawItemText (painter,
                                        option.rect,
                                        Qt::AlignCenter,
                                        Pallete,
                                        true,
                                        col_number_text);
*/
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* делегат Label для отображения номеров столбцов в таблицах        */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

ColNumberDelegate :: ColNumberDelegate (QTableView *pTableView) : QStyledItemDelegate (pTableView)
{
    // create grid pen
//  int    grid_hint  = pTableView->style()->styleHint (QStyle::SH_Table_GridLineColor, new QStyleOptionViewItemV4());
    int    grid_hint  = pTableView->style()->styleHint (QStyle::SH_Table_GridLineColor, new QStyleOptionViewItem());
    QColor grid_color = static_cast <QRgb> (grid_hint);
    GridPen = QPen (grid_color, 0, pTableView->gridStyle());
    Pallete = pTableView->horizontalHeader()->palette ();
}

/*------------------------------------------------------------------*/
void ColNumberDelegate :: paint (QPainter *painter, const QStyleOptionViewItem &option,
                                 const QModelIndex &index) const
{
/*  пример взят с http://www.cyberforum.ru/qt/thread1696850.html
*/
/*
    QStyleOptionComboBox t_style_option_combo_box;
    t_style_option_combo_box.currentText = QString("text");
    t_style_option_combo_box.rect = option.rect;

    QApplication::style()->drawComplexControl(QStyle::CC_ComboBox, &t_style_option_combo_box, painter);
    QApplication::style()->drawItemText(painter,
                                        t_style_option_combo_box.rect,
                                        Qt::AlignCenter,
                                        QApplication::palette(),
                                        true,
                                        t_style_option_combo_box.currentText);
*/
/*
    QLabel label;
    label.setGeometry (option.rect);
    label.setText (QString::number(index.column() + 1));
    label.setStyle (pTableHeaderStyle);
//  label.show ();
*/

    QString col_number_text = QString::number (index.column() + 1);

    QVariant var_val = index.data();
    if (var_val != QVariant()) col_number_text = var_val.toString();
/*
    QStyleOptionHeader t_style_option_header;
    t_style_option_header.text = QString(" ");
    t_style_option_header.rect = option.rect;
    t_style_option_header.palette = Pallete;
    t_style_option_header.initFrom (pTableHeaderWidget);

//  QApplication::style()->drawControl (QStyle::CE_PushButton, &t_style_option_button, painter);
    QApplication::style()->drawControl (QStyle::CE_HeaderSection, &t_style_option_header, painter);
*/
    QStyleOptionFocusRect focus_rect;
    focus_rect.backgroundColor = QApplication::palette().color (QPalette::Background);
    focus_rect.palette = QApplication::palette();
//  pTableHeaderStyle->drawPrimitive (QStyle::PE_FrameFocusRect, &focus_rect, painter);
/*
    QApplication::style()->drawItemText (painter,
                                        t_style_option_header.rect,
                                        Qt::AlignCenter,
                                        QApplication::palette(),
                                        true,
                                        col_number_text);

*/

    /* !!!ATT!!! пример взят с http://qaru.site/questions/1742890/how-can-i-set-the-line-style-of-a-specific-cell-in-a-qtableview */

    QStyleOptionViewItem option1 = option;
    option1.palette = Pallete;
/*
    option1.palette.setColor (QPalette::Base  , QColor(255, 122, 128));
    option1.palette.setColor (QPalette::Button, QColor(  0, 122, 128));
//  option1.palette.setColor (QPalette::All   , QColor(  0, 122, 128));
    option1.palette.setColor (QPalette::AlternateBase, QColor(255,  11,  11));
    option1.palette.setColor (QPalette::ToolTipBase  , QColor(255,  11,  11));
*/
//  QStyledItemDelegate :: paint (painter, option1, index);

    QPen old_pen = painter->pen ();
    painter->setPen (GridPen);

    // paint vertical lines
    painter->drawLine (option.rect.topRight(), option.rect.bottomRight());
    // paint horizontal lines
    if (index.column()!=1) //<-- check if column need horizontal grid lines
        painter->drawLine (option.rect.bottomLeft(), option.rect.bottomRight());

    painter->setPen (old_pen);

    QApplication::style()->drawItemText (painter,
                                        option.rect,
                                        Qt::AlignCenter,
                                        option1.palette,
                                        true,
                                        col_number_text);

}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* делегат NumpadSpinBox для ввода числовых значений параметров     */
/* грунта в пробах (монолитах)                                      */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
//GruntChoiceDelegate :: GruntChoiceDelegate (QObject *parent) : QItemDelegate (parent)
NumpadSpinBoxDelegate :: NumpadSpinBoxDelegate (QObject *parent) : QStyledItemDelegate (parent)
{
}
/*------------------------------------------------------------------*/
QWidget *NumpadSpinBoxDelegate :: createEditor (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED (option)
//  Q_UNUSED (index )

    // Определяем тип выбранной ячейки
    TProbaDataNodeType row_type = (TProbaDataNodeType) index.data (pdrltypeTYPE).toInt();
    if (row_type == pdrectypePROBA)
    {
        // если это проба, то смотрим, не формировались ли ещё по ней отчёты.
        // если отчётов не было, то можно смело править пробу, иначе
        // если ещё не давалось предупреждений, то они выдаются.

        QVariant v = index.data (pdrltypeGET_PROBA_DATA);
        TDBTableRecordProba   proba = v.value <TDBTableRecordProba> ();

        bool already_warned = index.data (pdrltypeWARNED_FLAG_GET).toBool();

//      if ( (!already_warned) && ( (proba.IsReported_Prs3_FCE () || proba.IsReported_Prs3_FC () || proba.IsReported_Prs3_E ()) ) )
        if ( (!already_warned) && (proba.IsReported_AnyType()) )
        {
            QMessageBox msgBox;
            QString     wrn;
            wrn = "Внимание!\nПо данному монолиту сформирован отчёт.\nВы уверены, что хотите редактировать параметры грунта?";
            msgBox.setText (wrn);
            msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
            msgBox.setIcon            (QMessageBox::Warning);
            msgBox.setDefaultButton   (QMessageBox::Cancel);
            int res = msgBox.exec(); // собственно выполнение запроса пользователю
            if (res != QMessageBox::Ok) return 0;
        }

        QAbstractItemModel *p_model = (QAbstractItemModel *) index.model();
        p_model->setData (index, "", pdrltypeWARNED_FLAG_SET);

    }

    QNumpadSpinBox *p_spinbox = new QNumpadSpinBox (parent);
    p_spinbox->setStyle (pTableHeaderStyle);
    p_spinbox->setMinimumWidth (100);

    // !!!ATT!!! в будущем сделать эти настройки зависящими от того, какой параметр вводится
    p_spinbox->setMinimum  (-1.0e5);
    p_spinbox->setMaximum  ( 1.0e5);
    p_spinbox->setDecimals (3);

    return p_spinbox;
}

/*------------------------------------------------------------------*/
void NumpadSpinBoxDelegate :: setEditorData (QWidget *editor, const QModelIndex &index) const
{
    // в этой функции на входе данные из модели и указатель на виджет редактора
    double value = index.model()->data(index).toDouble ();
    QNumpadSpinBox *p_spinbox = static_cast <QNumpadSpinBox *> (editor);
    p_spinbox->setValue (value);
}

/*------------------------------------------------------------------*/
void NumpadSpinBoxDelegate :: setModelData (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    // сюда попадаем когда редактор делегата теряем фокус/закрывается

    Q_UNUSED (editor)
    Q_UNUSED (model )
    Q_UNUSED (index )

    QNumpadSpinBox *p_spinbox = static_cast <QNumpadSpinBox *> (editor);
    double value = p_spinbox->value ();
    model->setData (index, value); // устанавливаем новое значение в модель
}
/*------------------------------------------------------------------*/
void NumpadSpinBoxDelegate :: paint (QPainter *painter, const QStyleOptionViewItem &option,
                                   const QModelIndex &index) const
{
    QString value_text = index.data().toString ();



    QStyleOptionViewItem option1 = option;
//  option1.palette = Pallete;
    QStyledItemDelegate :: paint (painter, option1, index);
//  QItemDelegate :: paint (painter, option1, index);

    QStyleOptionSpinBox t_style_option_spin_box;
//  t_style_option_spin_box. = QString("text");
    t_style_option_spin_box.rect = option.rect;

    QStyleOptionFocusRect focus_rect;
    focus_rect.backgroundColor = QApplication::palette().color (QPalette::Background);
    focus_rect.palette = QApplication::palette();
}

/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* делегат DeepEditSpinBox для ввода значений глубины взятия пробы  */
/* Нужен только для того, чтобы перед началом редактирования        */
/* проверить, а можно ли редактировать данную пробу?                */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DeepEditSpinBoxDelegate :: DeepEditSpinBoxDelegate (QObject *parent) : QStyledItemDelegate (parent)
{
}
/*------------------------------------------------------------------*/
QWidget *DeepEditSpinBoxDelegate :: createEditor (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED (option)
//  Q_UNUSED (index )

    // Определяем тип выбранной ячейки
    TProbaDataNodeType row_type = (TProbaDataNodeType) index.data (pdrltypeTYPE).toInt();
    if (row_type == pdrectypePROBA)
    {
        // если это проба, то смотрим, не формировались ли ещё по ней отчёты.
        // если отчётов не было, то можно смело править пробу, иначе
        // если ещё не давалось предупреждений, то они выдаются.

        QVariant v = index.data (pdrltypeGET_PROBA_DATA);
        TDBTableRecordProba   proba = v.value <TDBTableRecordProba> ();

//      if ( ( (proba.IsReported_Prs3_FCE () || proba.IsReported_Prs3_FC () || proba.IsReported_Prs3_E ()) ) )
        if (proba.IsReported_AnyType ())
        {
            QMessageBox msgBox;
            QString     wrn;
            wrn = "Внимание!\nПо данному монолиту есть сформированные отчёты.\nБез удаления отчётов редактирование основных параметров невозможно!";
            msgBox.setText (wrn);
            msgBox.setStandardButtons (QMessageBox::Ok);
            msgBox.setIcon            (QMessageBox::Critical);
            msgBox.setDefaultButton   (QMessageBox::Cancel);
            msgBox.exec(); // собственно выполнение запроса пользователю

            QAbstractItemModel *p_model = (QAbstractItemModel *) index.model();
            p_model->setData (index, "", pdrltypeWARNED_FLAG_RESET);

            return 0;
        }
    }

    QNumpadSpinBox *p_spinbox = new QNumpadSpinBox (parent);
    p_spinbox->setStyle (pTableHeaderStyle);
    p_spinbox->setMinimumWidth (100);
    if (row_type == pdrectypePROBA) p_spinbox->setDecimals (1);
    else                            p_spinbox->setDecimals (0);
    p_spinbox->setRange (0.0, 10000.0);

    return p_spinbox;
}

/*------------------------------------------------------------------*/
void DeepEditSpinBoxDelegate :: setEditorData (QWidget *editor, const QModelIndex &index) const
{
    // в этой функции на входе данные из модели и указатель на виджет редактора
    double value = index.model()->data(index).toDouble ();
    QNumpadSpinBox *p_spinbox = static_cast <QNumpadSpinBox *> (editor);
    p_spinbox->setValue (value);
}

/*------------------------------------------------------------------*/
void DeepEditSpinBoxDelegate :: setModelData (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    // сюда попадаем когда редактор делегата теряем фокус/закрывается

    Q_UNUSED (editor)
    Q_UNUSED (model )
    Q_UNUSED (index )

    QNumpadSpinBox *p_spinbox = static_cast <QNumpadSpinBox *> (editor);
    double value = p_spinbox->value ();
    model->setData (index, value); // устанавливаем новое значение в модель
}
/*------------------------------------------------------------------*/
void DeepEditSpinBoxDelegate :: paint (QPainter *painter, const QStyleOptionViewItem &option,
                                   const QModelIndex &index) const
{
    QString value_text = index.data().toString ();



    QStyleOptionViewItem option1 = option;
//  option1.palette = Pallete;
    QStyledItemDelegate :: paint (painter, option1, index);
//  QItemDelegate :: paint (painter, option1, index);

    QStyleOptionSpinBox t_style_option_spin_box;
//  t_style_option_spin_box. = QString("text");
    t_style_option_spin_box.rect = option.rect;

    QStyleOptionFocusRect focus_rect;
    focus_rect.backgroundColor = QApplication::palette().color (QPalette::Background);
    focus_rect.palette = QApplication::palette();
}

/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* делегат ProbaNameSpinBox для ввода названия пробы                */
/* Нужен только для того, чтобы перед началом редактирования        */
/* проверить, а можно ли редактировать данную пробу?                */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
ProbaNameEditDelegate :: ProbaNameEditDelegate (QObject *parent) : QStyledItemDelegate (parent)
{
}
/*------------------------------------------------------------------*/
QWidget *ProbaNameEditDelegate :: createEditor (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED (option)
//  Q_UNUSED (index )

    // Определяем тип выбранной ячейки
    TProbaDataNodeType row_type = (TProbaDataNodeType) index.data (pdrltypeTYPE).toInt();
    if (row_type == pdrectypePROBA)
    {
        // если это проба, то смотрим, не формировались ли ещё по ней отчёты.
        // если отчётов не было, то можно смело править пробу, иначе
        // если ещё не давалось предупреждений, то они выдаются.

        QVariant v = index.data (pdrltypeGET_PROBA_DATA);
        TDBTableRecordProba   proba = v.value <TDBTableRecordProba> ();

//      if ( ( (proba.IsReported_Prs3_FCE () || proba.IsReported_Prs3_FC () || proba.IsReported_Prs3_E ()) ) )
        if (proba.IsReported_AnyType ())
        {
            QMessageBox msgBox;
            QString     wrn;
            wrn = "Внимание!\nПо данному монолиту есть сформированные отчёты.\nБез удаления отчётов редактирование основных параметров невозможно!";
            msgBox.setText (wrn);
            msgBox.setStandardButtons (QMessageBox::Ok);
            msgBox.setIcon            (QMessageBox::Critical);
            msgBox.setDefaultButton   (QMessageBox::Cancel);
            msgBox.exec(); // собственно выполнение запроса пользователю

            QAbstractItemModel *p_model = (QAbstractItemModel *) index.model();
            p_model->setData (index, "", pdrltypeWARNED_FLAG_RESET);

            return 0;
        }
    }

    QLineEdit *p_edit = new QLineEdit (parent);
    p_edit->setStyle (pTableHeaderStyle);
    p_edit->setMinimumWidth (200);

    return p_edit;
}

/*------------------------------------------------------------------*/
void ProbaNameEditDelegate :: setEditorData (QWidget *editor, const QModelIndex &index) const
{
    // в этой функции на входе данные из модели и указатель на виджет редактора
    QString value = index.model()->data(index).toString ();
    QLineEdit *p_edit = static_cast <QLineEdit *> (editor);
    p_edit->setText (value);
}

/*------------------------------------------------------------------*/
void ProbaNameEditDelegate :: setModelData (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    // сюда попадаем когда редактор делегата теряем фокус/закрывается

    Q_UNUSED (editor)
    Q_UNUSED (model )
    Q_UNUSED (index )

    QLineEdit *p_edit = static_cast <QLineEdit *> (editor);
    QString value = p_edit->text ();
    model->setData (index, value); // устанавливаем новое значение в модель
}
/*------------------------------------------------------------------*/
void ProbaNameEditDelegate :: paint (QPainter *painter, const QStyleOptionViewItem &option,
                                   const QModelIndex &index) const
{
    QString value_text = index.data().toString ();



    QStyleOptionViewItem option1 = option;
//  option1.palette = Pallete;
    QStyledItemDelegate :: paint (painter, option1, index);
//  QItemDelegate :: paint (painter, option1, index);

    QStyleOptionSpinBox t_style_option_spin_box;
//  t_style_option_spin_box. = QString("text");
    t_style_option_spin_box.rect = option.rect;

    QStyleOptionFocusRect focus_rect;
    focus_rect.backgroundColor = QApplication::palette().color (QPalette::Background);
    focus_rect.palette = QApplication::palette();
}

/*------------------------------------------------------------------*/

/*==================================================================*/
/* ТЕСТОВЫЕ СЛОТЫ                                                   */
/*==================================================================*/
void WidgetTwoPanels :: on_btnTest01_clicked()
{
    // испытание метода добавления записей обработки Prs3 - FCE
    // в базу данных
    TDBTableProcess_Prs3 proc_data;

    proc_data.ID = 1;
/* !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
    proc_data.USED_EXP_ID_FC01 = 3;
    proc_data.USED_EXP_ID_FC02 = 5;
    proc_data.USED_EXP_ID_FC03 = 1;
*/
    proc_data.USED_EXP_FC01.ExpID = 3;
    proc_data.USED_EXP_FC02.ExpID = 5;
    proc_data.USED_EXP_FC03.ExpID = 1;

    proc_data.Fi = 0.5;
    proc_data.C  = 0.001;

    pMainObject->DBAddRecProcess_Prs3_FCE (&proc_data);
}

void WidgetTwoPanels::on_btnTest02_clicked()
{
    TDBTableRecordProba proba;
    proba.ID = 12;
    pMainObject->DBDelProcessByProba_Prs3_FCE (proba);
}

void WidgetTwoPanels::on_btnTest03_clicked()
{
    // испытание метода правки записей обработки Prs3 - FCE
    // в базе данных
    TDBTableProcess_Prs3 proc_data;

    proc_data.ID = 1;
/* !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
    proc_data.USED_EXP_ID_FC01 = 1;
    proc_data.USED_EXP_ID_FC02 = 2;
    proc_data.USED_EXP_ID_FC03 = 3;
*/
    proc_data.USED_EXP_FC01.ExpID = 1;
    proc_data.USED_EXP_FC02.ExpID = 2;
    proc_data.USED_EXP_FC03.ExpID = 3;

    proc_data.Fi = 0.75;
    proc_data.C  = 0.021;

    pMainObject->DBUpdRecProcess_Prs3_FCE (&proc_data);
}

void WidgetTwoPanels::on_btnTest04_clicked()
{
    // испытание метода удаления записей обработки Prs3 - FCE
    // в базе данных
    TDBTableProcess_Prs3 proc_data;

    proc_data.ID = 1;
/* !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
    proc_data.USED_EXP_ID_FC01 = 1;
    proc_data.USED_EXP_ID_FC02 = 2;
    proc_data.USED_EXP_ID_FC03 = 3;
*/
    proc_data.USED_EXP_FC01.ExpID = 1;
    proc_data.USED_EXP_FC02.ExpID = 2;
    proc_data.USED_EXP_FC03.ExpID = 3;

    proc_data.Fi = 0.75;
    proc_data.C  = 0.021;

    pMainObject->DBDelRecProcess_Prs3_FCE (&proc_data);
}

void WidgetTwoPanels::on_btnTest05_clicked()
{
    TDBTableProcess_Prs3 proc_data;

    proc_data.ID = 1;

    bool tmp_res;

    tmp_res = pMainObject->DBGetRecProcess_Prs3_FCE (&proc_data);

    if (tmp_res)
    {
/* !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
        pMainObject->ShowMsg ("ID = " + QString::number (proc_data.ID    ) + QString ("\n") +
                              QString::number (proc_data.USED_EXP_ID_FC01) + QString ("\n") +
                              QString::number (proc_data.USED_EXP_ID_FC02) + QString ("\n") +
                              QString::number (proc_data.USED_EXP_ID_FC03) + QString ("\n") +
                              QString::number (proc_data.Get_USED_EXP_ID_OLD_E_E50()) );
*/
        pMainObject->ShowMsg ("ID = " + QString::number (proc_data.ID    ) + QString ("\n") +
                              QString::number (proc_data.USED_EXP_FC01.ExpID) + QString ("\n") +
                              QString::number (proc_data.USED_EXP_FC02.ExpID) + QString ("\n") +
                              QString::number (proc_data.USED_EXP_FC03.ExpID) + QString ("\n") +
                              QString::number (proc_data.Get_USED_EXP_ID_OLD_E_E50()) );
    }
    else
    {
        pMainObject->ShowErr ("Error!");
    }
}

void WidgetTwoPanels::on_btnTest06_clicked()
{
    TDBTableRecordProba proba;
    proba.ID = 12;

    TDBTableProcess_Prs3 proc_data;

    bool tmp_res;

    tmp_res = pMainObject->DBGetProcessByProba_Prs3_FCE (proba, &proc_data);

    if (tmp_res)
    {
        pMainObject->ShowMsg ("ID = " + QString::number (proc_data.ID    ) + QString ("\n") +
                              QString::number (proc_data.USED_EXP_FC01.ExpID) + QString ("\n") +
                              QString::number (proc_data.USED_EXP_FC02.ExpID) + QString ("\n") +
                              QString::number (proc_data.USED_EXP_FC03.ExpID) + QString ("\n") +
                              QString::number (proc_data.Get_USED_EXP_ID_OLD_E_E50()) );
    }
    else
    {
        pMainObject->ShowErr ("Error!");
    }
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void TProbaDataTableView :: edit (const QModelIndex &Index)
{
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Внимание!\nВы уверены, что хотите редактировать?";
    msgBox.setText (wrn);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return;

    QgebComplexTableView::edit (Index);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

#include "dlg_exp_fromtable_cmprs.h"

void WidgetTwoPanels::on_pushButton_clicked()
{
    Dialog_ExpFromTable_Cmprs *p_dlg = new Dialog_ExpFromTable_Cmprs (this);
    p_dlg->exec ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: on_btnSelectObrazec_clicked ()
{
    if (pProbaDataTableView == 0) return;

    QModelIndex idx;
    idx = pProbaDataTableView->selectionModel()->currentIndex ();
    if (!idx.isValid()) return;

    TProbaDataNodeType item_type;
    item_type = (TProbaDataNodeType) pProbaDataModel->data (idx, pdrltypeTYPE).toInt ();

    // формирование сигналов о выборе элемента с передачей данных этого элемента
    if (item_type == pdrectypeOBRAZEC)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = pProbaDataModel->data (idx, pdrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObrazec rec = v.value<TDBTableRecordObrazec>();
        emit SignalObrazecSelectedByButton (rec);
    }

//  ProbaDataButtonsShowHide ();
}
/*------------------------------------------------------------------*/
/*
 * Чтение/установка признака того, что включена кнопка выбора образца
 */
void WidgetTwoPanels :: ObrazecSelectButton_SetVisible (bool val)
{
    ui->btnSelectObrazec->setVisible (val);
}
bool WidgetTwoPanels :: ObrazecSelectButton_IsVisible  ()
{
    return ui->btnSelectObrazec->isVisible ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTwoPanels :: SlotPRS3_NonCombined_Hide ()
{
    HideFlag_PRS3_NonCombined = true ; ///< флаг, позволяющий скрыть в ведомостях столбцы, относящиеся к компрессионному сжатию

    if (pProbaOfObjectTableView)
    {
        int col_offset = 4;
        for (int tmp_col = (col_offset + TProbaOfObjectModel::colPRS3_FIRST); tmp_col <= (col_offset + TProbaOfObjectModel::colPRS3_DILATAN); tmp_col++)
        {
            pProbaOfObjectTableView->setColumnHidden (tmp_col, true );
        }
    }
    if (pProbaOfSkvazhinaTableView)
    {
        int col_offset = 4;
        for (int tmp_col = (col_offset + TProbaOfSkvazhinaModel::colPRS3_FIRST); tmp_col <= (col_offset + TProbaOfSkvazhinaModel::colPRS3_DILATAN); tmp_col++)
        {
            pProbaOfSkvazhinaTableView->setColumnHidden (tmp_col, true );
        }
    }
    if (pProbaDataTableView)
    {
        int col_offset = 6;
        for (int tmp_col = (col_offset + TProbaDataModel::colPRS3_FIRST); tmp_col <= (col_offset + TProbaDataModel::colPRS3_DILATAN); tmp_col++)
        {
            pProbaDataTableView->setColumnHidden (tmp_col, true );
        }
    }
}
void WidgetTwoPanels :: SlotPRS3_NonCombined_Show ()
{
    HideFlag_PRS3_NonCombined = false; ///< флаг, позволяющий скрыть в ведомостях столбцы, относящиеся к компрессионному сжатию

    if (pProbaOfObjectTableView)
    {
        int col_offset = 4;
        for (int tmp_col = (col_offset + TProbaOfObjectModel::colPRS3_FIRST); tmp_col <= (col_offset + TProbaOfObjectModel::colPRS3_DILATAN); tmp_col++)
        {
            pProbaOfObjectTableView->setColumnHidden (tmp_col, false);
        }

        // скрытие столбца E при пасчёте Fi, C и столбцов Fi, C при расчёте E
        pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colPRS3_FC_E, true );
        pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colPRS3_E_FI, true );
        pProbaOfObjectTableView->setColumnHidden (col_offset + TProbaOfObjectModel::colPRS3_E_C , true );
    }
    if (pProbaOfSkvazhinaTableView)
    {
        int col_offset = 4;
        for (int tmp_col = (col_offset + TProbaOfSkvazhinaModel::colPRS3_FIRST); tmp_col <= (col_offset + TProbaOfSkvazhinaModel::colPRS3_DILATAN); tmp_col++)
        {
            pProbaOfSkvazhinaTableView->setColumnHidden (tmp_col, false);
        }

        // скрытие столбца E при пасчёте Fi, C и столбцов Fi, C при расчёте E
        pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colPRS3_FC_E, true );
        pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colPRS3_E_FI, true );
        pProbaOfSkvazhinaTableView->setColumnHidden (col_offset + TProbaOfSkvazhinaModel::colPRS3_E_C , true );
    }
    if (pProbaDataTableView)
    {
        int col_offset = 6;
        for (int tmp_col = (col_offset + TProbaDataModel::colPRS3_FIRST); tmp_col <= (col_offset + TProbaDataModel::colPRS3_DILATAN); tmp_col++)
        {
            pProbaDataTableView->setColumnHidden (tmp_col, false);
        }

        // скрытие столбца E при пасчёте Fi, C и столбцов Fi, C при расчёте E
        pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colPRS3_FC_E, true );
        pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colPRS3_E_FI, true );
        pProbaDataTableView->setColumnHidden (col_offset + TProbaDataModel::colPRS3_E_C , true );
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

