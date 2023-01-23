#include "widgettreeview.h"
#include "ui_widgettreeview.h"

#include <QMessageBox>

#include "dlg_onerecobjects.h"
#include "dlg_onerecskvazhina.h"
#include "dlg_onerecproba.h"
#include "dlg_onerecobrazec.h"
//#include "dialogonerecexperimentmetadata.h"

#include "widgettreebuttons.h"


static TInLineSignals InLineSignals;

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
WidgetTreeView :: WidgetTreeView (QWidget *argpParent) :
    QWidget (argpParent),
    ui(new Ui::WidgetTreeView)
{
    ui->setupUi(this);

    pMainObject = 0;
    SetCommonParams ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
WidgetTreeView::~WidgetTreeView()
{
    delete ui;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
//void WidgetTreeView :: SetMainObject (ProbaSelect *argpMainObject)
void WidgetTreeView :: SetMainObject (TDataManager *argpMainObject)
{
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    TDBSignals *p_signals = pMainObject->GetDBSignals ();

    QObject :: connect (p_signals, SIGNAL(SignalDataOpened ()), this, SLOT (SlotOnDataBaseStatusChanged ()));
    QObject :: connect (p_signals, SIGNAL(SignalDataClosed ()), this, SLOT (SlotOnDataBaseStatusChanged ()));

    SetCommonParams ();

//  QObject :: connect (ui->treeView->selectionModel(), SIGNAL(currentChanged(const QModelIndex &, const QModelIndex &)), p_signals, SIGNAL(SignalItemSelected()));

    QObject :: connect (&InLineSignals, SIGNAL(SignalAddRecord  ()), this, SLOT (SlotElementAdd      ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalDelRecord  ()), this, SLOT (SlotElementDel      ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalViewRecord ()), this, SLOT (SlotElementEdit     ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalEditRecord ()), this, SLOT (SlotElementView     ()));
//  QObject :: connect (&InLineSignals, SIGNAL(ClickedButtonAddChild ()), this, SLOT (SlotElementAddChild ()));

    QObject :: connect (&InLineSignals, SIGNAL(SignalObjectView    ()), this, SLOT (SlotObjectView    ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalObjectEdit    ()), this, SLOT (SlotObjectEdit    ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalObjectDel     ()), this, SLOT (SlotObjectDel     ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalObjectAdd     ()), this, SLOT (SlotObjectAdd     ()));

    QObject :: connect (&InLineSignals, SIGNAL(SignalSkvazhinaView ()), this, SLOT (SlotSkvazhinaView ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalSkvazhinaEdit ()), this, SLOT (SlotSkvazhinaEdit ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalSkvazhinaDel  ()), this, SLOT (SlotSkvazhinaDel  ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalSkvazhinaAdd  ()), this, SLOT (SlotSkvazhinaAdd  ()));

    QObject :: connect (&InLineSignals, SIGNAL(SignalProbaView     ()), this, SLOT (SlotProbaView     ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalProbaEdit     ()), this, SLOT (SlotProbaEdit     ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalProbaDel      ()), this, SLOT (SlotProbaDel      ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalProbaAdd      ()), this, SLOT (SlotProbaAdd      ()));

    QObject :: connect (&InLineSignals, SIGNAL(SignalObrazecView   ()), this, SLOT (SlotObrazecView   ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalObrazecEdit   ()), this, SLOT (SlotObrazecEdit   ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalObrazecDel    ()), this, SLOT (SlotObrazecDel    ()));
    QObject :: connect (&InLineSignals, SIGNAL(SignalObrazecAdd    ()), this, SLOT (SlotObrazecAdd    ()));
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
void WidgetTreeView :: SetDM (TDataManager *argpDM)
{
    pDM = argpDM;
    if (pDM == 0) return;

    QObject :: connect (pDM, SIGNAL(SignalDataOpened ()), this, SLOT (SlotOnDataBaseStatusChanged ()));
    QObject :: connect (pDM, SIGNAL(SignalDataClosed ()), this, SLOT (SlotOnDataBaseStatusChanged ()));

    SetCommonParams ();
}
*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotOnDataBaseStatusChanged ()
{
    if (pMainObject == 0) return;

    // подсоединение древовидной модели данных (вернее, к её Proxy-оболочке)
    ui->treeView->setModel (pMainObject->GetpTreeProxyModel ());

    QObject :: connect (ui->treeView->selectionModel(), SIGNAL(currentChanged(const QModelIndex &, const QModelIndex &)), this, SLOT(SlotCurrentChanged()));

    SetCommonParams ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotCurrentChanged ()
{
    emit SignalCurrentChanged ();

    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy; // индекс выделенного элемента (отностися к Proxy-модели)
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();

    // смотрим, какой элемент древовидной структуры сейчас выбран
    // Если ничего не выбрано, то производится выход
    idx_proxy = ui->treeView->selectionModel()->currentIndex (); /* индекс выбранного элемента в proxy-модели */
    if (!idx_proxy.isValid())
    {
//      ShowWrn ("Не выбран элемент для редактирования!");
        return;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         /* индекс выбранного элемента в основной модели данных */
        if (!idx_main.isValid()) return; //{ShowErr ("Ошибка E0V01"); return;}
        item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
    }

    // формирование сигналов о выборе элемента с передачей данных этого элемента
    if (item_type == trndtypeOBJECT)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObject rec = v.value<TDBTableRecordObject>();
        emit SignalCurrChangedToObject (rec);
    }
    else if (item_type == trndtypeSKVAZHINA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordSkvazhina rec = v.value<TDBTableRecordSkvazhina>();
        emit SignalCurrChangedToSkvazhina (rec);
    }
    else if (item_type == trndtypePROBA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordProba rec = v.value<TDBTableRecordProba>();
        emit SignalCurrChangedToProba (rec);
    }
    else if (item_type == trndtypeOBRAZEC)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObrazec rec = v.value<TDBTableRecordObrazec>();
        emit SignalCurrChangedToObrazec (rec);
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeView :: SetCommonParams ()
{
    // Разрешаем выделение строк
    ui->treeView->setSelectionBehavior (QAbstractItemView::SelectRows);
    // Устанавливаем режим выделения лишь одно строки в таблице
    ui->treeView->setSelectionMode (QAbstractItemView::SingleSelection);
//  ui->treeView->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->treeView->setEditTriggers (QAbstractItemView::SelectedClicked | QAbstractItemView::AnyKeyPressed | QAbstractItemView::CurrentChanged);
    ui->treeView->setSortingEnabled (true);
    ui->treeView->setColumnHidden (1, true);
    ui->treeView->setColumnHidden (2, true);
    ui->treeView->setColumnHidden (3, true);
    // делаем чередующуюся лёгкую подсветку строчек
    ui->treeView->setAlternatingRowColors (true);
/*
    ui->treeView->setSelectionMode (QAbstractItemView::ExtendedSelection);
    ui->treeView->setDragEnabled (true);
    ui->treeView->setAcceptDrops (true);
    ui->treeView->setDropIndicatorShown (true);
*/

//  ui->treeView->setStyleSheet ("QTreeView::item:selected:active { height: 40; }");

    CChoicePathDelegate *delegate = new CChoicePathDelegate (this);
    ui->treeView->setItemDelegateForColumn (0, delegate); // вот собственно установка делегата

    ui->treeView->setHeaderHidden (true);
    return;
}
/*------------------------------------------------------------------*/
/** WidgetTreeView :: SlotElementView                               */
/** \brief вызов интерфейса просмотра объекта в древовидной         */
/**        структуре данных                                         */
/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotElementView ()
{
    // проверка того, что Plugin подключен
    if (pMainObject == 0) return;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return;

    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy; // индекс выделенного элемента (отностися к Proxy-модели)
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();

    // смотрим, какой элемент древовидной структуры сейчас выбран, чтобы
    // знать, что будем просматривать. Если ничего не выбрано, то и
    // просматривать нечего -
    // даётся соответствующее сообщение и производится выход
    idx_proxy = ui->treeView->selectionModel()->currentIndex (); /* индекс выбранного элемента в proxy-модели */
    if (!idx_proxy.isValid())
    {
        pMainObject->ShowWrn ("Не выбран элемент для просмотра!");
        return;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         /* индекс выбранного элемента в основной модели данных */
        if (!idx_main.isValid()) {pMainObject->ShowErr ("Ошибка E0V01"); return;}
        item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
    }

    /* -- просмотр элементов типа "объект" -- */

    if (item_type == trndtypeOBJECT)
    {
        pMainObject->ViewWithDialogObject (idx_main);
    }

    /* -- просмотр элементов типа "скважина" -- */

    else if (item_type == trndtypeSKVAZHINA)
    {
        pMainObject->ViewWithDialogSkvazhina (idx_main);
    }

    /* -- просмотр элементов типа "проба (монолит)" -- */

    else if (item_type == trndtypePROBA)
    {
        pMainObject->ViewWithDialogProba (idx_main);
    }

    /* -- просмотр элементов типа "образец (описатель эксперимента)" -- */

    else if (item_type == trndtypeOBRAZEC)
    {
        pMainObject->ViewWithDialogObrazec (idx_main);
    }

#ifdef __DELETED_FRAGMENT__
    /* -- просмотр элементов типа "описатель эксперимента" -- */

    else if (item_type == trndtypeEXPERIMENT_META_DATA)
    {
        pMainObject->ViewWithDialogExperimentMetaData (idx_main);
    }
#endif /*__DELETED_FRAGMENT__*/

}

/*------------------------------------------------------------------*/
/** WidgetTreeView :: SlotElementEdit                               */
/** \brief вызов интерфейса редактирования объекта в древовидной    */
/**        структуре данных                                         */
/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotElementEdit ()
{
    // проверка того, что Plugin подключен
    if (pMainObject == 0) return;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return;

    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy; // индекс выделенного элемента (отностися к Proxy-модели)
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();

    // смотрим, какой элемент древовидной структуры сейчас выбран, чтобы
    // знать, что будем редактировать. Если ничего не выбрано, то и
    // редактировать нечего -
    // даётся соответствующее сообщение и производится выход
    idx_proxy = ui->treeView->selectionModel()->currentIndex (); /* индекс выбранного элемента в proxy-модели */
    if (!idx_proxy.isValid())
    {
        pMainObject->ShowWrn ("Не выбран элемент для редактирования!");
        return;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         /* индекс выбранного элемента в основной модели данных */
        if (!idx_main.isValid()) {pMainObject->ShowErr ("Ошибка E0V01"); return;}
        item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
    }

    /* -- редактирование элементов типа "объект" -- */

    if (item_type == trndtypeOBJECT)
    {
        pMainObject->EditWithDialogObject (idx_main);
    }

    /* -- редактирование элементов типа "скважина" -- */

    else if (item_type == trndtypeSKVAZHINA)
    {
        pMainObject->EditWithDialogSkvazhina (idx_main);
    }

    /* -- редактирование элементов типа "проба (монолит)" -- */

    else if (item_type == trndtypePROBA)
    {
        pMainObject->EditWithDialogProba (idx_main);
    }

    /* -- редактирование элементов типа "образец (описатель эксперимента)" -- */

    else if (item_type == trndtypeOBRAZEC)
    {
        pMainObject->EditWithDialogObrazec (idx_main);
    }

#ifdef __DELETED_FRAGMENT__
    /* -- редактирование элементов типа "описатель эксперимента" -- */

    else if (item_type == trndtypeEXPERIMENT_META_DATA)
    {
        pMainObject->EditWithDialogExperimentMetaData (idx_main);
    }
#endif /*__DELETED_FRAGMENT__*/

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

}

/*------------------------------------------------------------------*/
/** WidgetTreeView :: SlotElementDel                                */
/** \brief вызов интерфейса удаления объекта в древовидной          */
/**        структуре данных                                         */
/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotElementDel ()
{
    // проверка того, что Plugin подключен
    if (pMainObject == 0) return;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return;

    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy; // индекс выделенного элемента (отностися к Proxy-модели)
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();

    // смотрим, какой элемент древовидной структуры сейчас выбран, чтобы
    // знать, что будем удалять. Если ничего не выбрано, то и
    // удалять нечего -
    // даётся соответствующее сообщение и производится выход
    idx_proxy = ui->treeView->selectionModel()->currentIndex (); /* индекс выбранного элемента в proxy-модели */
    if (!idx_proxy.isValid())
    {
        pMainObject->ShowWrn ("Не выбран элемент для удаления!");
        return;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         /* индекс выбранного элемента в основной модели данных */
        if (!idx_main.isValid()) {pMainObject->ShowErr ("Ошибка E0D01"); return;}
        item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
    }

    /* -- удаление элементов типа "объект" -- */

    if (item_type == trndtypeOBJECT)
    {
        pMainObject->DelWithDialogObject (idx_main);
    }

    /* -- удаление элементов типа "скважина" -- */

    else if (item_type == trndtypeSKVAZHINA)
    {
        pMainObject->DelWithDialogSkvazhina (idx_main);
    }

    /* -- удаление элементов типа "проба (монолит)" -- */

    else if (item_type == trndtypePROBA)
    {
        pMainObject->DelWithDialogProba (idx_main);
    }

    /* -- удаление элементов типа "образец" -- */

    else if (item_type == trndtypeOBRAZEC)
    {
        pMainObject->DelWithDialogObrazec (idx_main);
    }

#ifdef __DELETED_FRAGMENT__
    /* -- удаление элементов типа "описатель эксперимента" -- */

    else if (item_type == trndtypeEXPERIMENT_META_DATA)
    {
        pMainObject->DelWithDialogExperimentMetaData (idx_main);
    }
#endif /*__DELETED_FRAGMENT__*/

    /* обновление данных в перечне объектов */
//  RefreshData ();

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/
}

/*------------------------------------------------------------------*/
/** WidgetTreeView :: SlotElementAdd                                */
/** \brief вызов интерфейса добавления объекта в древовидной        */
/**        структуре данных                                         */
/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotElementAdd (bool AddChild)
{
    // проверка того, что Plugin подключен
    if (pMainObject == 0) return;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return;

    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy       ; // индекс выделенного элемента (отностися к Proxy-модели
    QModelIndex idx_main        ; // индекс выделенного элемента (в основной модели)
    QModelIndex idx_main_parent ; // индекс элемента (в основной модели), который будет Родительским для добавляемого
    QModelIndex idx_main_new    ; // индекс добавленного элемента в основной модели
    QModelIndex idx_proxy_new   ; // индекс добавленного элемента в proxy модели
    TDataBaseTreeNodeType item_type_parent;
    TDataBaseTreeNodeType item_type_new   ;

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();

    // запись текущих значений в диалог редактирования и его открытие

    // смотрим, какой элемент древовидной структуры сейчас выбран, чтобы
    // добавить новый элемент того же типа и привязанный к тому же Родительскому
    // элементу (если не установлен параметр AddChild) или добавить новый
    // дочерний элемент к тому, который сейчас выбран (если параметр AddChild
    // установлен). Если никакой элемент сейчас не выбран, то будет создан новый
    // элемент типа "объект" (дочерний к корневому элементу)
    idx_proxy = ui->treeView->selectionModel()->currentIndex ();
    if (!idx_proxy.isValid())
    {
        item_type_new = trndtypeOBJECT;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);
        if (!idx_main.isValid()) {pMainObject->ShowErr ("Ошибка E0A01"); return;}
        item_type_parent = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
        if (!AddChild)
        {
            idx_main_parent = idx_main.parent ();

            switch (item_type_parent)
            {
              case trndtypeOBJECT   : item_type_new = trndtypeOBJECT   ; break;
              case trndtypeSKVAZHINA: item_type_new = trndtypeSKVAZHINA; break;
              case trndtypePROBA    : item_type_new = trndtypePROBA    ; break;
              case trndtypeOBRAZEC  : item_type_new = trndtypeOBRAZEC  ; break;
              default               : item_type_new = trndtypeOBJECT   ; break;
            }
        }
        else
        {
            idx_main_parent = idx_main;

            switch (item_type_parent)
            {
              case trndtypeOBJECT   : item_type_new = trndtypeSKVAZHINA; break;
              case trndtypeSKVAZHINA: item_type_new = trndtypePROBA    ; break;
              case trndtypePROBA    : item_type_new = trndtypeOBRAZEC  ; break;
              default               : item_type_new = trndtypeOBJECT   ; break;
            }
        }
    }

    /* -- добавление элементов типа "объект" -- */

    if (item_type_new == trndtypeOBJECT)
    {
        pMainObject->AddWithDialogObject (idx_main_new);
    }

    /* -- добавление элементов типа "скважина" -- */

    else if (item_type_new == trndtypeSKVAZHINA)
    {
        pMainObject->AddWithDialogSkvazhina (idx_main_parent, idx_main_new);
    }

    /* -- добавление элементов типа "проба (монолит)" -- */

    else if (item_type_new == trndtypePROBA)
    {
        pMainObject->AddWithDialogProba (idx_main_parent, idx_main_new);
    }

    /* -- добавление элементов типа "образец (описатель эксперимента)" -- */

    else if (item_type_new == trndtypeOBRAZEC)
    {
        pMainObject->AddWithDialogObrazec (idx_main_parent, idx_main_new);
    }

#ifdef __DELETED_FRAGMENT__
    /* -- добавление элементов типа "описатель эксперимента" -- */

    else if (item_type_new == trndtypeEXPERIMENT_META_DATA)
    {
        pMainObject->AddWithDialogExperimentMetaData (idx_main_parent, idx_main_new);
    }
#endif /*__DELETED_FRAGMENT__*/


    else
    {
    }

    idx_proxy_new = p_mod_proxy->mapFromSource (idx_main_new);
    ui->treeView->selectionModel()->setCurrentIndex (idx_proxy_new, QItemSelectionModel::ClearAndSelect);

    /* обновление данных в перечне объектов */
//  RefreshData ();
#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/
}

/*------------------------------------------------------------------*/
/** WidgetTreeView :: SlotElementAddChild                           */
/** \brief вызов интерфейса добавления подчинённого объекта в дре-  */
/**        вовидной структуре данных                                */
/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotElementAddChild ()
{
    SlotElementAdd (true);
}

/*------------------------------------------------------------------*/
/*                                                                  */
/*------------------------------------------------------------------*/
bool WidgetTreeView :: GetIdxMainAndType (QModelIndex &IdxMain, TDataBaseTreeNodeType &Type)
{
    IdxMain = QModelIndex ();
    Type    = trndtypeROOT  ;

    // проверка того, что Plugin подключен
    if (pMainObject == 0) return false;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return false;

    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy; // индекс выделенного элемента (отностися к Proxy-модели)
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();

    // смотрим, какой элемент древовидной структуры сейчас выбран.
    // Если ничего не выбрано, то производится выход
    idx_proxy = ui->treeView->selectionModel()->currentIndex (); /* индекс выбранного элемента в proxy-модели */
    if (!idx_proxy.isValid())
    {
//      ShowWrn ("Не выбран элемент для просмотра!");
        return false;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         /* индекс выбранного элемента в основной модели данных */
        if (!idx_main.isValid()) {/*ShowErr ("Ошибка E0V01"); */ return false;}
        item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
    }

    IdxMain = idx_main ;
    Type    = item_type;

    return true;
}
/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotObjectView    ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeOBJECT) pMainObject->ViewWithDialogObject (idx_main);
}
void WidgetTreeView :: SlotSkvazhinaView ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeSKVAZHINA) pMainObject->ViewWithDialogSkvazhina (idx_main);
}
void WidgetTreeView :: SlotProbaView     ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypePROBA) pMainObject->ViewWithDialogProba (idx_main);
}
void WidgetTreeView :: SlotObrazecView   ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeOBRAZEC) pMainObject->ViewWithDialogObrazec (idx_main);
}
/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotObjectEdit    ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeOBJECT) pMainObject->EditWithDialogObject (idx_main);

    SlotCurrentChanged ();
}
void WidgetTreeView :: SlotSkvazhinaEdit ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeSKVAZHINA) pMainObject->EditWithDialogSkvazhina (idx_main);

    SlotCurrentChanged ();
}
void WidgetTreeView :: SlotProbaEdit     ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypePROBA) pMainObject->EditWithDialogProba (idx_main);

    SlotCurrentChanged ();
}
void WidgetTreeView :: SlotObrazecEdit   ()
//void WidgetTreeView :: SlotObrazecView   ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeOBRAZEC) pMainObject->EditWithDialogObrazec (idx_main);

    SlotCurrentChanged ();
}

