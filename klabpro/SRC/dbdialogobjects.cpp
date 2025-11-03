#include "dbdialogobjects.h"
#include "ui_dbdialogobjects.h"

#include <QMessageBox>
#include <QTableWidgetItem>

//#include "dbonerecdialogobjects.h"

/*==================================================================*/
/*                  Methods of class ObjectsDialog                  */
/*==================================================================*/

/* ----- constructor ----- */

DBDialogObjects::DBDialogObjects(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DBDialogObjects)
{
    pProbaSelectPlugin = 0;

    ui->setupUi(this);

    /* синхронизируем внутреннюю выбранную запись по глобальной */
//  LocalSelectedIdx = DataBase.GetSelectedObjectID ();

    /* заполнение списка объектов */
    TableWidgetFill ();

    /* привязка сигналов и слотов */
    QObject :: connect (ui->btnObjectView, SIGNAL (clicked()), this, SLOT (SlotClickedButtonView ()));
    QObject :: connect (ui->btnObjectAdd , SIGNAL (clicked()), this, SLOT (SlotClickedButtonAdd  ()));
    QObject :: connect (ui->btnObjectEdit, SIGNAL (clicked()), this, SLOT (SlotClickedButtonEdit ()));
    QObject :: connect (ui->btnObjectDel , SIGNAL (clicked()), this, SLOT (SlotClickedButtonDel  ()));
    QObject :: connect (ui->tblObjects   , SIGNAL (itemSelectionChanged ()), this, SLOT (SlotSelectedChanged ()));

    QObject :: connect (ui->tblObjects, SIGNAL (itemDoubleClicked ( QTableWidgetItem *)), this, SLOT (SlotClickedButtonEdit ()));

    /* блокировка обработки изменения выбранной записи отключается */
    SelectSlotBlocked = false;
}

/* ----- destructor ----- */

DBDialogObjects::~DBDialogObjects()
{
    delete ui;
    pProbaSelectPlugin = 0;
}

/* ----- RefreshData ----- */

void DBDialogObjects :: RefreshData ()
{
//  DataBase.ReOpenTableObjects ();
    TableWidgetFill ();
}

/* ===== Отработка нажатий кнопок добавления/удаления/редактирования записей таблицы "Объекты" ===== */

/* ----- SlotClickedButtonEdit ----- */

void DBDialogObjects :: SlotClickedButtonView ()
{
    TDBTableRecordObject rec;

    /* определение номера выделенной записи */

    QList <QTableWidgetItem *> sel_items;
    QTableWidgetItem *pItem;
    int record_index;

    sel_items = ui->tblObjects->selectedItems ();
    QList <QTableWidgetItem *> :: iterator it = sel_items.begin ();
    if (sel_items.count () <= 0) return;

    pItem = *it;
    record_index = ui->tblObjects->row (pItem);

    /* нахождение индекса выделенной записи */

    QTableWidgetItem *pIdxItem;
    pIdxItem  = ui->tblObjects->item (record_index, 0);
    int id = pIdxItem->text().toInt ();

    /* считывание текущих значений для выделенной записи */

    rec.ID = id;
//  pProbaSelectPlugin->DBGetRecObject (&rec);

    /* запись текущих значений в диалог редактирования и его открытие */
/*
    DBOneRecDialogObjects dlg (this);
    dlg.setWindowTitle ("Объект");
    dlg.SetMainTitle ("Просмотр записи");
    dlg.SetData (rec);
    dlg.SetViewMode ();

    if (dlg.exec () == QDialog :: Accepted)
    {
//      dlg.GetData (id, name, description);
//      DataBase.UpdateObjectRecord (id, name, description);
    }
*/
    /* обновление данных в перечне объектов */
    RefreshData ();
}

/* ----- SlotClickedButtonEdit ----- */

