#include <QDialog>
#include <QKeyEvent>
#include <QCheckBox>
#include <QComboBox>
#include <QTextCodec>
#include <QFileDialog>
#include "dialog_importsummarytable.h"
#include "ui_dialog_importsummarytable.h"

Dialog_importSummaryTable::Dialog_importSummaryTable(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_importSummaryTable)
{
    ui->setupUi(this);
    ui->label_info->setText ("в EXCEL - скопируйте ,\n здесь - вставьте (\"Ctrl+V\" или \"Shift+Ins\")");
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

    //QStringList list_header_str = {"param1","param2","param3","param4","param5"};
    //ui->tableWidget->setColumnCount(list_header_str.size());
    //ui->tableWidget->setHorizontalHeaderLabels(list_header_str);
    ui->tableWidget->horizontalHeader()->setHidden (true);
    ui->tableWidget->verticalHeader  ()->setHidden (true);

    //fname_config="cfg_imp.json";

//    QStandardItemModel * model = new QStandardItemModel (1, 1);
//    ui->tableWidget->setModel(model);



    //QComboBox* combo = new QComboBox();
    //QTableWidgetItem *item_combo = new QTableWidgetItem();





//--------------------------------------------------------------------
    //без предваврительной вставки строк и столбцов - потом не вставляет ячейки!!!
    ui->tableWidget->insertRow(0);
    ui->tableWidget->insertColumn(0);
    ui->tableWidget->insertColumn(0);
    QTableWidgetItem *item00 = new QTableWidgetItem(); item00->setText("par0"); ui->tableWidget->setItem(0,0,item00);
    QTableWidgetItem *item01 = new QTableWidgetItem(); item01->setText("par1"); ui->tableWidget->setItem(0,1,item01);
/*
    ui->tableWidget->insertRow(0);
    QTableWidgetItem *item10 = new QTableWidgetItem(); item10->setText("text10"); ui->tableWidget->setItem(1,0,item10);
    QTableWidgetItem *item11 = new QTableWidgetItem(); item11->setText("text11"); ui->tableWidget->setItem(1,1,item11);
*/
    /*
    QTableWidgetItem *item2 = ui->tableWidget->item(0,0);
    if(item == nullptr) qDebug() << "(item == nullptr!!!)";
    else                qDebug() << "(item OK!)";
    */


    // Добавляем хранитель значения в нашу модель, обернутого типом QStandartItem
    //QTableWidgetItem* item = new QTableWidgetItem();

    // А вот и наше значение (список элементов для Комбо) инициализированное парами {<value>, <id>}

    //list_param = {{0, "Param0"}, {1, "Param1"}}; // список инициализации //QList< QPair<int, QString> > list_param = { {0, "Param0"}, {1, "Param1"}};

    // Для отображения устанавливаем значение по умолчанию. Первый элемент из нашего списка
    //item->setData(Qt::DisplayRole, list_param[0].second); // DisplayRole - встроенная роль, которая говорит отображению, что связанные с ней данные надо отобразить

    // Сохраним текущий id из списка под ролью Qt::UserRole +1    (Для чего это нужно будет описано ниже)
    //item->setData(Qt::EditRole, list_param[0].second);

    // И наконец наш список значений для Комбо. (см. п.1 в Пояснениях)
    //item->setData( QVariant::fromValue(data), Qt::UserRole +2);

    // Инициализировали нашу обертку нашими значениями. Теперь отправляем это в model
    //model->setItem(0, 0, item);
    //ui->tableWidget->setItem(0, 0, item);

    // Куда пропали аргументы класса делегата вы уже поняли. Если нужны пояснения то п.2
    LoadSettings();
    Delegate *delegate = new Delegate(list_param.name, this);
    //ui->tableWidget->setItemDelegate(delegate);
    //ui->tableWidget->setItemDelegateForColumn(0, delegate);

    ui->tableWidget->setItemDelegateForRow(0, delegate);
    //LoadSettings();

    //ui->tableWidget->setHorizontalHeaderItem(0, item);

    // С вашего разрешения я воспользуюсь лямда-функцией, чтобы все было в одном месте
    // Вы можете оставить ваш коннект (включая функцию-слот) таким как он был
//    connect(model, &QTableWidgetItem::itemChanged, this, [=](QStandardItem* item)
//    {
//        qDebug() << "Current Item Is Changed. "
//                 << " ID = " << item->data(Qt::UserRole +1).toInt()
//                 << " VALUE = " << item->data(Qt::DisplayRole).toString();
//    });

//--------------------------------------------------------------------


    //ui->tableWidget->setHorizontalHeaderItem(0,item_combo); // table->setCellWidget(row,col,combo);
    //ui->tableWidget->setHorizontalHeaderItem(1,item_combo);

    //int i;
    //for(i=0;i<list_header_str.length();i++)
    //{
      //ui->tableWidget->insertColumn(i);

      /*
      QTableWidgetItem *item_check = new QTableWidgetItem();
      item_check->data(Qt::CheckStateRole);
      item_check->setCheckState(Qt::Checked);    // выставляем состояние чекбокса в Checked (иначе Unchecked)   прочитать его: ui->tableWidget->item(0,i)->checkState();
      ui->tableWidget->setItem(0,i,item_check);  //item_check->setTextAlignment(Qt::AlignCenter); - не работает!
      */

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
    //}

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
    SaveSettings();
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
    int row_cnt = 0; //ui->tableWidget->rowCount    ();

    int col = 0;
    int row = 0; // 0-ая строка используется для выбора смысла столбцов
    QString item_text = "";
    QString buf_text  = qApp->clipboard()->text();
    int     buf_pos   = 0;
    int     buf_size  = buf_text.size();
    bool    exit_flag = false;

    while (!exit_flag)
    {
        if(row>0) break;

        if (buf_pos >= buf_size) exit_flag = true; //end of buffer
        else
        if ((buf_text.at(buf_pos) == QChar('\t')) || (buf_text.at(buf_pos) == QChar('\n')))
        { // end of item or end of line
            //if (buf_text.at(buf_pos) == QChar('\n')) break;

            if (row >= row_cnt)
            {
                row_cnt=row+1;
                ui->tableWidget->setRowCount(row_cnt+1);
            }
            if (col >= col_cnt)
            {
                //col_cnt=col+1; ui->tableWidget->setColumnCount(col_cnt);

                /*
                int col_idx=col_cnt-1;
                TExperimentParamNames names;
                TExperimentParamNames::TParamID def_type = TExperimentParamNames::parNO_USE;
                ui->tableWidget->setHorizontalHeaderItem(col_idx, new QTableWidgetItem(names.ShortName(def_type)));
                SetHeaderType(col_idx,def_type);
                */
            }
            else
            {
                QTableWidgetItem *p_item = new QTableWidgetItem(item_text);
                ui->tableWidget->setItem(row+1,col,p_item);
                item_text = "";
            }
            col++;
            if (buf_text.at(buf_pos)==QChar('\n')) { row++; col=0; }
            if (buf_pos >= (buf_size-1)) exit_flag=true; // защита от лишнего \n перед концом буфера
        }
        else
            item_text=item_text.append(buf_text.at(buf_pos)); //reading current word (item)
        buf_pos++;
    }

}