/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotObjectDel     ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeOBJECT) pMainObject->DelWithDialogObject (idx_main);

    SlotCurrentChanged ();
}
void WidgetTreeView :: SlotSkvazhinaDel  ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeSKVAZHINA) pMainObject->DelWithDialogSkvazhina (idx_main);

    SlotCurrentChanged ();
}
void WidgetTreeView :: SlotProbaDel      ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypePROBA) pMainObject->DelWithDialogProba (idx_main);

    SlotCurrentChanged ();
}
void WidgetTreeView :: SlotObrazecDel    ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeOBRAZEC) pMainObject->DelWithDialogObrazec (idx_main);

    SlotCurrentChanged ();
}

/*------------------------------------------------------------------*/
void WidgetTreeView :: SlotObjectAdd     ()
{
    QModelIndex           idx_main_new   ; // индекс добавленного элемента в основной модели
    pMainObject->AddWithDialogObject (idx_main_new);

    SlotCurrentChanged ();
}
void WidgetTreeView :: SlotSkvazhinaAdd  ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    QModelIndex           idx_main_new   ; // индекс добавленного элемента в основной модели
    QModelIndex           idx_main_parent; // индекс элемента (в основной модели), который будет Родительским для добавляемого

    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeOBJECT)
    {
        idx_main_parent = idx_main;
        pMainObject->AddWithDialogSkvazhina (idx_main_parent, idx_main_new);
    }
    else if (item_type == trndtypeSKVAZHINA)
    {
        idx_main_parent = idx_main.parent ();
        pMainObject->AddWithDialogSkvazhina (idx_main_parent, idx_main_new);
    }

    SlotCurrentChanged ();
}
void WidgetTreeView :: SlotProbaAdd      ()
{
    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    QModelIndex           idx_main_new   ; // индекс добавленного элемента в основной модели
    QModelIndex           idx_main_parent; // индекс элемента (в основной модели), который будет Родительским для добавляемого

    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type == trndtypeSKVAZHINA)
    {
        idx_main_parent = idx_main;
        pMainObject->AddWithDialogProba (idx_main_parent, idx_main_new);
    }
    else if (item_type == trndtypePROBA)
    {
        idx_main_parent = idx_main.parent ();
        pMainObject->AddWithDialogProba (idx_main_parent, idx_main_new);
    }

    SlotCurrentChanged ();
}
void WidgetTreeView :: SlotObrazecAdd    ()
{
/*  ----- вариант добавления методами древовидной модели  -----
 *  ----- сейчас не используется, так как принято решение -----
 *  ----- не показывать образцы в древовидной модели      -----

    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
    QModelIndex           idx_main_new   ; // индекс добавленного элемента в основной модели
    QModelIndex           idx_main_parent; // индекс элемента (в основной модели), который будет Родительским для добавляемого

    if (!GetIdxMainAndType (idx_main, item_type)) return;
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
*/
    /* ----- вариант добавления образца напрямую через базу ----- */
    /* ----- данных, без использования древовидной модели   ----- */

    // проверка того, что указатель на DataManager задан
    if (pMainObject == 0) return;
    // проверка того, что соединение с БД установлено
    if (!pMainObject->IsConnectedDB ()) return;

    QModelIndex           idx_main ; // индекс выделенного элемента в основной модели
    TDataBaseTreeNodeType item_type;
//  QModelIndex           idx_main_new   ; // индекс добавленного элемента в основной модели
//  QModelIndex           idx_main_parent; // индекс элемента (в основной модели), который будет Родительским для добавляемого

    if (!GetIdxMainAndType (idx_main, item_type)) return;
    if (item_type != trndtypePROBA) return;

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

    SlotCurrentChanged ();
}

