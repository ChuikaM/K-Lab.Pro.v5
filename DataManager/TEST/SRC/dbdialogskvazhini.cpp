#include "dbdialogskvazhini.h"
#include "ui_dbdialogskvazhini.h"

#include <QMessageBox>

//#include "dbonerecdialogskvazhini.h"

/*==================================================================*/
/*                 Methods of class SkvazhiniDialog                 */
/*==================================================================*/

/* ----- constructor ----- */

DBDialogSkvazhini::DBDialogSkvazhini(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DBDialogSkvazhini)
{
    pProbaSelectPlugin = 0;
    pParent            = 0;

    ui->setupUi(this);

    /* заполнение списка скважин */
    TableWidgetFill ();

    /* привязка сигналов и слотов */
    QObject :: connect (ui->btnObjectView, SIGNAL (clicked()), this, SLOT (SlotClickedButtonView ()));
    QObject :: connect (ui->btnObjectAdd , SIGNAL (clicked()), this, SLOT (SlotClickedButtonAdd  ()));
    QObject :: connect (ui->btnObjectEdit, SIGNAL (clicked()), this, SLOT (SlotClickedButtonEdit ()));
    QObject :: connect (ui->btnObjectDel , SIGNAL (clicked()), this, SLOT (SlotClickedButtonDel  ()));
    QObject :: connect (ui->tblList      , SIGNAL (itemSelectionChanged ()), this, SLOT (SlotSelectedChanged ()));

    QObject :: connect (ui->tblList, SIGNAL (itemDoubleClicked ( QTableWidgetItem *)), this, SLOT (SlotClickedButtonEdit ()));

    /* блокировка обработки изменения выбранной записи отключается */
    SelectSlotBlocked = false;
}


/* ----- destructor ----- */

DBDialogSkvazhini::~DBDialogSkvazhini()
{
    delete ui;
}

/* ----- RefreshData ----- */

void DBDialogSkvazhini :: RefreshData ()
{
//  DataBase.ReOpenTableObjects ();
    TableWidgetFill ();
}

/* ===== Отработка нажатий кнопок добавления/удаления/редактирования записей таблицы "Скважины" ===== */

/* ----- SlotClickedButtonEdit ----- */

void DBDialogSkvazhini :: SlotClickedButtonView ()
{
    TDBTableRecordSkvazhina rec;

    /* определение номера выделенной записи */

    QList <QTableWidgetItem *> sel_items;
    QTableWidgetItem *pItem;
    int record_index;

    sel_items = ui->tblList->selectedItems ();
    QList <QTableWidgetItem *> :: iterator it = sel_items.begin ();
    if (sel_items.count () <= 0) return;

    pItem = *it;
    record_index = ui->tblList->row (pItem);

    /* нахождение индекса выделенной записи */

    QTableWidgetItem *pIdxItem;
    pIdxItem  = ui->tblList->item (record_index, 0);
    int id = pIdxItem->text().toInt ();

    /* считывание текущих значений для выделенной записи */

    rec.ID = id;
//  pProbaSelectPlugin->DBGetRecSkvazhina (&rec);

    /* запись текущих значений в диалог редактирования и его открытие */
/*
    DBOneRecDialogSkvazhini dlg (this);
    dlg.setWindowTitle ("Скважина");
    dlg.SetMainTitle ("Просмотр записи");
    dlg.SetData (&rec);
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

void DBDialogSkvazhini :: SlotClickedButtonEdit ()
{
    TDBTableRecordSkvazhina rec;

    /* определение номера выделенной записи */

    QList <QTableWidgetItem *> sel_items;
    QTableWidgetItem *pItem;
    int record_index;

    sel_items = ui->tblList->selectedItems ();
    QList <QTableWidgetItem *> :: iterator it = sel_items.begin ();
    if (sel_items.count () <= 0) return;

    pItem = *it;
    record_index = ui->tblList->row (pItem);

    /* нахождение индекса выделенной записи */

    QTableWidgetItem *pIdxItem;
    pIdxItem  = ui->tblList->item (record_index, 0);
    int id = pIdxItem->text().toInt ();

    /* считывание текущих значений для выделенной записи */

    rec.ID = id;
//  pProbaSelectPlugin->DBGetRecSkvazhina (&rec);

    /* запись текущих значений в диалог редактирования и его открытие */
/*
    DBOneRecDialogSkvazhini dlg (this);
    dlg.setWindowTitle ("Скважина");
    dlg.SetMainTitle ("Редактирование записи");
    dlg.SetData (&rec);
    if (dlg.exec () == QDialog :: Accepted)
    {
        dlg.GetData (&rec);
//      pProbaSelectPlugin->DBUpdRecSkvazhina (&rec);
    }
*/
    /* обновление данных в перечне объектов */
    RefreshData ();
}

/* ----- SlotClickedButtonAdd ----- */

void DBDialogSkvazhini :: SlotClickedButtonAdd ()
{
    /* задание начальных значений для новой записи */

    TDBTableRecordSkvazhina rec;

//  int       id          = DataBase.GetIdxForInsertObjectsRecord (); // ID
    rec.ID            = -1;                // ID
    rec.NAME          = "Новая скважина";  // NAME
    rec.DESCRIPTION   = "";                // Description

    /* запись текущих значений в диалог редактирования и его открытие */
/*
    DBOneRecDialogSkvazhini dlg (this);
    dlg.setWindowTitle ("Скважина");
    dlg.SetMainTitle ("Добавление записи");
    dlg.SetData (&rec);

    if (dlg.exec () == QDialog :: Accepted)
    {
        dlg.GetData (&rec);
//      pProbaSelectPlugin->DBAddRecSkvazhina (&rec);
    }
*/
    /* обновление данных в перечне объектов */
    RefreshData ();
}