void DBDialogObjects :: SlotClickedButtonEdit ()
{
    TDBTableRecordObject rec;

    /* определение номера выделенной записи */

    QList <QTableWidgetItem *> sel_items;
    QTableWidgetItem *pItem;
    int record_index;

    sel_items = ui->tblObjects->selectedItems ();
    QList <QTableWidgetItem *> :: iterator it = sel_items.begin ();
    if (sel_items.count () <= 0) return;

    pItem = *it;
    record_index = ui->tblObjects->row (pItem);

    /* нахождение индекса выделенной записи */

    QTableWidgetItem *pIdxItem;
    pIdxItem  = ui->tblObjects->item (record_index, 0);
    int id = pIdxItem->text().toInt ();

    /* считывание текущих значений для выделенной записи */

    rec.ID = id;
//  pProbaSelectPlugin->DBGetRecObject (&rec);

    /* запись текущих значений в диалог редактирования и его открытие */
/*
    DBOneRecDialogObjects dlg (this);
    dlg.setWindowTitle ("Объект");
    dlg.SetMainTitle ("Редактирование записи");
    dlg.SetData (rec);
    if (dlg.exec () == QDialog :: Accepted)
    {
        dlg.GetData (rec);
//      pProbaSelectPlugin->DBUpdRecObject (&rec);
    }
*/
    /* обновление данных в перечне объектов */
    RefreshData ();
}

/* ----- SlotClickedButtonAdd ----- */

void DBDialogObjects :: SlotClickedButtonAdd ()
{
    /* задание начальных значений для новой записи */

    TDBTableRecordObject rec;

//  int       id          = DataBase.GetIdxForInsertObjectsRecord (); // ID
    rec.ID            = -1;              // ID
    rec.NAME          = "Новый объект";  // NAME
    rec.DESCRIPTION   = "";              // Description

    /* запись текущих значений в диалог редактирования и его открытие */
/*
    DBOneRecDialogObjects dlg (this);
    dlg.setWindowTitle ("Объект");
    dlg.SetMainTitle ("Добавление записи");
    dlg.SetData (rec);

    if (dlg.exec () == QDialog :: Accepted)
    {
        dlg.GetData (rec);
//      pProbaSelectPlugin->DBAddRecObject (&rec);
    }
*/
    /* обновление данных в перечне объектов */
    RefreshData ();
}

/* ----- SlotClickedButtonDel ----- */

void DBDialogObjects :: SlotClickedButtonDel ()
{
    TDBTableRecordObject rec;

    /* определение номера выделенной записи */

    QList <QTableWidgetItem *> sel_items;
    QTableWidgetItem *pItem;
    int record_index;

    sel_items = ui->tblObjects->selectedItems ();
    QList <QTableWidgetItem *> :: iterator it = sel_items.begin ();
    if (sel_items.count () <= 0) return;

    pItem = *it;
    record_index = ui->tblObjects->row (pItem);

    /* нахождение индекса выделенной записи */

    QTableWidgetItem *pIdxItem;
    pIdxItem  = ui->tblObjects->item (record_index, 0);
    int id = pIdxItem->text().toInt ();

    /* считывание текущих значений для выделенной записи */

    rec.ID = id;
//  pProbaSelectPlugin->DBGetRecObject (&rec);

    /* запрос пользователю на удаление записи */
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Внимание!\nВы уверены, что хотите удалить данные объекта \"" + rec.NAME + "\"?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return;

    /* собственно удаление записи */
//  pProbaSelectPlugin->DBDelRecObject (&rec);

    /* обновление данных в перечне объектов */
    RefreshData ();
}

#ifdef __DELETED_FRAGMENT__

/* ----- SlotSelectedChanged ----- */

void DBDialogObjects :: SlotSelectedChanged ()
{
    /* если включена блокировка обработки выбора записи */
    if (SelectSlotBlocked) return;

    int id = GetSelectedIdx ();
    if (id == -1) return;
/*
    DataBase.SelectObjectID (id);
*/
    LocalSelectedIdx = id;
}

/* ----- GetSelectedIdx ----- */

int DBDialogObjects :: GetSelectedIdx ()
{
    /* определение номера выделенной записи */

    QList <QTableWidgetItem *> sel_items;
    QTableWidgetItem *pItem;
    int record_index;

    sel_items = ui->tblObjects->selectedItems ();
    QList <QTableWidgetItem *> :: iterator it = sel_items.begin ();
    if (sel_items.count () <= 0) return -1;

    pItem = *it;
    record_index = ui->tblObjects->row (pItem);
    DataBase.GetpQueryObjects()->seek (record_index);
    int id = DataBase.GetpQueryObjects()->value(0).toInt (); // ID

    return id;
}

#endif /*__DELETED_FRAGMENT__*/

/*==================================================================*/
/*               IMPLEMENTATIONS OF INTERNAL FUNCTIONS              */
/*==================================================================*/