/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeView :: ConnectToButtons (WidgetTreeButtons *pButtons)
{
    QObject :: connect (pButtons, SIGNAL(ClickedButtonAdd      ()), this, SLOT (SlotElementAdd      ()));
    QObject :: connect (pButtons, SIGNAL(ClickedButtonDel      ()), this, SLOT (SlotElementDel      ()));
    QObject :: connect (pButtons, SIGNAL(ClickedButtonEdit     ()), this, SLOT (SlotElementEdit     ()));
    QObject :: connect (pButtons, SIGNAL(ClickedButtonView     ()), this, SLOT (SlotElementView     ()));
    QObject :: connect (pButtons, SIGNAL(ClickedButtonAddChild ()), this, SLOT (SlotElementAddChild ()));
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
QModelIndex WidgetTreeView :: SelectedElementIndex ()
{
    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy; // индекс выделенного элемента (отностися к Proxy-модели)
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();
    Q_UNUSED (p_mod_main)

    // смотрим, какой элемент древовидной структуры сейчас выбран
    // Если ничего не выбрано, то производится выход
    idx_proxy = ui->treeView->selectionModel()->currentIndex (); /* индекс выбранного элемента в proxy-модели */
    if (idx_proxy.isValid())
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         /* индекс выбранного элемента в основной модели данных */
        if (!idx_main.isValid()) return QModelIndex ();
        return idx_main;
    }
    else return QModelIndex ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void        WidgetTreeView :: SelectElementByIndex (QModelIndex TreeModelIndex)
{
    QSortFilterProxyModel *p_mod_proxy; // proxy-модель
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    QModelIndex idx_proxy; // индекс выделенного элемента (отностися к Proxy-модели)
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели

    // предварительные действия: получение привязки к моделям
    p_mod_proxy = pMainObject->GetpTreeProxyModel ();
    p_mod_main  = pMainObject->GetpTreeModel      ();
    Q_UNUSED (p_mod_main)

    idx_main  = TreeModelIndex;
    idx_proxy = p_mod_proxy->mapFromSource (idx_main);

    ui->treeView->selectionModel()->setCurrentIndex (idx_proxy, QItemSelectionModel::Select);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void        WidgetTreeView :: SelectProbaByID      (int ProbaID)
{
    // предварительные действия: получение привязки к моделям
    TDataBaseTreeModel    *p_mod_main ; // основная модель древовидной структуры
    p_mod_main  = static_cast <TDataBaseTreeModel *> (pMainObject->GetpTreeModel ());

    QModelIndex idx_main = p_mod_main->ModelIndexByID_Proba (ProbaID);
    SelectElementByIndex (idx_main);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* метода принудительного обновления отображения древовидной        */
/* структуры (без этого данные на нём почему-то сами в некоторых    */
/* случаях не обновляются)                                          */
/*------------------------------------------------------------------*/
#include <QEvent>
#include <QMouseEvent>

void WidgetTreeView :: TreeViewUpdate ()
{
    // имитация события движения мышки на элементе отображения данных в виде дерева
    // так как без этого данные на нём почему-то сами не обновятся
/*
    QMouseEvent eve(QEvent::MouseMove, QPoint(100,100),
                    Qt::NoButton,
                    Qt::NoButton,
                    Qt::NoModifier
                   );
//  ui->treeView->mouseMoveEvent (&eve);
    QApplication::sendEvent (ui->treeView, &eve);
*/
    ui->treeView->hide ();
    ui->treeView->show ();

    return;
}
/*------------------------------------------------------------------*/



/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*           тестирование делегата для древовидной модели           */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
#include <QLineedit>
#include <QToolButton>
#include <QItemDelegate>
#include <QStyleOptionViewItem>
/*
TmpLineEdit :: TmpLineEdit (const QModelIndex &index, QWidget *parent) : QLineEdit (parent)
{
    this->setText (index.data().toString());
    clearButton = new QToolButton (this);
}
void TmpLineEdit :: pressButton ()
{
}
void TmpLineEdit :: resizeEvent (QResizeEvent *)
{
}
*/
InLineButtons :: InLineButtons (const QModelIndex &index, QWidget *parent) : QWidget (parent)
{
    // предварительное обнуление указателей на
    // динамически создаваемые элементы
    pLabel      = 0;
    pViewButton = 0;
    pEditButton = 0;
    pAddButton  = 0;
    pDelButton  = 0;
    pLayout     = 0;

    pButtonL1AddSkvazhina  = 0;

    pButtonL1AddObject     = 0;
    pButtonL1DelObject     = 0;
    pButtonL1EditObject    = 0;
    pButtonL1ViewObject    = 0;

    pButtonL2AddProba      = 0;

    pButtonL2AddSkvazhina  = 0;
    pButtonL2DelSkvazhina  = 0;
    pButtonL2EditSkvazhina = 0;
    pButtonL2VieSkvazhina  = 0;

    pButtonL3AddObrazec    = 0;
    pButtonL3AddExperiment = 0;
    pButtonL3AddObrab      = 0;

    pButtonL3AddProba      = 0;
    pButtonL3DelProba      = 0;
    pButtonL3EditProba     = 0;
    pButtonL3VieProba      = 0;

    // создание Layout
    pLayout = new QHBoxLayout ();
    pLayout->setSizeConstraint (QLayout::SetMaximumSize);
    pLayout->setMargin  (0);
    pLayout->setSpacing (0);

    // определяем тип строки, которая была выбрана
    int node_type = index.data (trrltypeTYPE).toInt ();

    // если была выбрана строка, относящаяся к объекту
    if      (node_type == trndtypeOBJECT   )
    {
        // элементы для строки - объекта
        pButtonL1AddSkvazhina = new QToolButton ();
        pButtonL1AddSkvazhina->setIcon     (QIcon(":/PICS/skvazhina_add_m.png"));
        pButtonL1AddSkvazhina->setIconSize (QSize(30, 30));
        pButtonL1AddSkvazhina->setMaximumWidth  (35);
        pButtonL1AddSkvazhina->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL1AddSkvazhina);
        QObject :: connect (pButtonL1AddSkvazhina, SIGNAL(clicked()), this, SLOT(SlotPressButtonSkvazhinaAdd ()));

        pButtonL1EditObject   = new QToolButton ();
        pButtonL1EditObject->setIcon     (QIcon(":/PICS/Edit_m.png"));
        pButtonL1EditObject->setIconSize (QSize(30, 30));
        pButtonL1EditObject->setMaximumWidth  (35);
        pButtonL1EditObject->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL1EditObject);
        QObject :: connect (pButtonL1EditObject, SIGNAL(clicked()), this, SLOT(SlotPressButtonObjectEdit ()));
/*
        pButtonL1AddObject    = new QToolButton ();
        pButtonL1AddObject->setIcon     (QIcon(":/PICS/Add_m.png"));
        pButtonL1AddObject->setIconSize (QSize(30, 30));
        pButtonL1AddObject->setMaximumWidth  (35);
        pButtonL1AddObject->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL1AddObject);
        QObject :: connect (pButtonL1AddObject, SIGNAL(clicked()), this, SLOT(SlotPressButtonObjectAdd  ()));
*/
        pButtonL1DelObject    = new QToolButton ();
        pButtonL1DelObject->setIcon     (QIcon(":/PICS/Del_m.png"));
        pButtonL1DelObject->setIconSize (QSize(30, 30));
        pButtonL1DelObject->setMaximumWidth  (35);
        pButtonL1DelObject->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL1DelObject);
        QObject :: connect (pButtonL1DelObject, SIGNAL(clicked()), this, SLOT(SlotPressButtonObjectDel  ()));

//      pButtonL1ViewObject   = new QToolButton ();
    }
    // если была выбрана строка, относящаяся к скважине
    else if (node_type == trndtypeSKVAZHINA)
    {
        // элементы для строки - скважины
        pButtonL2AddProba = new QToolButton ();
        pButtonL2AddProba->setIcon     (QIcon(":/PICS/proba_add_m.png"));
        pButtonL2AddProba->setIconSize (QSize(30, 30));
        pButtonL2AddProba->setMaximumWidth  (35);
        pButtonL2AddProba->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL2AddProba);
        QObject :: connect (pButtonL2AddProba, SIGNAL(clicked()), this, SLOT(SlotPressButtonProbaAdd ()));

        pButtonL2EditSkvazhina   = new QToolButton ();
        pButtonL2EditSkvazhina->setIcon     (QIcon(":/PICS/Edit_m.png"));
        pButtonL2EditSkvazhina->setIconSize (QSize(30, 30));
        pButtonL2EditSkvazhina->setMaximumWidth  (35);
        pButtonL2EditSkvazhina->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL2EditSkvazhina);
        QObject :: connect (pButtonL2EditSkvazhina, SIGNAL(clicked()), this, SLOT(SlotPressButtonSkvazhinaEdit ()));