const QString str_neisp=QString("Не исп.");

void Dialog_importSummaryTable::LoadSettings(QString fname)
{
    QFile file;
    QJsonObject jObj,jObj2,jObj3;
    QJsonArray jArr;
    int i,npar,ncol;

    file.setFileName(fname);
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    jObj = QJsonDocument::fromJson(file.readAll()).object();
    jObj2 = jObj["ConfigImport"].toObject();

    jArr = jObj2["Params"].toArray();
    npar=jArr.size();

    list_param.name.clear();
    list_param.type.clear();
    list_param.idx2.clear();

    for(i=0;i<npar;i++)
    {
        jObj3 = jArr[i].toObject();  //qDebug() << QString("read param[") + QString::number(i) + "] code="+ QString::number(jObj3["code"].toInt()) + " name="+jObj3["name"].toString();
        list_param.name.append(QPair<int,QString> (jObj3["code"].toInt(), jObj3["name"].toString()));
        list_param.type.append(QPair<int,QString> (jObj3["code"].toInt(), jObj3["type"].toString())); //text, int, float
        list_param.idx2.append(QPair<int,int>     (jObj3["code"].toInt(), jObj3["idx2"].toInt()));
    }
/*
    jArr = jObj2["ParamsType"].toArray();
    npar_type=jArr.size();
    for(i=0;i<npar_type;i++)
    {
        jObj3 = jArr[i].toObject();
        list_param_type.append(QPair<int,QString> (jObj3["code"].toInt(), jObj3["type"].toString())); //text, int, float
    }
*/
    jArr = jObj2["Columns"].toArray();
    ncol=jArr.size();

    ui->tableWidget->clear();
    ui->tableWidget->setColumnCount(0);
    ui->tableWidget->setColumnCount(ncol);
    for(i=0;i<ncol;i++)
    {                              //qDebug() << QString("read column[") + QString::number(i) + "]="  + QString::number(jArr[i].toInt());
        QTableWidgetItem *item = new QTableWidgetItem(); ui->tableWidget->setItem(0,i,item);
        int code=jArr[i].toInt();
        QString str=str_neisp;
        for(int j=0; j<list_param.name.length(); j++)
            if(list_param.name[j].first==code)
            {
                str=list_param.name[j].second;
                break;
            }
        ui->tableWidget->item(0,i)->setText(str);
    }
    file.close();    //qDebug() << jObj;
}