/* ----- SlotClickedButtonDel ----- */

void DBDialogSkvazhini :: SlotClickedButtonDel ()
{
    TDBTableRecordSkvazhina rec;

    /* определение номера выделенной записи */

    QList <QTableWidgetItem *> sel_items;
    QTableWidgetItem *pItem;
    int record_index;

    sel_items = ui->tblList->selectedItems ();
    QList <QTableWidgetItem *> :: iterator it = sel_items.begin ();
    if (sel_items.count () <= 0) return;

    pItem = *it;
    record_index = ui->tblList->row (pItem);

    /* нахождение индекса выделенной записи */

    QTableWidgetItem *pIdxItem;
    pIdxItem  = ui->tblList->item (record_index, 0);
    int id = pIdxItem->text().toInt ();

    /* считывание текущих значений для выделенной записи */

    rec.ID = id;
//  pProbaSelectPlugin->DBGetRecSkvazhina (&rec);

    /* запрос пользователю на удаление записи */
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

    /* собственно удаление записи */
//  pProbaSelectPlugin->DBDelRecSkvazhina (&rec);

    /* обновление данных в перечне объектов */
    RefreshData ();
}

#ifdef __DELETED_FRAGMENT__

/* ----- SlotSelectedChanged ----- */

void DBDialogSkvazhini :: SlotSelectedChanged ()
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

int DBDialogSkvazhini :: GetSelectedIdx ()
{
    /* определение номера выделенной записи */

    QList <QTableWidgetItem *> sel_items;
    QTableWidgetItem *pItem;
    int record_index;

    sel_items = ui->tblList->selectedItems ();
    QList <QTableWidgetItem *> :: iterator it = sel_items.begin ();
    if (sel_items.count () <= 0) return -1;

    pItem = *it;
    record_index = ui->tblList->row (pItem);
    DataBase.GetpQueryObjects()->seek (record_index);
    int id = DataBase.GetpQueryObjects()->value(0).toInt (); // ID

    return id;
}

#endif /*__DELETED_FRAGMENT__*/

/*==================================================================*/
/*               IMPLEMENTATIONS OF INTERNAL FUNCTIONS              */
/*==================================================================*/

/* ----- заполнение значениями изображения таблицы "Скважины" ----- */

void DBDialogSkvazhini :: TableWidgetFill ()
{
    if (pProbaSelectPlugin == 0) return;
    if (pParent            == 0) return;

    QTableWidget *pTable = ui->tblList;

    bool result;
    int  row_idx;
    int sel_row = -1;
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
    ui->tblList->clear ();

    /* создание столбцов в таблице */
    ui->tblList->setColumnCount ( 3);

    /* формирование заголовков таблицы */
    QTableWidgetItem *newItem0 = new QTableWidgetItem(QString("Индекс"));
    ui->tblList->setHorizontalHeaderItem (0, newItem0);

    QTableWidgetItem *newItem1 = new QTableWidgetItem(QString("Название объекта"));
    ui->tblList->setHorizontalHeaderItem (1, newItem1);

    QTableWidgetItem *newItem2 = new QTableWidgetItem(QString("Пояснения"));
    ui->tblList->setHorizontalHeaderItem (2, newItem2);

    // проход по всем элементам типа object древовидной модели
    // (это элементы, являющиеся дочерними к корневому) и за-
    // полнение combobox
    // получаем указатель на древовидную модель
    QAbstractItemModel *p_tree_model = pProbaSelectPlugin->GetpTreeModel ();
    // с его помощью становимся на корневой элемент
    QModelIndex idx_root = *pParent; /* p_tree_model->index (0, 0).parent(); */
//  if (idx_root.isValid() != true) return;
    if (!idx_root.isValid()) return;
    // узнаём сколько потомков у корневого элемента
    int elements_count = p_tree_model->rowCount (idx_root);
    // проход по всем потомкам корневого элемента и занесение их названий в combobox
    for (int i=0; i<elements_count; i++)
    {
        QModelIndex idx_curr  = p_tree_model->index (i, 0, idx_root);
        int         item_type = p_tree_model->data  (idx_curr, (Qt::UserRole+2)).toInt();
        Q_UNUSED (item_type)

        TDBTableRecordSkvazhina element;
//      pProbaSelectPlugin->TreeReadByModelIndexSkvazhina (idx_curr, &element);
//      ui->cmbFiltr1->addItem (object.NAME, object.ID);

        QString val;
        QTableWidgetItem *p_item0;
        QTableWidgetItem *p_item1;
        QTableWidgetItem *p_item2;

        /* добавление новой записи в изображение таблицы с перечнем элементов */
        ui->tblList->insertRow (i);

        /* заполнение значение в столбце с индексами */
        val = QString::number (element.ID);
        p_item0 = new QTableWidgetItem (val);
        ui->tblList->setItem (i, 0, p_item0);

        /* заполнение значение в столбце с названиями элементов */
        val = element.NAME;
        p_item1 = new QTableWidgetItem (val);
        ui->tblList->setItem (i, 1, p_item1);

        /* заполнение значение в столбце с описаниями элементов */
        val = element.DESCRIPTION;
        p_item2 = new QTableWidgetItem (val);
        ui->tblList->setItem (i, 2, p_item2);
    }
    // установка на элемент ComboBox, соответствующий тому объекту, который в настоящий момент выбран
//  ui->cmbFiltr1->setCurrentIndex (sel_idx);
//  ui->tblList->selectRow (sel_idx);

    ui->tblList->setFocus ();

    // Ресайзим колонки по содержимому
    ui->tblList->resizeColumnsToContents ();

    /* после заполнения таблицы отключаем блокировку обработки выбора записи */
    SelectSlotBlocked = false;
}