/*
        pButtonL2AddSkvazhina    = new QToolButton ();
        pButtonL2AddSkvazhina->setIcon     (QIcon(":/PICS/Add_m.png"));
        pButtonL2AddSkvazhina->setIconSize (QSize(30, 30));
        pButtonL2AddSkvazhina->setMaximumWidth  (35);
        pButtonL2AddSkvazhina->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL2AddSkvazhina);
        QObject :: connect (pButtonL2AddSkvazhina, SIGNAL(clicked()), this, SLOT(SlotPressButtonSkvazhinaAdd  ()));
*/
        pButtonL2DelSkvazhina    = new QToolButton ();
        pButtonL2DelSkvazhina->setIcon     (QIcon(":/PICS/Del_m.png"));
        pButtonL2DelSkvazhina->setIconSize (QSize(30, 30));
        pButtonL2DelSkvazhina->setMaximumWidth  (35);
        pButtonL2DelSkvazhina->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL2DelSkvazhina);
        QObject :: connect (pButtonL2DelSkvazhina, SIGNAL(clicked()), this, SLOT(SlotPressButtonSkvazhinaDel  ()));
    }
    // если была выбрана строка, относящаяся к пробе
    else if (node_type == trndtypePROBA)
    {
        // элементы для строки пробы
        pButtonL3AddObrazec = new QToolButton ();
        pButtonL3AddObrazec->setIcon     (QIcon(":/PICS/obrazec_add_m.png"));
        pButtonL3AddObrazec->setIconSize (QSize(30, 30));
        pButtonL3AddObrazec->setMaximumWidth  (35);
        pButtonL3AddObrazec->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3AddObrazec);
        QObject :: connect (pButtonL3AddObrazec, SIGNAL(clicked()), this, SLOT(SlotPressButtonObrazecAdd ()));
