#ifndef DLG_PROCESSCMPRS_INTERVALS_H
#define DLG_PROCESSCMPRS_INTERVALS_H

#include <QDialog>
#include <QList>

namespace Ui {
class DialogProcessCmprsIntervals;
}

class DialogProcessCmprsIntervals : public QDialog
{
    Q_OBJECT

public:
    explicit DialogProcessCmprsIntervals(QWidget *parent = nullptr);
    ~DialogProcessCmprsIntervals();

    /// Задать массив точек - границ конца интервалов
    /// По смыслу массив должен быть отсортирован по
    /// возрастанию, но если даже это не так, он будет
    /// отсортирован.
    void SetPoints (QList <double> a_Points);

    /// Получить результат - введённый пользователем/отредактированный
    /// массив границ конца интервалов
    void GetPoints (QList <double> &a_Points);

private slots:
    /// По нажатию Ok диалог закрывается с подготовленным результатом,
    /// который после закрытия можно будет получить с помощью
    /// функции GetPoints
    void on_btnOk_clicked();

    /// По нажатию Cancel диалог закрывается без подготовленного
    /// результата
    void on_btnCancel_clicked();

    /// По нажатию кнопки отмены изменений текущий массив интервалов
    /// возвращается к исходному состоянию
    void on_btnDiscardChanges_clicked();

    /// Редактирование верхней границы выбранного интервала
    void on_btnEdit_clicked();

    /// Добавление нового интервала
    void on_btnAdd_clicked();

    /// Удаление выбранного интервала
    void on_btnDel_clicked();

private:
    Ui::DialogProcessCmprsIntervals *ui;

    /// Массив точек - границ конца интервалов
    QList <double> m_Points;
    /// Исходный заданный массив точек - границ конца интервалов
    /// (неизменяемая копия, чтобы к ней можно было вернуться по
    /// команде отмены изменений)
    QList <double> m_PointsOriginal;

    /// Вспомогательная функция:
    /// Подготовка (первоначальная инициализация) таблицы,
    /// в которой отображаются текущие интервалы
    void m_TablePrepare ();

    /// Вспомогательная функция:
    /// Приравнивание текущего массива точек
    /// к какому либо заданному массиву
    /// При этом проводятся необходимые проверки
    /// и образования (сортировка, устранение нуля)
    void m_SetCurrPointsToSome (QList <double> a_SomePoints);

    /// Отображение текущего состояния -
    /// показ в таблице границ имеющихся
    /// на данный момент интервалов
    void m_ShowCurrentState ();
};

#endif // DLG_PROCESSCMPRS_INTERVALS_H
