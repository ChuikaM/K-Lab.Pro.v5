#include <QErrorMessage>
#include <QInputDialog>
#include <QMessageBox>

#include "dlg_processcmprs_intervals.h"
#include "ui_dlg_processcmprs_intervals.h"

#define ALMOST_ZERO_VALUE  1.0e-5

#define TABLE_COLUMNS_COUNT 3
#define TABLE_COLUMN_No    0
#define TABLE_COLUMN_P_I_1 1
#define TABLE_COLUMN_P_I   2


DialogProcessCmprsIntervals::DialogProcessCmprsIntervals(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogProcessCmprsIntervals)
{
    ui->setupUi(this);

    // Предварительная очистка и инициализация Массивов точек - границ конца интервалов
    m_Points.clear ();
    m_PointsOriginal.clear ();

    m_TablePrepare ();

    // пока не реализовано сохранение в файл и считывание
    // из файла, соответствующие кнопки будут скрыты
    ui->btnLoadFromFile->hide ();
    ui->btnSaveToFile  ->hide ();
}

DialogProcessCmprsIntervals::~DialogProcessCmprsIntervals()
{
    delete ui;
}

/// Задать массив точек - границ конца интервалов
/// По смыслу массив должен быть отсортирован по
/// возрастанию, но если даже это не так, он будет
/// отсортирован.
void DialogProcessCmprsIntervals :: SetPoints (QList <double> a_Points)
{
    // Сохраняем резервную копию заданных значений,
    // чтобы при необходимости к ней можно было бы
    // вернуться
    m_PointsOriginal.clear ();
    m_PointsOriginal = a_Points;

    // Заносим заданные значения в текущий массив
    // (при этом также будет проведена сортировка)
    m_SetCurrPointsToSome (a_Points);

    // Отрисовываем текущее состояние
    m_ShowCurrentState ();
}

/// Получить результат - введённый пользователем/отредактированный
/// массив границ конца интервалов
void DialogProcessCmprsIntervals :: GetPoints (QList <double> &a_Points)
{
    a_Points = m_Points;
}

/// Вспомогательная функция:
/// Подготовка (первоначальная инициализация) таблицы,
/// в которой отображаются текущие интервалы
void DialogProcessCmprsIntervals :: m_TablePrepare ()
{
    // Предварительная очистка строк таблицы
    ui->tblObjects->setRowCount (0);

    ui->tblObjects->setSelectionMode (QAbstractItemView:: SingleSelection);
    ui->tblObjects->setSelectionBehavior (QAbstractItemView:: SelectRows);
    ui->tblObjects->resizeColumnsToContents ();
    ui->tblObjects->setEditTriggers (QAbstractItemView::NoEditTriggers);
    ui->tblObjects->horizontalHeader()->setStretchLastSection (true);
    // создание столбцов в таблице данных
    ui->tblObjects->setColumnCount (TABLE_COLUMNS_COUNT);
    // формирование заголовков таблицы данных
    QTableWidgetItem *newItem0 = new QTableWidgetItem(QString("№"));
    ui->tblObjects->setHorizontalHeaderItem (TABLE_COLUMN_No   , newItem0);
    QTableWidgetItem *newItem1 = new QTableWidgetItem(QString("P i-1 (кПа)"));
    ui->tblObjects->setHorizontalHeaderItem (TABLE_COLUMN_P_I_1, newItem1);
    QTableWidgetItem *newItem2 = new QTableWidgetItem(QString("P i (кПа)"));
    ui->tblObjects->setHorizontalHeaderItem (TABLE_COLUMN_P_I  , newItem2);

    // скрываем вертикальный заголовок
    ui->tblObjects->verticalHeader()->setHidden (true);
    // делаем первые три столбца минимальной ширины
    ui->tblObjects->horizontalHeader()->resizeSection (0, 40);
//  ui->tblObjects->horizontalHeader()->resizeSection (1, 40);
//  ui->tblObjects->horizontalHeader()->resizeSection (2, 40);
    // первоначально очищаем таблицу данных
    ui->tblObjects->setRowCount (0);

    return;
}

