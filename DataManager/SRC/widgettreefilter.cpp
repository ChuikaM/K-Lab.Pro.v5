#include "widgettreefilter.h"
#include "ui_widgettreefilter.h"

WidgetTreeFilter::WidgetTreeFilter(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WidgetTreeFilter)
{
    ui->setupUi(this);

    pMainObject = 0;

    ui->rbtFiltr0->setChecked (true );
    ui->rbtFiltr1->setChecked (false);
    ui->rbtFiltr2->setChecked (false);

    ui->cmbFiltr1->setEnabled (false);
    ui->edtFiltr2->setEnabled (false);

    ui->cmbFiltr1->clear ();
    ui->edtFiltr2->clear ();

    ConnectUISignals    ();
}

WidgetTreeFilter::~WidgetTreeFilter()
{
    delete ui;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
//void WidgetTreeFilter :: SetMainObject (ProbaSelect *argpMainObject)
void WidgetTreeFilter :: SetMainObject (TDataManager *argpMainObject)
{
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    TDBSignals *p_signals = pMainObject->GetDBSignals ();

    QObject :: connect (p_signals, SIGNAL(SignalDataOpened        ()), this, SLOT (SlotOnDataBaseStatusChanged ()));
    QObject :: connect (p_signals, SIGNAL(SignalDataClosed        ()), this, SLOT (SlotOnDataBaseStatusChanged ()));
    QObject :: connect (p_signals, SIGNAL(SignalDataChangedObject ()), this, SLOT (SlotOnDataBaseStatusChanged ()));

    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeFilter :: ShowCurrentFilter ()
{
    if (pMainObject == 0) return;

    int     filtertype  = 0 ;
    QString filtertext  = "";
    QString sel_obj_idx = "";

    DisconnectUISignals ();

    filtertype = pMainObject->GetObjectFilterType ();
    filtertext = pMainObject->GetObjectFilterText ();

    switch (filtertype)
    {
        case 0: // (0) - отсутствие фильтрации

            ui->rbtFiltr0->setChecked (true );
            ui->rbtFiltr1->setChecked (false);
            ui->rbtFiltr2->setChecked (false);

            ui->cmbFiltr1->setEnabled (false);
            ui->edtFiltr2->setEnabled (false);

            break;

        case 1: // (1) - жёсткое равенство ИДЕНТИФИКАТОРА объекта

            ui->rbtFiltr0->setChecked (false);
            ui->rbtFiltr1->setChecked (true );
            ui->rbtFiltr2->setChecked (false);

            ui->cmbFiltr1->setEnabled (true );
            ui->edtFiltr2->setEnabled (false);

            for (int i=0; i<ui->cmbFiltr1->count (); i++)
            {
                sel_obj_idx = ui->cmbFiltr1->itemData (i).toString ();
                if (sel_obj_idx == filtertext) ui->cmbFiltr1->setCurrentIndex (i);
            }

            break;

        case 2: // (2) - наличие вхождения подстроки в поле ИМЯ объекта

            ui->rbtFiltr0->setChecked (false);
            ui->rbtFiltr1->setChecked (false);
            ui->rbtFiltr2->setChecked (true );

            ui->cmbFiltr1->setEnabled (false);
            ui->edtFiltr2->setEnabled (true );

            ui->edtFiltr2->setText (filtertext);

            break;

        default: ;

            ui->rbtFiltr0->setChecked (true );
            ui->rbtFiltr1->setChecked (false);
            ui->rbtFiltr2->setChecked (false);

            ui->cmbFiltr1->setEnabled (false);
            ui->edtFiltr2->setEnabled (false);

            break;
    }

    ConnectUISignals    ();

    return;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeFilter :: ConnectUISignals ()
{
    // привязка к событиям фильтрации древовидного списка
    QObject :: connect (ui->rbtFiltr0, SIGNAL (clicked     (       )), this, SLOT (SlotSetFilter ()));
    QObject :: connect (ui->rbtFiltr1, SIGNAL (clicked     (       )), this, SLOT (SlotSetFilter ()));
    QObject :: connect (ui->rbtFiltr2, SIGNAL (clicked     (       )), this, SLOT (SlotSetFilter ()));
    QObject :: connect (ui->edtFiltr2, SIGNAL (textChanged (QString)), this, SLOT (SlotSetFilter ()));
    QObject :: connect (ui->cmbFiltr1, SIGNAL (activated   (int    )), this, SLOT (SlotSetFilter ()));
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeFilter :: DisconnectUISignals ()
{
    // привязка к событиям фильтрации древовидного списка
    QObject :: disconnect (ui->rbtFiltr0, SIGNAL (clicked     (       )), this, SLOT (SlotSetFilter ()));
    QObject :: disconnect (ui->rbtFiltr1, SIGNAL (clicked     (       )), this, SLOT (SlotSetFilter ()));
    QObject :: disconnect (ui->rbtFiltr2, SIGNAL (clicked     (       )), this, SLOT (SlotSetFilter ()));
    QObject :: disconnect (ui->edtFiltr2, SIGNAL (textChanged (QString)), this, SLOT (SlotSetFilter ()));
    QObject :: disconnect (ui->cmbFiltr1, SIGNAL (activated   (int    )), this, SLOT (SlotSetFilter ()));
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeFilter :: ComboBoxFill ()
{
    bool result;
    int  sel_idx = 0;

    // проверяем, был ли уже загружен Plugin
    if (pMainObject == 0) return;

    /* проверка того, что соединение с БД установлено */
    if (!pMainObject->IsConnectedDB ()) return;

    // первоначальная очистка списка объектов в ComboBox
    ui->cmbFiltr1->clear ();

    // проход по всем элементам типа object древовидной модели
    // (это элементы, являющиеся дочерними к корневому) и за-
    // полнение combobox
    // получаем указатель на древовидную модель
    QAbstractItemModel *p_tree_model = pMainObject->GetpTreeModel ();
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
        object = p_tree_model->data  (idx_curr, (Qt::UserRole+3)).value <TDBTableRecordObject> ();
        ui->cmbFiltr1->addItem (object.NAME, object.ID);
    }
    // установка на элемент ComboBox, соответствующий тому объекту, который в настоящий момент выбран
    ui->cmbFiltr1->setCurrentIndex (sel_idx);

    Q_UNUSED (result)
    return;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeFilter :: SlotSetFilter ()
{
    // проверяем, был ли уже загружен Plugin
    if (pMainObject == 0) return;

    /* проверка того, что соединение с БД установлено */
    if (!pMainObject->IsConnectedDB ()) return;

    /* обработка выбранного типа фильтра по объектам */
    if      (ui->rbtFiltr0->isChecked ())
    {
        ui->cmbFiltr1->setEnabled (false);
        ui->edtFiltr2->setEnabled (false);

        pMainObject->SetFiltrForTreeModel     (0, "");
    }
    else if (ui->rbtFiltr1->isChecked ())
    {
        ui->cmbFiltr1->setEnabled (true );
        ui->edtFiltr2->setEnabled (false);

        int curr_idx = ui->cmbFiltr1->currentIndex();
        if (curr_idx < 0)
        {
            pMainObject->SetFiltrForTreeModel     (1, "-1");
        }
        else
        {
            QString sel_obj_idx;
            sel_obj_idx = ui->cmbFiltr1->itemData (curr_idx).toString ();
            pMainObject->SetFiltrForTreeModel     (1, sel_obj_idx);
        }
//      SlotObjectSelectActivated ();
    }
    else if (ui->rbtFiltr2->isChecked ())
    {
        ui->cmbFiltr1->setEnabled (false);
        ui->edtFiltr2->setEnabled (true );

        QString text;
        text = ui->edtFiltr2->text ();
        pMainObject->SetFiltrForTreeModel     (2, text);
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void WidgetTreeFilter :: SlotOnDataBaseStatusChanged ()
{
    // проверяем, был ли уже загружен Plugin
    if (pMainObject == 0) return;

    /* проверка того, что соединение с БД установлено */
    if (!pMainObject->IsConnectedDB ())
    {
        ui->rbtFiltr0->setChecked (true );
        ui->rbtFiltr1->setChecked (false);
        ui->rbtFiltr2->setChecked (false);

        ui->cmbFiltr1->setEnabled (false);
        ui->edtFiltr2->setEnabled (false);

        ui->cmbFiltr1->clear ();
        ui->edtFiltr2->clear ();
    }
    else
    {
        ComboBoxFill ();
        ShowCurrentFilter ();
    }

    return;
}
/*------------------------------------------------------------------*/