/* ----- заполнение значениями изображения таблицы "Объекты" ----- */

void DBDialogObjects :: TableWidgetFill ()
{
    if (pProbaSelectPlugin == 0) return;

    QTableWidget *pTable = ui->tblObjects;

    bool result;
    int  row_idx;
    int  sel_row = -1;
    Q_UNUSED (result)
    Q_UNUSED (row_idx)
    Q_UNUSED (sel_row)

    /* перед заполнением таблицы включаем блокировку обработки выбора записи */
    SelectSlotBlocked = true;

    /* первоначальная очистка изображения таблицы с перечнем объектов */
    pTable->setRowCount (0);

    /* заполнение изображения таблицы с перечнем объектов */
//  if (DataBase.IsOpened ())
//  if (DataBase.IsOpenedTableObjects ())
    if (!pProbaSelectPlugin->IsConnectedDB()) return;

    // первоначальная очистка списка объектов в ComboBox
//  ui->cmbFiltr1->clear ();
    ui->tblObjects->clear ();

    /* создание столбцов в таблице */
    ui->tblObjects->setColumnCount ( 3);

    /* формирование заголовков таблицы */
    QTableWidgetItem *newItem0 = new QTableWidgetItem(QString("Индекс"));
    ui->tblObjects->setHorizontalHeaderItem (0, newItem0);

    QTableWidgetItem *newItem1 = new QTableWidgetItem(QString("Название объекта"));
    ui->tblObjects->setHorizontalHeaderItem (1, newItem1);

    QTableWidgetItem *newItem2 = new QTableWidgetItem(QString("Пояснения"));
    ui->tblObjects->setHorizontalHeaderItem (2, newItem2);

    // проход по всем элементам типа object древовидной модели
    // (это элементы, являющиеся дочерними к корневому) и за-
    // полнение combobox
    // получаем указатель на древовидную модель
    QAbstractItemModel *p_tree_model = pProbaSelectPlugin->GetpTreeModel ();
    // с его помощью становимся на корневой элемент
    QModelIndex idx_root = p_tree_model->index (0, 0).parent();
//  if (idx_root.isValid() != true) return;
    // узнаём сколько потомков у корневого элемента
    int objects_count = p_tree_model->rowCount (idx_root);
    // проход по всем потомкам корневого элемента и занесение их названий в combobox
    for (int i=0; i<objects_count; i++)
    {
        QModelIndex idx_curr  = p_tree_model->index (i, 0, idx_root);
        int         item_type = p_tree_model->data  (idx_curr, (Qt::UserRole+2)).toInt();

        Q_UNUSED (item_type)

        TDBTableRecordObject object;
//      pProbaSelectPlugin->TreeReadByModelIndexObject (idx_curr, &object);
//      ui->cmbFiltr1->addItem (object.NAME, object.ID);

        QString val;
        QTableWidgetItem *p_item0;
        QTableWidgetItem *p_item1;
        QTableWidgetItem *p_item2;

        /* добавление новой записи в изображение таблицы с перечнем объектов */
        ui->tblObjects->insertRow (i);

        /* заполнение значение в столбце с индексами */
        val = QString::number (object.ID);
        p_item0 = new QTableWidgetItem (val);
        ui->tblObjects->setItem (i, 0, p_item0);

        /* заполнение значение в столбце с названиями объектов */
        val = object.NAME;
        p_item1 = new QTableWidgetItem (val);
        ui->tblObjects->setItem (i, 1, p_item1);

        /* заполнение значение в столбце с описаниями объектов */
        val = object.DESCRIPTION;
        p_item2 = new QTableWidgetItem (val);
        ui->tblObjects->setItem (i, 2, p_item2);
    }
    // установка на элемент ComboBox, соответствующий тому объекту, который в настоящий момент выбран
//  ui->cmbFiltr1->setCurrentIndex (sel_idx);
//  ui->tblObjects->selectRow (sel_idx);

    ui->tblObjects->setFocus ();

    // Ресайзим колонки по содержимому
    ui->tblObjects->resizeColumnsToContents ();

    /* после заполнения таблицы отключаем блокировку обработки выбора записи */
    SelectSlotBlocked = false;
}


void DBDialogObjects::on_btnObjectView_clicked()
{
    ;
}
