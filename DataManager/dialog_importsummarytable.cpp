#include <QDialog>
#include <QKeyEvent>
#include <QCheckBox>
#include "dialog_importsummarytable.h"
#include "ui_dialog_importsummarytable.h"

Dialog_importSummaryTable::Dialog_importSummaryTable(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_importSummaryTable)
{
    ui->setupUi(this);

    ui->label_info->setText ("в EXCEL - скопируйте,\nв это окно - вставьте (Ctrl+V  или  Shift+INS)");
    ui->label_info->setStyleSheet ("color: rgb(250, 50, 50); font: bold 14px;");
    ui->label_info->setAlignment (Qt::AlignHCenter | Qt::AlignVCenter);




    /*
    ui->tableWidget->resizeColumnsToContents ();
    ui->tableWidget->horizontalHeader()->setStretchLastSection (true);
    ui->tableWidget->verticalHeader()->setHidden (true);
    ui->tableWidget->setSelectionBehavior (QAbstractItemView::SelectRows);

    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnCount(0);

    pFrameHint = new QFrame (this);
    //pFrameHint->setGeometry (ui->tableWidget->geometry());

    pLabelHint = new QLabel (this);
    pLabelHint->setText ("Скопируйте нужные данные в Вашей таблице, \nпосле чего перейдите в это окно и нажмите Ctrl-V");
    pLabelHint->setStyleSheet ("color: rgb(255, 50, 50); font: bold 14px;");
    pLabelHint->setAlignment (Qt::AlignHCenter | Qt::AlignVCenter);
    ui->tableWidget->setCellWidget(0,0,pLabelHint);
    */
    //ui->tableWidget->setColumnCount(5);                                     // Указываем число колонок
    ui->tableWidget->setShowGrid(true);                                     // Включаем сетку
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);  // Разрешаем выделение только одного элемента
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);   // Разрешаем выделение построчно
/*
    QStringList horzHeaders;  horzHeaders << "заг1" << "заг2" << "заг3" << "заг4" << "заг5";
    ui->tableWidget->setColumnCount(horzHeaders.size());
    ui->tableWidget->setHorizontalHeaderLabels( horzHeaders );
*/
    QStringList list_header_str = {"param1","param2","param3","param4","param5"};
    ui->tableWidget->setColumnCount(list_header_str.size());
    ui->tableWidget->setHorizontalHeaderLabels(list_header_str);
    ui->tableWidget->verticalHeader()->setHidden (true);
    int i;

    ui->tableWidget->insertRow(0);
    for(i=0;i<list_header_str.length();i++)
    {
      //ui->tableWidget->insertColumn(i);

      QTableWidgetItem *item_check = new QTableWidgetItem(); // создаём чекбокс
      item_check->data(Qt::CheckStateRole);
      item_check->setCheckState(Qt::Checked);    // выставляем состояние чекбокса в Checked (иначе Unchecked)   прочитать его: ui->tableWidget->item(0,i)->checkState();
      ui->tableWidget->setItem(0,i,item_check);  //item_check->setTextAlignment(Qt::AlignCenter); - не работает!

      //Qt::CheckState state = ui->tableWidget->item(0,i)->checkState(); //Unchecked, PartiallyChecked, Checked          if(state==Qt::Checked) ...

      /*
      QWidget *checkWidget = new QWidget(this);
      QCheckBox *checkBox = new QCheckBox(this);
      QHBoxLayout *lay = new QHBoxLayout(checkWidget);
      lay->addWidget(checkBox);
      lay->setAlignment(Qt::AlignCenter);
      lay->setContentsMargins(0,0,0,0);
      ui->tableWidget->setCellWidget(0,i,checkWidget);
      ui->tableWidget->cellWidget(0,i)->layout()->widget()->checkState(); - не работает!
      */




      //ui->tableWidget->item(0,i)->checkState();
    }

    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);       // Растягиваем последнюю колонку на всё доступное пространство
    //ui->tableWidget->hideColumn(0);                                         // Скрываем колонку под номером 0