/*
        pButtonL3AddExperiment = new QToolButton ();
        pButtonL3AddExperiment->setIcon     (QIcon(":/PICS/experiment_data_add_m.png"));
        pButtonL3AddExperiment->setIconSize (QSize(30, 30));
        pButtonL3AddExperiment->setMaximumWidth  (35);
        pButtonL3AddExperiment->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3AddExperiment);
        QObject :: connect (pButtonL3AddExperiment, SIGNAL(clicked()), this, SLOT(SlotPressButtonExperimentDataAdd ()));

        pButtonL3EditProba   = new QToolButton ();
        pButtonL3EditProba->setIcon     (QIcon(":/PICS/Edit_m.png"));
        pButtonL3EditProba->setIconSize (QSize(30, 30));
        pButtonL3EditProba->setMaximumWidth  (35);
        pButtonL3EditProba->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3EditProba);
        QObject :: connect (pButtonL3EditProba, SIGNAL(clicked()), this, SLOT(SlotPressButtonProbaEdit ()));

        pButtonL3AddProba    = new QToolButton ();
        pButtonL3AddProba->setIcon     (QIcon(":/PICS/Add_m.png"));
        pButtonL3AddProba->setIconSize (QSize(30, 30));
        pButtonL3AddProba->setMaximumWidth  (35);
        pButtonL3AddProba->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3AddProba);
        QObject :: connect (pButtonL3AddProba, SIGNAL(clicked()), this, SLOT(SlotPressButtonProbaAdd  ()));
*/
        pButtonL3DelProba    = new QToolButton ();
        pButtonL3DelProba->setIcon     (QIcon(":/PICS/Del_m.png"));
        pButtonL3DelProba->setIconSize (QSize(30, 30));
        pButtonL3DelProba->setMaximumWidth  (35);
        pButtonL3DelProba->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3DelProba);
        QObject :: connect (pButtonL3DelProba, SIGNAL(clicked()), this, SLOT(SlotPressButtonProbaDel  ()));
    }
