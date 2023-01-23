#include "dlg_exp_fromtable_cmprs.h"
#include "ui_dlg_exp_fromtable_cmprs.h"
#include <QClipboard>
#include <QTableWidgetItem>
#include <QInputDialog>

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

Dialog_ExpFromTable_Cmprs :: Dialog_ExpFromTable_Cmprs (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_ExpFromTable_Cmprs)
{
    ui->setupUi(this);
    ui->tableWidget->resizeColumnsToContents ();
//  ui->tableWidget->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tableWidget->horizontalHeader()->setStretchLastSection (true);
    ui->tableWidget->setSelectionBehavior (QAbstractItemView::SelectRows);
/*
    ui->tableWidget->insertColumn (0);
    ui->tableWidget->insertRow (0);
  ui->tableWidget->setItemDelegateForRow (0, new ADelegate(ui->tableWidget));
*/
/*
    // создание строк в таблице данных
    ui->tableWidget->setRowCount    (4);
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
*/

    QObject :: connect (ui->tableWidget->selectionModel(), SIGNAL(selectionChanged(const QItemSelection &, const QItemSelection &)), SLOT(SlotOnRowSelection()));
    // !!!ATT!!! this fragment based on code from link:
    // http://www.cyberforum.ru/qt/thread2211209.html
    QObject :: connect (ui->tableWidget->horizontalHeader(), SIGNAL(sectionClicked (int)), this, SLOT(SlotColumnTypeSelect(int)));

//  QObject :: connect (this, SIGNAL (resizeEvent (QResizeEvent *)), this, SLOT (SlotCenterTheHintText()));

    // первоначальная очистка таблицы
    ClearTable ();
    ui->btnDelRows->setEnabled (false);

    // скрываем вертикальный заголовок
    ui->tableWidget->verticalHeader()->setHidden (true);

    // очищаем список описаний столбцов
    HeadersType.clear ();

    // создаём подсказку
    pFrameHint = new QFrame (this);

    pLabelHint = new QLabel (this);
    pLabelHint->setText ("Скопируйте нужные данные в Вашей таблице, \nпосле чего перейдите в это окно и нажмите Ctrl-V");
    pLabelHint->setStyleSheet ("color: rgb(255, 50, 50); font: bold 14px;");
    pLabelHint->setAlignment (Qt::AlignHCenter | Qt::AlignVCenter);

    QGridLayout *p_layout = new QGridLayout;
    p_layout->addWidget (pLabelHint);
    pFrameHint->setLayout (p_layout);

}

Dialog_ExpFromTable_Cmprs::~Dialog_ExpFromTable_Cmprs()
{
    delete ui;
}
/*------------------------------------------------------------------*/
void Dialog_ExpFromTable_Cmprs :: SlotColumnTypeSelect (int ColIdx)
{
    QStringList items;

/*
    !!!ATT!!! пример использования стандартного заголовка выбора значения
              из списка взят из: http://www.cyberforum.ru/qt/thread1271199.html
    items << QString::fromUtf8("Весна") << QString::fromUtf8("Лето")
          << QString::fromUtf8("Осень") << QString::fromUtf8("Зима");
*/
    TExperimentParamNames names;
    items << names.Name (TExperimentParamNames :: parNO_USE            )
          << names.Name (TExperimentParamNames :: parTIME_SEC          )
          << names.Name (TExperimentParamNames :: parTIME_MIN          )
          << names.Name (TExperimentParamNames :: parSTEP_NO           )
          << names.Name (TExperimentParamNames :: parSAMPLE_HEIGHT_MM  )
          << names.Name (TExperimentParamNames :: parSAMPLE_DIAMETER_MM)
          << names.Name (TExperimentParamNames :: parDELTA_H_MM        )
          << names.Name (TExperimentParamNames :: parEPSYLON_D_E       )
          << names.Name (TExperimentParamNames :: parEPSYLON_PERCENT   )
          << names.Name (TExperimentParamNames :: parSIGMA_KPA         )
          << names.Name (TExperimentParamNames :: parSIGMA_MPA         )
          ;

    bool ok;

    int curr_item_idx = items.indexOf (names.Name (GetHeaderType (ColIdx)));
    // Параметры метода getItem() по порядку: (1) родительский виджет,
    // (2) заголовок диалогового окна, (3) надпись над списком выбора,
    // (4) список значений, (5) начальный элемент,
    // (6) редактируемый список, (7) если была нажата кнопка Cancel, то false, иначе - true.
    QString item = QInputDialog::getItem(this,
                                         QString::fromUtf8("Выбор параметра"),
                                         QString::fromUtf8("Выберите параметр, находящийся в столбце:"), items, curr_item_idx, false, &ok);
    if (ok && !item.isEmpty())
    {
        TExperimentParamNames::TParamID sel_id = names.ID (item);
        ui->tableWidget->setHorizontalHeaderItem (ColIdx, new QTableWidgetItem(names.ShortName(sel_id)));
        SetHeaderType (ColIdx, sel_id);
    }

}