/// Вспомогательная функция:
/// Приравнивание текущего массива точек
/// к какому либо заданному массиву
/// При этом проводятся необходимые проверки
/// и образования (сортировка, устранение нуля)
void DialogProcessCmprsIntervals :: m_SetCurrPointsToSome (QList <double> a_SomePoints)
{
    // Предварительная очистка текущего массива
    m_Points.clear ();

    // Копирование данных из массива - аргумента.
    // При этом копируются только элементы, значения
    // которых больше нуля (это определяется физическим
    // смыслом - концы интервалов давления должны
    // быть положительными)
    for (int i=0; i<a_SomePoints.size(); i++)
    {
        if (a_SomePoints.at(i) > ALMOST_ZERO_VALUE)
        {
            m_Points.append (a_SomePoints.at(i));
        }
    }

    // Сортировка значений текущего массива
    std::sort (m_Points.begin(), m_Points.end());
}

/// Отображение текущего состояния -
/// показ в таблице границ имеющихся
/// на данный момент интервалов
void DialogProcessCmprsIntervals :: m_ShowCurrentState ()
{
    // первоначально очищаем таблицу данных
    ui->tblObjects->setRowCount (0);

    // Добавление строк таблицы по числу интервалов
    for (int i=0; i<m_Points.size(); i++)
    {
        QString val;
        QTableWidgetItem *p_item[20];
        int col;

        // добавление новой строки в таблицу
        ui->tblObjects->insertRow (i);
        col = 0;

        for (col=0; col<TABLE_COLUMNS_COUNT; col++)
        {
            if (false); // просто для удобства форматирования

            // столбец 0 - порядковый номер строки в таблице и индикатор цвета,
            //             которым будет выводиться график соответствующего образца
            else if (col == TABLE_COLUMN_No)
            {
                val = QString::number (i+1);
                p_item[col] = new QTableWidgetItem (val);
                ui->tblObjects->setItem (i, col, p_item[col]);
            }

            // столбец 1 - P i-1
            else if (col == TABLE_COLUMN_P_I_1)
            {
                val = QString::number ((i<=0) ? 0.0 : m_Points.at(i-1));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblObjects->setItem (i, col, p_item[col]);
            }

            // столбец 2 - P i
            else if (col == TABLE_COLUMN_P_I)
            {
                val = QString::number (m_Points.at(i));
                p_item[col] = new QTableWidgetItem (val);
                ui->tblObjects->setItem (i, col, p_item[col]);
            }

            else break;

        } // end for col

    } // end for row

}


/// По нажатию Ok диалог закрывается с подготовленным результатом,
/// который после закрытия можно будет получить с помощью
/// функции GetPoints
void DialogProcessCmprsIntervals::on_btnOk_clicked()
{
    this->accept ();
}

/// По нажатию Cancel диалог закрывается без подготовленного
/// результата
void DialogProcessCmprsIntervals::on_btnCancel_clicked()
{
    this->reject ();
}

/// По нажатию кнопки отмены изменений текущий массив интервалов
/// возвращается к исходному состоянию
void DialogProcessCmprsIntervals::on_btnDiscardChanges_clicked()
{
    // восстанавливаем исходное состояние массива границ
    m_SetCurrPointsToSome (m_PointsOriginal);

    // переотрисовываем текущее состояние
    m_ShowCurrentState ();
}