void Dialog_importSummaryTable::SaveSettings(QString fname)
{
    int i,ncol,code;
    QJsonObject jObj,jObj2,jObjConfigimport;
    QJsonArray jArrPar,jArrCol;
    QTableWidgetItem *item;
                                        //jsonObj.insert("ParamName1", QJsonValue::fromVariant("1"));
                                        //jsonObj.insert("ParamName2", QJsonValue::fromVariant("2"));
                                        //jsonObj["ParamName1"] = 1;
                                        //QString fname_config2="cfg_imp2.json";
                                        //QString str;
    ncol = ui->tableWidget->columnCount();
    for(i=0; i<list_param.name.length(); i++)
    {
        jObj2.insert("code",list_param.name[i].first);
        jObj2.insert("name",list_param.name[i].second);
        jObj2.insert("type",list_param.type[i].second);
        jObj2.insert("idx2",list_param.idx2[i].second);
        jArrPar.push_back(jObj2);
    }
    jObj.insert("Params",jArrPar);
/*
    for(i=0; i<list_param_type.length(); i++)
    {
        jObj2.insert("code",list_param_type[i].first);
        jObj2.insert("type",list_param_type[i].second);
        jArrParType.push_back(jObj2);
    }
    jObj.insert("ParamsType",jArrParType);
*/
    for(i=0;i<ncol;i++)
    {
        item=ui->tableWidget->item(0,i);
        code=0; //строка "Не исп."
        if(item)
            for(int j=0; j<list_param.name.length(); j++)
                if(list_param.name[j].second==item->text())
                {
                    code=list_param.name[j].first; //str=QString::number(list_param[j].first);
                    break;
                }
        jArrCol.push_back(code);
    }
    jObj.insert("Columns",jArrCol);

    jObjConfigimport["ConfigImport"] = jObj;
    QJsonDocument jsonDoc(jObjConfigimport);    //QString jsonString = doc.toJson(QJsonDocument::Indented);
    QFile file;
    file.setFileName(fname);
    file.open(QIODevice::WriteOnly | QIODevice::Text);
    file.write(jsonDoc.toJson());
    file.close();
}




bool Dialog_importSummaryTable::GetResult(int &ncol,QVector<QString> &vector)
{   //qDebug() << QString("GetResult()");
    int col,ncol_rezult,row,nrow;
    QTableWidgetItem *item;
    QString str,str2;
    QVector<QString> vector_row;

    vector.clear();
    vector_row.clear();

    ncol=ncol_rezult=ui->tableWidget->columnCount();
    nrow=ui->tableWidget->rowCount();

    //первая строка - заголовки колонок
    for(col=0;col<ncol;col++)
    {
        str=str2=ui->tableWidget->item(0,col)->text();
        if(str==str_neisp) ncol_rezult--;
        else
        {
         QPair<int,QString> val;
         foreach(val,list_param.name) if(val.second == str) str2=QString::number(val.first);
         str=str2;
         vector_row.append(str);           qDebug() << "header["+QString::number(col)+"]=" + str;
        }
    }
    vector.append(vector_row);

    //следующие строки - данные
    for(row=1;row<nrow;row++)
    {
                                           qDebug() << "";
        vector_row.clear();
        for(col=0;col<ncol;col++)
        {
            if(ui->tableWidget->item(0,col)->text()==str_neisp) continue;
            str="";
            if((item=ui->tableWidget->item(row,col)))
            {
                str=item->text();          qDebug() << "item["+QString::number(row)+","+QString::number(col)+"]=" + str;
            }
            vector_row.append(str);
        }
        vector.append(vector_row);
    }
    nrow--; //потому что начинаем с 1
    ncol=ncol_rezult;

    return true;
}
//================================================================================================================

TParamNames::TParamNames () {}
TParamNames::~TParamNames () {}