/*------------------------------------------------------------------*/
// !!!ATT!!! this fragment based on code from link:
// http://qaru.site/questions/337587/selected-rowsline-in-qtableview-copy-to-qclipboard

void Dialog_ExpFromTable_Cmprs :: keyPressEvent (QKeyEvent * event)
{
    if(event->matches(QKeySequence::Copy) )
    {
//      copy();
    }
    else if(event->matches(QKeySequence::Paste) )
    {
//      paste();
        PasteFromBuffer ();
        pFrameHint->hide ();
    }
    else
    {
        QDialog :: keyPressEvent (event);
    }
}
/*------------------------------------------------------------------*/
// !!!ATT!!! this fragment based on code from link:
// http://qaru.site/questions/337587/selected-rowsline-in-qtableview-copy-to-qclipboard
void Dialog_ExpFromTable_Cmprs :: PasteFromBuffer ()
{
#ifdef __DELETED_FRAGMENT__
    int     col_no    = -1;
    int     line_no   = -1;
//  QString line_text = "";
    QString item_text = "";
    int     column_count = ui->tableWidget->columnCount ();
/*
    line_no = ui->tableWidget->selectionModel()->currentIndex().row();
    if (line_no <   0) line_no = 0;
    if (line_no >= 32) line_no = 0;
*/

    ui->tableWidget->insertRow (ui->tableWidget->rowCount());
    line_no = 0;
    col_no  = 0;

    QString buf_text = qApp->clipboard()->text();
    int     buf_pos   =  0;
    int     buf_size  =  buf_text.size();

    bool exit_flag = false;
    while (!exit_flag)
    {
        if (buf_pos >= buf_size)
        {
            // end of buffer
            exit_flag = true;
        }
        else if (buf_text.at(buf_pos) == QChar('\n'))
        {
            // end of line

            ui->tableWidget->insertRow (ui->tableWidget->rowCount());

//          line_text = "";
            item_text = "";
            line_no   ++  ;
            col_no    =  0;
//          if (line_no >= 32)           exit_flag = true;
            if (buf_pos >= (buf_size-1)) exit_flag = true; // защита от лишнего \n перед концом буфера
        }
        else if (buf_text.at(buf_pos) == QChar('\t'))
        {
            // end of item

            if (col_no >= column_count) {column_count = col_no + 1; ui->tableWidget->setColumnCount (column_count); }

            QTableWidgetItem *p_item = new QTableWidgetItem (item_text);
            ui->tableWidget->setItem (line_no, col_no, p_item);

            item_text = "";
            col_no    ++  ;
//          if (line_no >= 32)           exit_flag = true;
            if (buf_pos >= (buf_size-1)) exit_flag = true; // защита от лишнего \n перед концом буфера
        }
        else
        {
//          line_text = line_text.append (buf_text.at(buf_pos));
            item_text = item_text.append (buf_text.at(buf_pos));
/*
            QTableWidgetItem *p_item[col] = new QTableWidgetItem (val);
            QColor backcolor = AutoColorForTrend ();
            QColor textcolor = ContrastTextColor (backcolor);
            p_item[col]->setBackground (QBrush(backcolor));
            p_item[col]->setForeground (QBrush(textcolor));
            ui->tableWidget->setItem (i, col, p_item[col]);
            ui->tableWidget->item(i, col)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
*/
/*
            QTableWidgetItem *p_item = new QTableWidgetItem (line_text);
            ui->tableWidget->setItem (line_no, 1, p_item);
//          ui->tableWidget->item(line_no, 0)->setFlags(Qt::ItemIsDragEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
*/
        }
        buf_pos ++ ;
    }
#endif /*__DELETED_FRAGMENT__*/

    int col_cnt = ui->tableWidget->columnCount ();
    int row_cnt = ui->tableWidget->rowCount    ();

    int col = 0;
    int row = 0;
//  int row = 1; // 0-ая строка используется для выбора смысла столбцов

    QString item_text = "";

    QString buf_text = qApp->clipboard()->text();
    int     buf_pos   =  0;
    int     buf_size  =  buf_text.size();

    bool exit_flag = false;
    while (!exit_flag)
    {
        if (buf_pos >= buf_size)
        {
            // end of buffer
            exit_flag = true;
        }
        else if ((buf_text.at(buf_pos) == QChar('\n')) || (buf_text.at(buf_pos) == QChar('\t')))
        {
            // end of item or end of line

            if (row >= row_cnt) {row_cnt = row + 1; ui->tableWidget->setRowCount    (row_cnt);}
//          if (col >= col_cnt) {col_cnt = col + 1; ui->tableWidget->setColumnCount (col_cnt);};}
            if (col >= col_cnt)
            {
                col_cnt = col + 1;
                ui->tableWidget->setColumnCount (col_cnt);

                int col_idx = col_cnt - 1;
                TExperimentParamNames names;
                TExperimentParamNames::TParamID def_type = TExperimentParamNames::parNO_USE;
                ui->tableWidget->setHorizontalHeaderItem (col_idx, new QTableWidgetItem(names.ShortName(def_type)));
                SetHeaderType (col_idx, def_type);
            }

            QTableWidgetItem *p_item = new QTableWidgetItem (item_text);
            ui->tableWidget->setItem (row, col, p_item);
            item_text = "";

            col++;
            if (buf_text.at(buf_pos) == QChar('\n')) {row++; col=0;}
            if (buf_pos >= (buf_size-1)) exit_flag = true; // защита от лишнего \n перед концом буфера
        }
        else
        {
            // reading current word (item)
            item_text = item_text.append (buf_text.at(buf_pos));
        }
        buf_pos ++ ;
    }
}

