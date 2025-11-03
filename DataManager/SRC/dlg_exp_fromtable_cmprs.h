#ifndef DLG_EXP_FROMTABLE_CMPRS_H
#define DLG_EXP_FROMTABLE_CMPRS_H

#include <QDialog>
#include <QKeyEvent>
#include "experiment_data.h"
#include <QLabel>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>

/*------------------------------------------------------------------*/
//#define UNKNOWN_PARAM_NAME "НЕИЗВЕСТН."
/*------------------------------------------------------------------*/
class TExperimentParamNames
{
  private:


  public:

    TExperimentParamNames () {}
   ~TExperimentParamNames () {}

    enum TParamID
    {
        parNO_USE             = -1,

        parTIME_SEC           =  1,
        parTIME_MIN           =  2,
        parSTEP_NO            =  3,
        parSAMPLE_HEIGHT_MM   =  4,
        parSAMPLE_DIAMETER_MM =  5,
        parDELTA_H_MM         =  6,
        parEPSYLON_D_E        =  7,
        parEPSYLON_PERCENT    =  8,
        parSIGMA_KPA          =  9,
        parSIGMA_MPA          = 10,

        parUNKNOWN = -1000,
        parStub = 0
    };

    typedef struct TData
    {
        TParamID ParamID;
        QString  Name;
        QString  ShortName;
        double   SomeParam1;
        double   SomeParam2;
    }
    TData;

    QList <TData> Data;

    const QString UNKNOWN_PARAM_NAME       = "НЕИЗВЕСТНЫЙ";
    const QString UNKNOWN_PARAM_SHORT_NAME = "Неизв.";

//  static void Init ()
    void Init ()
    {
        Data.clear ();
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

        d.ParamID = parUNKNOWN           ;    d.ShortName = UNKNOWN_PARAM_SHORT_NAME; d.Name = UNKNOWN_PARAM_NAME          ;    d.SomeParam1 = 0.0; d.SomeParam2 = 0.0; Data.append (d);
    }

//  static QString Name (TParamID ParamID)
    QString Name (TParamID ParamID)
    {
        Init ();

        for (int i=0; i<Data.count(); i++)
        {
            if (Data[i].ParamID == ParamID) return Data[i].Name;
        }
        return UNKNOWN_PARAM_NAME;
    }

    QString ShortName (TParamID ParamID)
    {
        Init ();

        for (int i=0; i<Data.count(); i++)
        {
            if (Data[i].ParamID == ParamID) return Data[i].ShortName;
        }
        return UNKNOWN_PARAM_SHORT_NAME;
    }

//  static TParamID ID (QString Name)
    TParamID ID (QString Name)
    {
        Init ();

        for (int i=0; i<Data.count(); i++)
        {
            if (Data[i].Name == Name) return Data[i].ParamID;
        }
        return parUNKNOWN;
    }

    TParamID IDByShortName (QString Name)
    {
        Init ();

        for (int i=0; i<Data.count(); i++)
        {
            if (Data[i].ShortName == Name) return Data[i].ParamID;
        }
        return parUNKNOWN;
    }
}
//TExperimentParamNames;
;
/*------------------------------------------------------------------*/
namespace Ui {
class Dialog_ExpFromTable_Cmprs;
}

class Dialog_ExpFromTable_Cmprs : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_ExpFromTable_Cmprs(QWidget *parent = 0);
    ~Dialog_ExpFromTable_Cmprs();
    bool GetPointsList (QVector <DataPoint_OedometricCompression> &PointsList);

public slots:
  virtual void keyPressEvent (QKeyEvent * event);

protected:
    virtual void resizeEvent (QResizeEvent *);

private:
    Ui::Dialog_ExpFromTable_Cmprs *ui;
    void ClearTable ();
    void PasteFromBuffer ();

    QList <TExperimentParamNames::TParamID> HeadersType;
    void SetHeaderType (int ColNo, TExperimentParamNames::TParamID ParamID);
    TExperimentParamNames::TParamID GetHeaderType (int ColNo);

    QFrame *pFrameHint;
    QLabel *pLabelHint;

private slots:
    void SlotOnRowSelection ();
    void on_btnDelRows_clicked();
    void SlotColumnTypeSelect (int ColIdx);
    void SlotCenterTheHintText ();
};

/*------------------------------------------------------------------*/
/* Делегат, используемый для вставки ComboBox в 1-ой строке таблицы */
/*------------------------------------------------------------------*/
/* !!!ATT!!! this fragment based on code from link:                 */
/* https://ru.stackoverflow.com/questions/532204/qcombobox-%D0%B2-%D0%B7%D0%B0%D0%B3%D0%BE%D0%BB%D0%BE%D0%B2%D0%BA%D0%B5-qtablewidget/532429 */
/*------------------------------------------------------------------*/

/*
#include <QtWidgets/QStyledItemDelegate>

class ADelegate : public QStyledItemDelegate {

    Q_OBJECT

    public:
        //! Constructor.
        explicit ADelegate(QObject *parent = Q_NULLPTR)
            : QStyledItemDelegate(parent) {Choice = -1;}

        virtual void paint(QPainter *painter
            , const QStyleOptionViewItem &option
            , const QModelIndex &index) const;

        virtual QWidget *createEditor(QWidget *parent
            , const QStyleOptionViewItem &option
            , const QModelIndex &index) const;

        virtual void setModelData  (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const;
        virtual void setEditorData (QWidget *editor, const QModelIndex &index) const;

    int GetChoice () {return Choice;}

    private:

        int Choice;

//  private slots:

//      void SlotSetChoice ();
};
*/
#endif // DLG_EXP_FROMTABLE_CMPRS