#ifdef __DELETED_FRAGMENT__
    // если была выбрана строка, относящаяся к образцу
    else if (node_type == trndtypeOBRAZEC)
    {
        // элементы для строки - образца
        pButtonL3AddObrazec = new QToolButton ();
        pButtonL3AddObrazec->setIcon     (QIcon(":/PICS/AddSub.png"));
        pButtonL3AddObrazec->setIconSize (QSize(30, 30));
        pButtonL3AddObrazec->setMaximumWidth  (35);
        pButtonL3AddObrazec->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3AddObrazec);
        QObject :: connect (pButtonL3AddObrazec, SIGNAL(clicked()), this, SLOT(SlotPressButtonObrazecAdd ()));

        pButtonL3AddExperiment = new QToolButton ();
        pButtonL3AddExperiment->setIcon     (QIcon(":/PICS/experiment_data_add_m.png"));
        pButtonL3AddExperiment->setIconSize (QSize(30, 30));
        pButtonL3AddExperiment->setMaximumWidth  (35);
        pButtonL3AddExperiment->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3AddExperiment);
        QObject :: connect (pButtonL3AddExperiment, SIGNAL(clicked()), this, SLOT(SlotPressButtonExperimentDataAdd ()));

        pButtonL3EditProba   = new QToolButton ();
        pButtonL3EditProba->setIcon     (QIcon(":/PICS/Edit_m.png"));
        pButtonL3EditProba->setIconSize (QSize(30, 30));
        pButtonL3EditProba->setMaximumWidth  (35);
        pButtonL3EditProba->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3EditProba);
        QObject :: connect (pButtonL3EditProba, SIGNAL(clicked()), this, SLOT(SlotPressButtonProbaEdit ()));

        pButtonL3AddProba    = new QToolButton ();
        pButtonL3AddProba->setIcon     (QIcon(":/PICS/Add_m.png"));
        pButtonL3AddProba->setIconSize (QSize(30, 30));
        pButtonL3AddProba->setMaximumWidth  (35);
        pButtonL3AddProba->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3AddProba);
        QObject :: connect (pButtonL3AddProba, SIGNAL(clicked()), this, SLOT(SlotPressButtonProbaAdd  ()));

        pButtonL3DelProba    = new QToolButton ();
        pButtonL3DelProba->setIcon     (QIcon(":/PICS/Del_m.png"));
        pButtonL3DelProba->setIconSize (QSize(30, 30));
        pButtonL3DelProba->setMaximumWidth  (35);
        pButtonL3DelProba->setMinimumWidth  (30);
        pLayout->addWidget (pButtonL3DelProba);
        QObject :: connect (pButtonL3DelProba, SIGNAL(clicked()), this, SLOT(SlotPressButtonProbaDel  ()));
    }