/*------------------------------------------------------------------*/
/* очистка таблицы                                                  */
/*------------------------------------------------------------------*/
void Dialog_ExpFromTable_Cmprs :: ClearTable ()
{
    ui->tableWidget->clear ();
    // очистка строк в таблице данных
    ui->tableWidget->setRowCount    (0);
    // очистка столбцов в таблице данных
    ui->tableWidget->setColumnCount (0);

    return;
}
/*------------------------------------------------------------------*/
void Dialog_ExpFromTable_Cmprs :: SlotOnRowSelection ()
{
/*
    if (ui->tableWidget->selectionModel()->hasSelection()) ui->btnDelRows->setEnabled (true );
    else                                                   ui->btnDelRows->setEnabled (false);
*/
    bool enable_del_button = false;

    QModelIndexList selectedRows = ui->tableWidget->selectionModel()->selectedRows();
    for (int i=0; i<selectedRows.count(); i++)
    {
        int row = selectedRows[i].row ();
//      if (row != 0) {enable_del_button = true; break;} // 0-ую строку удалять нельзя
        Q_UNUSED (row)
        enable_del_button = true; break;
    }

    if (enable_del_button) ui->btnDelRows->setEnabled (true );
    else                   ui->btnDelRows->setEnabled (false);
}
/*------------------------------------------------------------------*/
/* !!!ATT!!! this fragment based on code from link:                 */
/* http://www.cyberforum.ru/qt/thread1930547.html                   */
void Dialog_ExpFromTable_Cmprs :: on_btnDelRows_clicked ()
{
    QModelIndexList selectedRows = ui->tableWidget->selectionModel()->selectedRows();
    while (!selectedRows.empty())
    {
        int row = selectedRows[0].row();
        ui->tableWidget->removeRow (row);
//      if (row == 0) continue; // 0-ую строку удалять нельзя
        selectedRows = ui->tableWidget->selectionModel()->selectedRows();
    }
}
/*------------------------------------------------------------------*/
void Dialog_ExpFromTable_Cmprs :: resizeEvent (QResizeEvent *e)
{
    Q_UNUSED (e)
    SlotCenterTheHintText ();
}
void Dialog_ExpFromTable_Cmprs :: SlotCenterTheHintText ()
{
   pFrameHint->setGeometry (ui->tableWidget->geometry());
}
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/* Делегат, используемый для вставки ComboBox в 1-ой строке таблицы */
/*------------------------------------------------------------------*/
/* !!!ATT!!! this fragment based on code from link:                 */
/* https://ru.stackoverflow.com/questions/532204/qcombobox-%D0%B2-%D0%B7%D0%B0%D0%B3%D0%BE%D0%BB%D0%BE%D0%B2%D0%BA%D0%B5-qtablewidget/532429 */
/*------------------------------------------------------------------*/
#include <QComboBox>