void TParamNames::Init ()
{
    Data.clear();
    TData d;
    d.ParamID = parNO_USE            ;    d.ShortName = "Не исп."   ;    d.Name = "Не используется"                    ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parTIME_SEC          ;    d.ShortName = "t (сек)"   ;    d.Name = "Время (сек)"                        ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parTIME_MIN          ;    d.ShortName = "t (мин)"   ;    d.Name = "Время (мин)"                        ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parSTEP_NO           ;    d.ShortName = "№ ступ."   ;    d.Name = "№ ступени"                          ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parSAMPLE_HEIGHT_MM  ;    d.ShortName = "h (мм)"    ;    d.Name = "Высота образца (мм)"                ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parSAMPLE_DIAMETER_MM;    d.ShortName = "Ø (мм)"    ;    d.Name = "Диаметр образца (мм)"               ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parDELTA_H_MM        ;    d.ShortName = "Δh (мм)"   ;    d.Name = "Вертикальная деформация (мм)"       ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parEPSYLON_D_E       ;    d.ShortName = "ε (д.е.)"  ;    d.Name = "Отн. вертикальная деформация (д.е.)";    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parEPSYLON_PERCENT   ;    d.ShortName = "ε (%)"     ;    d.Name = "Отн. вертикальная деформация (%)"   ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parSIGMA_KPA         ;    d.ShortName = "p (кПа)"   ;    d.Name = "Вертикальное давление (кПа)"        ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parSIGMA_MPA         ;    d.ShortName = "p (MПа)"   ;    d.Name = "Вертикальное давление (MПа)"        ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
    d.ParamID = parUNKNOWN           ;    d.ShortName = UNKNOWN_PARAM_SHORT_NAME; d.Name = UNKNOWN_PARAM_NAME          ;    d.SomeParam1 = 0.0;    d.SomeParam2 = 0.0;    Data.append (d);
}


QString TParamNames::GetName (TParamID ParamID)
{
    Init ();
    for(int i=0;i<Data.count();i++) if(Data[i].ParamID==ParamID) return Data[i].Name;
    return UNKNOWN_PARAM_NAME;
}

QString TParamNames::GetShortName (TParamID ParamID)
{
    Init ();
    for(int i=0;i<Data.count();i++) if(Data[i].ParamID==ParamID) return Data[i].ShortName;
    return UNKNOWN_PARAM_SHORT_NAME;
}

TParamNames::TParamID TParamNames::GetID (QString Name)
{
    Init ();
    for(int i=0;i<Data.count();i++) if(Data[i].Name==Name) return Data[i].ParamID;
    return parUNKNOWN;
}

TParamNames::TParamID TParamNames::GetIDByShortName (QString Name)
{
    Init ();
    for(int i=0;i<Data.count();i++) if(Data[i].ShortName==Name) return Data[i].ParamID;
    return parUNKNOWN;
}

//================================================================================================================




Delegate::Delegate(const QList< QPair <int, QString> > list, QObject *parent)
    : QItemDelegate(parent),
      m_list(list)
{
}

QWidget *Delegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QComboBox *comboBox = new QComboBox(parent);
    comboBox->setStyleSheet("QComboBox QAbstractItemView { min-width: 300px; } ");

    for(auto& item: m_list)
    {
        comboBox->addItem(item.second, item.first);
    }

    return comboBox;
}

void Delegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QComboBox *edit = qobject_cast<QComboBox*>(editor);

    model->blockSignals(true);

    // Сохраняем выбранное значение из Комбо
    model->setData(index, edit->currentText(), Qt::DisplayRole);

    // А теперь нам снова надо внести изменения в модель,
    // но при этом мы хотим, чтобы соответствующий сигнал (itemChanged) сработал,
    // поэтому вновь включаем сигналы модели
    model->blockSignals(false);

    // Можешь закоментить оба вызова blockSignals и посмотреть что получится

    // Сохраняем в модель выбранный ID
    // В модель внесли изменения и она эмитирует itemChanged
    // В роли Qt::UserRole +1 у нас ID пары
    model->setData(index, edit->itemData(edit->currentIndex()), Qt::UserRole +1);
}

void Delegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &/*index*/) const
{
    editor->setGeometry(option.rect);
}

void Dialog_importSummaryTable::on_pushButtonSave_clicked()
{
    QString fname=FNAME_CFG_IMP;
    fname = QFileDialog::getSaveFileName(this, "Сохранить настройки в файл", "", "настройки (*.json)");
    if(fname.isNull() == false)
        SaveSettings(fname);
}

void Dialog_importSummaryTable::on_pushButtonLoad_clicked()
{
    QString fname=FNAME_CFG_IMP;
    fname = QFileDialog::getOpenFileName(this, "Загрузить настройки из файла", "", "настройки (*.json)");
    if(fname.isNull() == false)
        LoadSettings(fname);
}