#endif /*__DELETED_FRAGMENT__*/
    else
    {
        pEditButton = new QToolButton ();
        pEditButton->setText ("Edit");
        pEditButton->setIcon (QIcon(":/PICS/Edit_m.png"));
//      pEditButton->setIconSize (QSize(30, 30));
//      pEditButton->setMinimumHeight (35);
        pEditButton->setMaximumWidth  (30);
        pEditButton->setMinimumWidth  (25);
        pEditButton->setSizePolicy (QSizePolicy::Fixed,QSizePolicy::Minimum);
        pLayout->addWidget (pEditButton);

        pAddButton = new QToolButton ();
        pAddButton->setText ("Add");
//      pAddButton->setIcon (QIcon(":/PICS/Add_m.png"));
        if      (node_type == trndtypeOBJECT   ) pAddButton->setIcon (QIcon(":/PICS/objects_add_m.png"        ));
        else if (node_type == trndtypeSKVAZHINA) pAddButton->setIcon (QIcon(":/PICS/skvazhina_add_m.png"      ));
        else if (node_type == trndtypePROBA    ) pAddButton->setIcon (QIcon(":/PICS/proba_add_m.png"          ));
        else if (node_type == trndtypeOBRAZEC  ) pAddButton->setIcon (QIcon(":/PICS/experiment_data_add_m.png"));
        else                                     pAddButton->setIcon (QIcon(":/PICS/Add_m.png"                ));
//      pAddButton->setIconSize (QSize(30, 30));
//      pAddButton->setMinimumHeight (35);
        pAddButton->setMaximumWidth  (30);
        pAddButton->setMinimumWidth  (25);
        pAddButton->setSizePolicy (QSizePolicy::Fixed,QSizePolicy::Minimum);
        pLayout->addWidget (pAddButton );

        pDelButton = new QToolButton ();
        pDelButton->setText ("Del");
        pDelButton->setIcon (QIcon(":/PICS/Del_m.png"));
//      pDelButton->setIconSize (QSize(30, 30));
//      pDelButton->setMinimumHeight (35);
        pDelButton->setMaximumWidth  (30);
        pDelButton->setMinimumWidth  (25);
        pDelButton->setSizePolicy (QSizePolicy::Fixed,QSizePolicy::Minimum);
        pLayout->addWidget (pDelButton );
    }

#ifdef __DELETED_FRAGMENT__
    QObject :: connect (pViewButton, SIGNAL(clicked()), this, SLOT(SlotPressButtonView ()));
    QObject :: connect (pEditButton, SIGNAL(clicked()), this, SLOT(SlotPressButtonEdit ()));
    QObject :: connect (pAddButton , SIGNAL(clicked()), this, SLOT(SlotPressButtonAdd  ()));
    QObject :: connect (pDelButton , SIGNAL(clicked()), this, SLOT(SlotPressButtonDel  ()));

//  this->setMinimumHeight (35);

#endif /*__DELETED_FRAGMENT__*/
#ifdef __DELETED_FRAGMENT__
    pViewButton = new QToolButton ();
    pViewButton->setText ("View");
    pViewButton->setIcon (QIcon(":/PICS/View_m.png"));
//  pViewButton->setIconSize (QSize(30, 30));
//  pViewButton->setMinimumHeight (35);
//  pViewButton->setMinimumHeight (20);
    pViewButton->setMaximumWidth  (30);
    pViewButton->setSizePolicy (QSizePolicy::Fixed,QSizePolicy::Minimum);
    pLayout->addWidget (pViewButton);

//  pLabel->setSizePolicy( QSizePolicy::Preferred,QSizePolicy::Preferred);
#endif /*__DELETED_FRAGMENT__*/

    // добавление метки, содержащей исходный текст строки
    pLabel = new QLabel ();
    pLabel->setStyleSheet ("QLabel { background-color : darkgreen; color : white; }");
    pLayout->addWidget (pLabel     );

    // установка Layout нашему элементу - редактору делегата
    this->setLayout (pLayout);

}

InLineButtons :: ~InLineButtons ()
{
}
void InLineButtons :: pressButton ()
{
    qDebug () << "BUTTON PRESSED";
}
void InLineButtons :: SlotPressButtonAdd  () {InLineSignals.EmitSignalAddRecord  ();}
void InLineButtons :: SlotPressButtonDel  () {InLineSignals.EmitSignalDelRecord  ();}
void InLineButtons :: SlotPressButtonView () {InLineSignals.EmitSignalEditRecord ();}
void InLineButtons :: SlotPressButtonEdit () {InLineSignals.EmitSignalViewRecord ();}

