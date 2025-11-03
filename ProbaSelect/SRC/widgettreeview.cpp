#include "widgettreeview.h"
#include "ui_widgettreeview.h"

#include <QMessageBox>

#include "dialogonerecobjects.h"
#include "dialogonerecskvazhina.h"
#include "dialogonerecproba.h"
#include "dialogonerecobrazec.h"

#include "widgettreebuttons.h"

WidgetTreeView::WidgetTreeView (QWidget *argpParent) :
    QWidget (argpParent),
    ui(new Ui::WidgetTreeView)
{
    ui->setupUi(this);

    pMainObject = 0;
    SetCommonParams ();
}

WidgetTreeView::~WidgetTreeView()
{
    delete ui;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeView :: SetMainObject (ProbaSelect *argpMainObject)
{
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    TDBSignals *p_signals = pMainObject->GetDBSignals ();

    QObject :: connect (p_signals, SIGNAL(SignalDataOpened ()), this, SLOT (SlotOnDataBaseStatusChanged ()));
    QObject :: connect (p_signals, SIGNAL(SignalDataClosed ()), this, SLOT (SlotOnDataBaseStatusChanged ()));

    SetCommonParams ();

//  QObject :: connect (ui->treeView->selectionModel(), SIGNAL(currentChanged(const QModelIndex &, const QModelIndex &)), p_signals, SIGNAL(SignalItemSelected()));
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
    ui->treeView->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->treeView->setSortingEnabled (true);
    ui->treeView->setColumnHidden (1, true);
    ui->treeView->setColumnHidden (2, true);
    ui->treeView->setColumnHidden (3, true);
    // делаем чередующуюся лёгкую подсветку строчек
    ui->treeView->setAlternatingRowColors (true);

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
        ShowWrn ("Не выбран элемент для просмотра!");
        return;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         /* индекс выбранного элемента в основной модели данных */
        if (!idx_main.isValid()) {ShowErr ("Ошибка E0V01"); return;}
        item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
    }

    /* -- просмотр элементов типа "объект" -- */

    if (item_type == trndtypeOBJECT)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObject rec = v.value<TDBTableRecordObject>();

        // запись текущих значений в диалог просмотра и его открытие
        DBOneRecDialogObjects dlg (this);
        dlg.setWindowTitle ("Объект");
        dlg.SetMainTitle ("Просмотр данных объекта");
        dlg.SetData (rec);
        dlg.SetViewMode ();
        dlg.exec ();
    }

    /* -- просмотр элементов типа "скважина" -- */

    else if (item_type == trndtypeSKVAZHINA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordSkvazhina rec = v.value <TDBTableRecordSkvazhina> ();

        // запись текущих значений в диалог просмотра и его открытие
        DBOneRecDialogSkvazhini dlg (this);
        dlg.setWindowTitle ("Скважина");
        dlg.SetMainTitle ("Просмотр данных скважины");
        dlg.SetData (&rec);
        dlg.SetViewMode ();
        dlg.exec ();
    }

    /* -- просмотр элементов типа "проба" -- */

    else if (item_type == trndtypePROBA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordProba rec = v.value <TDBTableRecordProba> ();

        // запись текущих значений в диалог просмотра и его открытие
        DBOneRecDialogProba dlg (this);
        dlg.setWindowTitle ("Проба");
        dlg.SetMainTitle ("Просмотр данных пробы");
        dlg.SetData (&rec);
        dlg.SetModeView ();
        dlg.exec ();
    }

    /* -- просмотр элементов типа "образец (описатель эксперимента)" -- */

    else if (item_type == trndtypeOBRAZEC)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObrazec rec = v.value <TDBTableRecordObrazec> ();

        // запись текущих значений в диалог просмотра и его открытие
        DBOneRecDialogObrazec dlg (this);
        dlg.setWindowTitle ("Описание эксперимента");
        dlg.SetMainTitle ("Просмотр описания эксперимента");
        dlg.SetData (&rec);
        dlg.SetModeView ();
        dlg.exec ();
    }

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
        ShowWrn ("Не выбран элемент для редактирования!");
        return;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         /* индекс выбранного элемента в основной модели данных */
        if (!idx_main.isValid()) {ShowErr ("Ошибка E0V01"); return;}
        item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
    }

    /* -- редактирование элементов типа "объект" -- */

    if (item_type == trndtypeOBJECT)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObject rec = v.value<TDBTableRecordObject>();

        // запись текущих значений в диалог просмотра и его открытие
        DBOneRecDialogObjects dlg (this);
        dlg.setWindowTitle ("Объект");
        dlg.SetMainTitle ("Редактирование данных объекта");
        dlg.SetData (rec);
        if (dlg.exec () == QDialog :: Accepted)
        {
            // если пользователь подтвердил сохранение изменений, то
            // считываем отредактированную запись
            dlg.GetData (rec);
            // и заносим её в базу данных
            v.setValue (rec);
            p_mod_main->setData (idx_main, v);
        }
    }

    /* -- редактирование элементов типа "скважина" -- */

    else if (item_type == trndtypeSKVAZHINA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordSkvazhina rec = v.value <TDBTableRecordSkvazhina> ();

        // запись текущих значений в диалог просмотра и его открытие
        DBOneRecDialogSkvazhini dlg (this);
        dlg.setWindowTitle ("Скважина");
        dlg.SetMainTitle ("Редактирование данных скважины");
        dlg.SetData (&rec);
        if (dlg.exec () == QDialog :: Accepted)
        {
            // если пользователь подтвердил сохранение изменений, то
            // считываем отредактированную запись
            dlg.GetData (&rec);
            // и заносим её в базу данных
            v.setValue (rec);
            p_mod_main->setData (idx_main, v);
        }
    }

    /* -- редактирование элементов типа "проба" -- */

    else if (item_type == trndtypePROBA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordProba rec = v.value <TDBTableRecordProba> ();

        // запись текущих значений в диалог просмотра и его открытие
        DBOneRecDialogProba dlg (this);
        dlg.setWindowTitle ("Проба");
        dlg.SetMainTitle ("Редактирование данных пробы");
        dlg.SetData (&rec);
        dlg.SetModeEdit ();
        if (dlg.exec () == QDialog :: Accepted)
        {
            // если пользователь подтвердил сохранение изменений, то
            // считываем отредактированную запись
            dlg.GetData (&rec);
            // и заносим её в базу данных
            v.setValue (rec);
            p_mod_main->setData (idx_main, v);
        }
    }

    /* -- редактирование элементов типа "образец (описатель эксперимента)" -- */

    else if (item_type == trndtypeOBRAZEC)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObrazec rec = v.value <TDBTableRecordObrazec> ();

        // запись текущих значений в диалог просмотра и его открытие
        DBOneRecDialogObrazec dlg (this);
        dlg.setWindowTitle ("Описание эксперимента");
        dlg.SetMainTitle ("Редактирование описания эксперимента");
        dlg.SetData (&rec);
        dlg.SetModeEdit ();
        if (dlg.exec () == QDialog :: Accepted)
        {
            // если пользователь подтвердил сохранение изменений, то
            // считываем отредактированную запись
            dlg.GetData (&rec);
            // и заносим её в базу данных
            v.setValue (rec);
            p_mod_main->setData (idx_main, v);
        }
    }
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
        ShowWrn ("Не выбран элемент для удаления!");
        return;
    }
    else
    {
        idx_main = p_mod_proxy->mapToSource (idx_proxy);         /* индекс выбранного элемента в основной модели данных */
        if (!idx_main.isValid()) {ShowErr ("Ошибка E0D01"); return;}
        item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();
    }

    /* -- удаление элементов типа "объект" -- */

    if (item_type == trndtypeOBJECT)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObject rec = v.value<TDBTableRecordObject>();

        // запрос пользователю на удаление записи
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nВы уверены, что хотите удалить данные объекта \"" + rec.NAME + "\"?";
        msgBox.setText (wrn);
        msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return;

        // собственно удаление записи
        p_mod_main->removeRows (idx_main.row(), 1, idx_main.parent());
    }

    /* -- удаление элементов типа "скважина" -- */

    else if (item_type == trndtypeSKVAZHINA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordSkvazhina rec = v.value<TDBTableRecordSkvazhina>();

        // запрос пользователю на удаление записи
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nВы уверены, что хотите удалить данные скважины \"" + rec.NAME + "\"?";
        msgBox.setText (wrn);
        msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return;

        // собственно удаление записи
        p_mod_main->removeRows (idx_main.row(), 1, idx_main.parent());
    }

    /* -- удаление элементов типа "проба" -- */

    else if (item_type == trndtypePROBA)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordProba rec = v.value<TDBTableRecordProba>();

        // запрос пользователю на удаление записи
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nВы уверены, что хотите удалить данные монолита ?\"" + rec.PROBA_NAME + "\" (" + QString::number(rec.DEEP) + " м)" + "?";
        msgBox.setText (wrn);
        msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return;

        // собственно удаление записи
        p_mod_main->removeRows (idx_main.row(), 1, idx_main.parent());
    }

    /* -- удаление элементов типа "образец" -- */

    else if (item_type == trndtypeOBRAZEC)
    {
        // считывание текущих значений для выделенной записи
        QVariant v = p_mod_main->data (idx_main, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
        TDBTableRecordObrazec rec = v.value<TDBTableRecordObrazec>();

        // запрос пользователю на удаление записи
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nВы уверены, что хотите удалить данные образца ?\"" + QString::number(rec.OBRAZEC_NO) + "\" (дата эксперимента " + rec.DATE.toString() + ")" + "?";
        msgBox.setText (wrn);
        msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return;

        // собственно удаление записи
        p_mod_main->removeRows (idx_main.row(), 1, idx_main.parent());
    }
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
    bool        void_record_result ;
    bool        model_insert_result;
    int         new_record_row     ;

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
        if (!idx_main.isValid()) {ShowErr ("Ошибка E0A01"); return;}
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
        // формирование новой пустой записи
        TDBTableRecordObject rec; // = v.value<TDBTableRecordObject>();
        void_record_result = pMainObject->NewVoidRecordObject (rec);
        if (!void_record_result)
        {
            ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A10");
            return;
        }
        // вызов диалога добавления элемента типа объект
        DBOneRecDialogObjects dlg (this);
        dlg.setWindowTitle ("Объект");
        dlg.SetMainTitle ("Добавление нового объекта");
        dlg.SetData (rec);

        if (dlg.exec () == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в модель (при этом они бужут записаны и
            // в базу данных)
            // для этого сначала считываем введённые данные
            dlg.GetData (rec);
            // дальше они добавляются в модель, причём, в 2 этапа:
            // 1 - создаём новую пустую запись
            new_record_row      = p_mod_main->rowCount ();
            model_insert_result = p_mod_main->insertRows (new_record_row, 1);
            if (!model_insert_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A11");
                return;
            }
            // 2 - заносим в эту новую запись введённые данные
            QVariant v;
            v.setValue (rec);
            idx_main_new = p_mod_main->index (new_record_row, 0);
            if (idx_main_new == QModelIndex())
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A12");
                return;
            }
            p_mod_main->setData (idx_main_new, v);
        }
    }

    /* -- добавление элементов типа "скважина" -- */

    else if (item_type_new == trndtypeSKVAZHINA)
    {
        TDBTableRecordSkvazhina rec;
        void_record_result = pMainObject->NewVoidRecordSkvazhina (idx_main_parent, rec);
        if (!void_record_result)
        {
            ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A20");
            return;
        }
        // вызов диалога добавления элемента типа скважина
        DBOneRecDialogSkvazhini dlg (this);
        dlg.setWindowTitle ("Скважина");
        dlg.SetMainTitle ("Добавление новой скважины");
        dlg.SetData (&rec);

        if (dlg.exec () == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в модель (при этом они бужут записаны и
            // в базу данных)
            // для этого сначала считываем введённые данные
            dlg.GetData (&rec);
            // дальше они добавляются в модель, причём, в 2 этапа:
            // 1 - создаём новую пустую запись
            new_record_row      = p_mod_main->rowCount (idx_main_parent);
            model_insert_result = p_mod_main->insertRows (new_record_row, 1, idx_main_parent);
            if (!model_insert_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A21");
                return;
            }
            // 2 - заносим в эту новую запись введённые данные
            QVariant v;
            v.setValue (rec);
            idx_main_new = p_mod_main->index (new_record_row, 0, idx_main_parent);
            if (idx_main_new == QModelIndex())
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A22");
                return;
            }
            p_mod_main->setData (idx_main_new, v);
        }
    }

    /* -- добавление элементов типа "проба" -- */

    else if (item_type_new == trndtypePROBA)
    {
        TDBTableRecordProba rec;
        void_record_result = pMainObject->NewVoidRecordProba (idx_main_parent, rec);
        if (!void_record_result)
        {
            ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A30");
            return;
        }

        // вызов диалога добавления элемента типа проба
        DBOneRecDialogProba dlg (this);
        dlg.setWindowTitle ("Проба");
        dlg.SetMainTitle ("Добавление новой пробы");
        dlg.SetModeEdit ();
        dlg.SetData (&rec);

        if (dlg.exec () == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в модель (при этом они бужут записаны и
            // в базу данных)
            // для этого сначала считываем введённые данные
            dlg.GetData (&rec);
            // дальше они добавляются в модель, причём, в 2 этапа:
            // 1 - создаём новую пустую запись
            new_record_row      = p_mod_main->rowCount (idx_main_parent);
            model_insert_result = p_mod_main->insertRows (new_record_row, 1, idx_main_parent);
            if (!model_insert_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A31");
                return;
            }
            // 2 - заносим в эту новую запись введённые данные
            QVariant v;
            v.setValue (rec);
            idx_main_new = p_mod_main->index (new_record_row, 0, idx_main_parent);
            if (idx_main_new == QModelIndex())
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A32");
                return;
            }
            p_mod_main->setData (idx_main_new, v);
        }

    }

    /* -- добавление элементов типа "образец (описатель эксперимента)" -- */

    else if (item_type_new == trndtypeOBRAZEC)
    {
        TDBTableRecordObrazec rec;
        void_record_result = pMainObject->NewVoidRecordObrazec (idx_main_parent, rec);
        if (!void_record_result)
        {
            ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A40");
            return;
        }

        // вызов диалога добавления элемента типа образец
        DBOneRecDialogObrazec dlg (this);
        dlg.setWindowTitle ("Описание эксперимента");
        dlg.SetMainTitle ("Добавление описания эксперимента");
        dlg.SetModeEdit ();
        dlg.SetData (&rec);

        if (dlg.exec () == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в модель (при этом они бужут записаны и
            // в базу данных)
            // для этого сначала считываем введённые данные
            dlg.GetData (&rec);
            // дальше они добавляются в модель, причём, в 2 этапа:
            // 1 - создаём новую пустую запись
            new_record_row      = p_mod_main->rowCount (idx_main_parent);
            model_insert_result = p_mod_main->insertRows (new_record_row, 1, idx_main_parent);
            if (!model_insert_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A41");
                return;
            }
            // 2 - заносим в эту новую запись введённые данные
            QVariant v;
            v.setValue (rec);
            idx_main_new = p_mod_main->index (new_record_row, 0, idx_main_parent);
            if (idx_main_new == QModelIndex())
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A42");
                return;
            }
            p_mod_main->setData (idx_main_new, v);
        }

    }

    else
    {
    }

    idx_proxy_new = p_mod_proxy->mapFromSource (idx_main_new);
    ui->treeView->selectionModel()->setCurrentIndex (idx_proxy_new, QItemSelectionModel::ClearAndSelect);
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
void WidgetTreeView :: ShowMsg (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
    msgBox.setStandardButtons (QMessageBox::Close);
    msgBox.setIcon            (QMessageBox::Information);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
}
void WidgetTreeView :: ShowWrn (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
//  msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setStandardButtons (QMessageBox::Close);
//  msgBox.setIcon            (QMessageBox::Question);
    msgBox.setIcon            (QMessageBox::Warning);
//  msgBox.setDefaultButton   (QMessageBox::Cancel);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
}
void WidgetTreeView :: ShowErr (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
    msgBox.setStandardButtons (QMessageBox::Close);
    msgBox.setIcon            (QMessageBox::Critical);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