void ADelegate::paint(QPainter *painter
    , const QStyleOptionViewItem &option
    , const QModelIndex &index) const {

    QStyleOptionComboBox cbox_opt;
    cbox_opt.rect = option.rect;
    cbox_opt.state = QStyle::State_Active | QStyle::State_Enabled;
    cbox_opt.currentText = index.model()->data(index).toString();

    QApplication::style()
        ->drawComplexControl(QStyle::CC_ComboBox, &cbox_opt, painter);

    QApplication::style()
        ->drawControl(QStyle::CE_ComboBoxLabel, &cbox_opt, painter);
}

QWidget *ADelegate::createEditor(QWidget *parent
    , const QStyleOptionViewItem &option
    , const QModelIndex &index) const {

    Q_UNUSED (index)

    QComboBox *cbox = new QComboBox(parent);
    cbox->setGeometry(option.rect);

    TExperimentParamNames pn;
    TExperimentParamNames::TParamID id;
    id = TExperimentParamNames::parNO_USE         ; cbox->addItem (pn.Name (id), id);
    id = TExperimentParamNames::parTIME_SEC       ; cbox->addItem (pn.Name (id), id);
    id = TExperimentParamNames::parTIME_MIN       ; cbox->addItem (pn.Name (id), id);
    id = TExperimentParamNames::parSTEP_NO        ; cbox->addItem (pn.Name (id), id);
    id = TExperimentParamNames::parDELTA_H_MM     ; cbox->addItem (pn.Name (id), id);
    id = TExperimentParamNames::parEPSYLON_D_E    ; cbox->addItem (pn.Name (id), id);
    id = TExperimentParamNames::parEPSYLON_PERCENT; cbox->addItem (pn.Name (id), id);
    id = TExperimentParamNames::parSIGMA_KPA      ; cbox->addItem (pn.Name (id), id);

    return cbox;
}

void ADelegate :: setEditorData (QWidget *editor, const QModelIndex &index) const
{
    // в этой функции на входе данные из модели и указатель на виджет редактора

    QComboBox *p_combobox = static_cast <QComboBox *> (editor);
//  int grunt_type = index.model()->data (index, GRUNT_ROLE).toInt();
//  SelectGruntsInComboBoxByID (p_combobox, grunt_type);
    QString text = index.model()->data (index).toString ();
    p_combobox->setCurrentIndex (p_combobox->findText (text));
}

void ADelegate :: setModelData (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    // сюда попадаем когда редактор делегата теряем фокус/закрывается

    Q_UNUSED (editor)

    QComboBox *p_combobox = static_cast <QComboBox *> (editor);
    int cmb_idx  = p_combobox->currentIndex ();
    int cmd_val  = p_combobox->itemData (cmb_idx).toInt ();
    QString text = p_combobox->itemText (cmb_idx);
//  model->setData (index, grunt_type); // устанавливаем новое значение в модель
    model->setData (index, text); // устанавливаем новое значение в модель

    Q_UNUSED (cmd_val)

}