void InLineButtons :: SlotPressButtonObjectAdd     () {InLineSignals.EmitSignalObjectAdd     ();}
void InLineButtons :: SlotPressButtonObjectDel     () {InLineSignals.EmitSignalObjectDel     ();}
void InLineButtons :: SlotPressButtonObjectView    () {InLineSignals.EmitSignalObjectView    ();}
void InLineButtons :: SlotPressButtonObjectEdit    () {InLineSignals.EmitSignalObjectEdit    ();}

void InLineButtons :: SlotPressButtonSkvazhinaAdd  () {InLineSignals.EmitSignalSkvazhinaAdd  ();}
void InLineButtons :: SlotPressButtonSkvazhinaDel  () {InLineSignals.EmitSignalSkvazhinaDel  ();}
void InLineButtons :: SlotPressButtonSkvazhinaView () {InLineSignals.EmitSignalSkvazhinaView ();}
void InLineButtons :: SlotPressButtonSkvazhinaEdit () {InLineSignals.EmitSignalSkvazhinaEdit ();}

void InLineButtons :: SlotPressButtonProbaAdd      () {InLineSignals.EmitSignalProbaAdd      ();}
void InLineButtons :: SlotPressButtonProbaDel      () {InLineSignals.EmitSignalProbaDel      ();}
void InLineButtons :: SlotPressButtonProbaView     () {InLineSignals.EmitSignalProbaView     ();}
void InLineButtons :: SlotPressButtonProbaEdit     () {InLineSignals.EmitSignalProbaEdit     ();}

void InLineButtons :: SlotPressButtonObrazecAdd    () {InLineSignals.EmitSignalObrazecAdd    ();}
void InLineButtons :: SlotPressButtonObrazecDel    () {InLineSignals.EmitSignalObrazecDel    ();}
void InLineButtons :: SlotPressButtonObrazecView   () {InLineSignals.EmitSignalObrazecView   ();}
void InLineButtons :: SlotPressButtonObrazecEdit   () {InLineSignals.EmitSignalObrazecEdit   ();}

void InLineButtons :: SlotPressButtonExperimentDataAdd  () {InLineSignals.EmitSignalObrazecAdd    ();}
void InLineButtons :: SlotPressButtonExperimentDataDel  () {InLineSignals.EmitSignalObrazecDel    ();}
void InLineButtons :: SlotPressButtonExperimentDataView () {InLineSignals.EmitSignalObrazecView   ();}
void InLineButtons :: SlotPressButtonExperimentDataEdit () {InLineSignals.EmitSignalObrazecEdit   ();}

void InLineButtons :: SetLabelText (QString s)
{
    if (!pLabel) return;
    pLabel->setText (s);
    return;
}


/*------------------------------------------------------------------*/
// Приведу и реализацию делегата, чтобы было понятно как идет манипуляция данными:
/*------------------------------------------------------------------*/

CChoicePathDelegate :: CChoicePathDelegate (QObject *parent) : QItemDelegate (parent)
{
//  pLabel      = 0;
//  pViewButton = 0;
}

/*------------------------------------------------------------------*/
QWidget *CChoicePathDelegate :: createEditor (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED (option)

//  pLabel      = new QLabel     (parent);
//  pViewButton = new ViewButton (index, parent); // создаем наше поле ввода с кнопкой
//  QLabel     *p_label      = new QLabel     (parent       );
//  ViewButton *p_viewbutton = new ViewButton (index, parent);
    InLineButtons *p_buttons = new InLineButtons (index, parent);
    return p_buttons;
}

/*------------------------------------------------------------------*/
void CChoicePathDelegate :: setEditorData (QWidget *editor, const QModelIndex &index) const
{
    // в этой функции на входе данные из модели и указатель на виджет редактора
    QString value = index.model()->data(index).toString();   // получаем что уже есть в модели
//  TmpLineEdit *fileDialog = static_cast <TmpLineEdit*> (editor); // преобразуем указатель
//  fileDialog->setText (value); // устанавливаем текст

//  QLabel *p_label = static_cast <QLabel *> (editor);
//  p_label->setText ("DELEGATE " + value);

    InLineButtons *p_buttons = static_cast <InLineButtons *> (editor);
    p_buttons->SetLabelText ("    " + value);
}

/*------------------------------------------------------------------*/
void CChoicePathDelegate :: setModelData (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    Q_UNUSED (editor)
    Q_UNUSED (model )
    Q_UNUSED (index )
/*
    // сюда попадаем когда редактор делегата теряем фокус/закрывается
    TmpLineEdit *fileDialog = static_cast <TmpLineEdit*> (editor);
    if (!fileDialog->getChoice().isEmpty())
    model->setData (index, fileDialog->getChoice()); // устанавливаем новое значение в модель
*/
}
/*
void  CChoicePathDelegate :: updateEditorGeometry (QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
}
*/
/*------------------------------------------------------------------*/
// Теперь в классе представления осталось указать что при редактировании определенной ячейки/строки/столбца будет использован делегат:
/*
    view = new QTreeView (this);
    view->setSelectionMode (QAbstractItemView::ExtendedSelection);
    view->setDragEnabled (true);
    view->setAcceptDrops (true);
    view->setDropIndicatorShown (true);
    CChoicePathDelegate *delegate = new CChoicePathDelegate (this);
    view->setItemDelegateForColumn (4, delegate); // вот собственно установка делегата
*/
/*------------------------------------------------------------------*/


// Пример конечно самый простой, более сложный, но и более интересный - это в приложении работающий с БД,
// когда нужно вызвать из представления одной таблицы/объекта представление другой, пример, для установки
// основной единицы измерения номенклатуры из формы номенклатуры нужно вызвать форму подбора единиц измерения.

#ifdef __DELETED_FRAGMENT__
void CChoicePathDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                           const QModelIndex &index) const
{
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
    QStyleOptionToolButton btn;
    btn.text = " + ";
//  btn.resize (option.rect.width(), option.rect.height());
    btn.rect = option.rect;

    QApplication::style()->drawComplexControl(QStyle::CC_ToolButton, &btn, painter);
    QApplication::style()->drawItemText(painter,
                                        btn.rect,
                                        Qt::AlignCenter,
                                        QApplication::palette(),
                                        true,
                                        btn.text);
}
#endif /*__DELETED_FRAGMENT__*/