/// Редактирование верхней границы выбранного интервала
void DialogProcessCmprsIntervals::on_btnEdit_clicked()
{
    // если текущий массив интервалов пуст, то
    // действие не выполняется
    if (m_Points.count() <= 0)
    {
//      QErrorMessage errorMessage;
//      errorMessage.showMessage("Отсутствуют интервалы для редактирования!");
//      errorMessage.exec();

        QMessageBox msgBox(QMessageBox::Warning,
                           QString::fromUtf8("Отсутствуют интервалы для редактирования!"),
                           QString::fromUtf8("Сначала следует создать интервал"),
                           0, this);
        msgBox.exec ();

        return;
    }

    // если никакой интервал в таблице не выбран, то
    // выводится соответствкющее предупреждение
    if (ui->tblObjects->selectionModel()->selectedRows().count() <= 0)
    {
//      QErrorMessage errorMessage;
//      errorMessage.showMessage("Выберите редактируемый интервал");
//      errorMessage.exec();

        QMessageBox msgBox(QMessageBox::Warning,
                           QString::fromUtf8("Ни один интервал не выбран"),
                           QString::fromUtf8("Выберите редактируемый интервал"),
                           0, this);

        msgBox.exec ();

        return;
    }

    // получаем номер выбранного интервала (номер выделенной строки)
    int sel_row = ui->tblObjects->selectionModel()->selectedRows().first().row();
    if (sel_row <  0               ) sel_row = 0;
    if (sel_row >= m_Points.count()) sel_row = m_Points.count() - 1;

    {
        // для выбранного интервала выводится диалог выбора нижней
        // границы
        bool ok;
        double cur_val = m_Points.at (sel_row);
        double new_val = QInputDialog::getDouble(this,
                                  QString::fromUtf8("Введите верхнюю границу"),
                                  QString::fromUtf8("Значение (кПа):"),
                                  cur_val, -10000, 10000, 3, &ok);
        // если введено новое значение, то запоминаем его
        if (ok)
        {
            QList <double> tmp_points = m_Points;
            tmp_points[sel_row] = new_val;
            m_SetCurrPointsToSome (tmp_points);

            // и переотрисовываем текущее состояние
            m_ShowCurrentState ();
        }
    }

    return;
}

/// Добавление нового интервала
void DialogProcessCmprsIntervals::on_btnAdd_clicked()
{
    bool ok;
    double new_val = QInputDialog::getDouble(this,
                              QString::fromUtf8("Введите верхнюю границу нового интервала"),
                              QString::fromUtf8("Значение (кПа):"),
                              0.0, -10000, 10000, 3, &ok);
    // если введено новое значение, то запоминаем его
    if (ok)
    {
        QList <double> tmp_points = m_Points;
        tmp_points.append (new_val);
        m_SetCurrPointsToSome (tmp_points);
    }
    // и переотрисовываем текущее состояние
    m_ShowCurrentState ();
}

/// Удаление выбранного интервала
void DialogProcessCmprsIntervals::on_btnDel_clicked()
{
    // если текущий массив интервалов пуст, то
    // действие не выполняется
    if (m_Points.count() <= 0)
    {
        QMessageBox msgBox(QMessageBox::Warning,
                           QString::fromUtf8("Отсутствуют интервалы для удаления!"),
                           QString::fromUtf8("Не создано ни одного интервала"),
                           0, this);
        msgBox.exec ();

        return;
    }

    // если никакой интервал в таблице не выбран, то
    // выводится соответствкющее предупреждение
    if (ui->tblObjects->selectionModel()->selectedRows().count() <= 0)
    {
        QMessageBox msgBox(QMessageBox::Warning,
                           QString::fromUtf8("Ни один интервал не выбран"),
                           QString::fromUtf8("Выберите удаляемый интервал"),
                           0, this);

        msgBox.exec ();

        return;
    }

    // получаем номер выбранного интервала (номер выделенной строки)
    int sel_row = ui->tblObjects->selectionModel()->selectedRows().first().row();
    if (sel_row <  0               ) sel_row = 0;
    if (sel_row >= m_Points.count()) sel_row = m_Points.count() - 1;

    // собственно удаление путём формирования массива,
    // не содержащего удалённого интервала
    QList <double> tmp_points;
    tmp_points.clear ();
    for (int i=0; i<m_Points.count(); i++)
    {
        if (i != sel_row) tmp_points.append (m_Points.at(i));
    }
    m_SetCurrPointsToSome (tmp_points);

    // переотрисовываем текущее состояние
    m_ShowCurrentState ();
}