/*------------------------------------------------------------------*/
bool Dialog_ExpFromTable_Cmprs :: GetPointsList (QVector <DataPoint_OedometricCompression> &PointsList)
{
    // предварительная очистка списка точек данных эксперимента
    PointsList.clear ();

    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    int col_no_epsylon  = -1;    ///< Относительная вертикальная деформация
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа

    for (int i=0; i<ui->tableWidget->columnCount(); i++)
    {
//      QString text = ui->tableWidget->item (0, i)->text ();
//      TExperimentParamNames pn;
        TExperimentParamNames::TParamID val;
//      val = pn.ID (text);
        val = GetHeaderType (i);

        if (0);
        else if (val == TExperimentParamNames::parTIME_SEC          ) col_no_time     = i;
        else if (val == TExperimentParamNames::parTIME_MIN          ) col_no_time     = i;
        else if (val == TExperimentParamNames::parSAMPLE_HEIGHT_MM  ) col_no_height   = i;
        else if (val == TExperimentParamNames::parSAMPLE_DIAMETER_MM) col_no_diameter = i;
        else if (val == TExperimentParamNames::parSTEP_NO           ) col_no_step     = i;
        else if (val == TExperimentParamNames::parDELTA_H_MM        ) col_no_delta_h  = i;
        else if (val == TExperimentParamNames::parEPSYLON_D_E       ) col_no_epsylon  = i;
        else if (val == TExperimentParamNames::parEPSYLON_PERCENT   ) col_no_epsylon  = i;
        else if (val == TExperimentParamNames::parSIGMA_KPA         ) col_no_sigma    = i;
        else if (val == TExperimentParamNames::parSIGMA_MPA         ) col_no_sigma    = i;
    }

    // проход по всем строкам таблицы, считывание данных
    // из нужных столбцов, занесение их в структуру точки данных и
    // добавление точки к списку
    for (int i=0; i<ui->tableWidget->rowCount(); i++)
    {
        DataPoint_OedometricCompression rec;

        // считывание времени измерения)
        if (col_no_time >= 0)
        {
//          double val = ui->tableWidget->item(i, col_no_time)->text().toDouble ();
            QString text = ui->tableWidget->item(i, col_no_time)->text ();
            text.replace (",", ".");
            double val = text.toDouble ();
            if (GetHeaderType (col_no_time) == TExperimentParamNames::parTIME_MIN) val = val * 60.0; // если задано в минутах, переводм в секунды
            rec.TimeSec = val;
        }

        // считывание высоты образца)
        if (col_no_height >= 0)
        {
//          double val = ui->tableWidget->item(i, col_no_height)->text().toDouble ();
            QString text = ui->tableWidget->item(i, col_no_height)->text ();
            text.replace (",", ".");
            double val = text.toDouble ();
            rec.SampleHeight_mm = val;
        }

        // считывание диаметра образца)
        if (col_no_diameter >= 0)
        {
//          double val = ui->tableWidget->item(i, col_no_diameter)->text().toDouble ();
            QString text = ui->tableWidget->item(i, col_no_diameter)->text ();
            text.replace (",", ".");
            double val = text.toDouble ();
            rec.SampleDiameter_mm = val;
        }

        // считывание номера ступени)
        if (col_no_step >= 0)
        {
//          int val = ui->tableWidget->item(i, col_no_step)->text().toInt ();
            QString text = ui->tableWidget->item(i, col_no_step)->text ();
            int val = text.toInt ();
            rec.StepNo = val;
        }

        // считывание вертикальной деформации)
        if (col_no_delta_h >= 0)
        {
            QString text = ui->tableWidget->item(i, col_no_delta_h)->text ();
            text.replace (",", ".");
            double val = text.toDouble ();
            rec.VerticalDeformation_mm = val;
        }

        // считывание относительной вертикальной деформации)
        if (col_no_epsylon >= 0)
        {
            QString text = ui->tableWidget->item(i, col_no_epsylon)->text ();
            text.replace (",", ".");
            double val = text.toDouble ();
            if (GetHeaderType (col_no_epsylon) == TExperimentParamNames::parEPSYLON_PERCENT) val = val / 100.0; // если задано в %, переводм в д.е.
            rec.Epsylon1 = val;
        }

        // считывание относительной вертикального напряжения)
        if (col_no_sigma >= 0)
        {
            QString text = ui->tableWidget->item(i, col_no_sigma)->text ();
            text.replace (",", ".");
            double val = text.toDouble ();
            if (GetHeaderType (col_no_sigma) == TExperimentParamNames::parSIGMA_MPA) val = val * 1000.0; // если заданы в МПа, переводим к kПа
            rec.VerticalPress_kPa = val;
        }

        PointsList.append (rec);
    }

    return true ;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
void Dialog_ExpFromTable_Cmprs :: SetHeaderType (int ColNo, TExperimentParamNames::TParamID ParamID)
{
    if (ColNo < 0) return;
    // если сейчас в списке описателей столбцов меньше элементов
    // чем номер записываемого столбца, то в список добавляется
    // необходимое количество
    while (ColNo > (HeadersType.count() - 1)) HeadersType.append (TExperimentParamNames::parUNKNOWN);

    HeadersType[ColNo] = ParamID;
}
/*------------------------------------------------------------------*/
TExperimentParamNames::TParamID Dialog_ExpFromTable_Cmprs :: GetHeaderType (int ColNo)
{
    if (ColNo <  0                  ) return TExperimentParamNames::parUNKNOWN;
    if (ColNo >= HeadersType.count()) return TExperimentParamNames::parUNKNOWN;
    return HeadersType.at (ColNo);
}
/*------------------------------------------------------------------*/
