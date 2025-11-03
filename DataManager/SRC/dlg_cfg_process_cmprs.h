#ifndef DLG_CFG_PROCESS_CMPRS_H
#define DLG_CFG_PROCESS_CMPRS_H

#include <QDialog>

namespace Ui {
class TDialogCfgProcessCmprs;
}

class TDialogCfgProcessCmprs : public QDialog
{
    Q_OBJECT

public:
    explicit TDialogCfgProcessCmprs(QWidget *parent = 0);
    ~TDialogCfgProcessCmprs();

    void    SetParamValue_ApproxType  (QString aVal) {ParamValue_ApproxType = aVal; Redraw ();}
    QString ReadParamValue_ApproxType () {return ParamValue_ApproxType;}

private:
    Ui::TDialogCfgProcessCmprs *ui;

    /// \brief Redraw - отрисовывает текущее состояние настроек
    void Redraw ();

    /// \brief ApplyChoices - преобразует состояние элементов редактирования в значения настроек
    /// (операция, обратная методу Redraw ())
    void ApplyChoices ();

    /// \brief GetDefaults - считывание значений по умолчанию для тех
    /// параметров, которые хранятся в настройках программы
    void GetDefaults ();

    /// \brief SaveDefaults - сохранение значений по умолчанию для тех
    /// параметров, которые хранятся в настройках программы
    void SaveDefaults ();

    QString ParamValue_ApproxType;

private slots:
    void SaveAndExit ();
    void        Exit ();
};

#endif // DLG_CFG_PROCESS_CMPRS_H