/*
    //заполнение QTableWidget
    QVector<QString> data = {"str0","str1","str2"};

    i = 0;
    for (auto item_: data)
    {
        // Вставляем строку
        ui->tableWidget->insertRow(i);
        ui->tableWidget->setItem(i,0, new QTableWidgetItem(item_));


        QTableWidgetItem *item_check = new QTableWidgetItem(); // создаём чекбокс
        item_check->data(Qt::CheckStateRole);
        item_check->setCheckState(Qt::Checked);    // выставляем состояние чекбокса в Checked, иначе в Unchecked
        ui->tableWidget->setItem(i,1, item_check); // устанавливаем чекбокс во вторую колонку

        ui->tableWidget->setItem(i,2, new QTableWidgetItem(item_ + "+0"));
        ui->tableWidget->setItem(i,3, new QTableWidgetItem(item_ + "+1"));
        ui->tableWidget->setItem(i,4, new QTableWidgetItem(item_ + "+2"));

        i++;
    }

    // Ресайзим колонки по содержимому
    ui->tableWidget->resizeColumnsToContents();
*/
    //ui->tableWidget->setLayout(
/*
    QGridLayout *p_layout = new QGridLayout;
    p_layout->addWidget (pLabelHint);
    pFrameHint->setLayout (p_layout);
*/
}


Dialog_importSummaryTable::~Dialog_importSummaryTable()
{
    delete ui;
}


void Dialog_importSummaryTable::keyPressEvent (QKeyEvent *event)
{
    if(event->matches(QKeySequence::Copy) )
    {
    }
    else
    if(event->matches(QKeySequence::Paste) )
    {
        PasteFromBuffer();
        //pFrameHint->hide();
    }
    else
    {
        QDialog :: keyPressEvent (event);
    }
}


void Dialog_importSummaryTable::PasteFromBuffer()
{
    int col_cnt = ui->tableWidget->columnCount ();
    int row_cnt = ui->tableWidget->rowCount    ();

    int col = 0;
    int row = 1; //int row = 1; // 0-ая строка используется для выбора смысла столбцов
    QString item_text = "";
    QString buf_text  = qApp->clipboard()->text();
    int     buf_pos   =  0;
    int     buf_size  =  buf_text.size();
    bool    exit_flag = false;

    while (!exit_flag)
    {
        if (buf_pos >= buf_size) exit_flag = true; //end of buffer
        else
        if ((buf_text.at(buf_pos) == QChar('\t')) || (buf_text.at(buf_pos) == QChar('\n')))
        { // end of item or end of line
            if (row >= row_cnt) { row_cnt=row+1; ui->tableWidget->setRowCount(row_cnt); }
            if (col >= col_cnt) //{col_cnt = col + 1; ui->tableWidget->setColumnCount (col_cnt);};}
            {
                col_cnt=col+1;
                ui->tableWidget->setColumnCount(col_cnt);
                int col_idx=col_cnt-1;
                /*
                TExperimentParamNames names;
                TExperimentParamNames::TParamID def_type = TExperimentParamNames::parNO_USE;
                ui->tableWidget->setHorizontalHeaderItem(col_idx, new QTableWidgetItem(names.ShortName(def_type)));
                SetHeaderType(col_idx,def_type);
                */
            }
            QTableWidgetItem *p_item = new QTableWidgetItem(item_text);
            ui->tableWidget->setItem(row,col,p_item);
            item_text = "";
            col++;
            if (buf_text.at(buf_pos)==QChar('\n')) { row++; col=0; }
            if (buf_pos >= (buf_size-1)) exit_flag=true; // защита от лишнего \n перед концом буфера
        }
        else
            item_text=item_text.append(buf_text.at(buf_pos)); //reading current word (item)
        buf_pos++ ;
    }

}
