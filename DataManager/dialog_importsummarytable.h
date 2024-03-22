#ifndef DIALOG_IMPORTSUMMARYTABLE_H
#define DIALOG_IMPORTSUMMARYTABLE_H

#include <QDialog>
#include <QDebug>
#include <QFrame>
#include <QLabel>
#include <QEvent>
#include <QClipboard>
#include <QItemDelegate>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QList>
#include <QPair>

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>

#define FNAME_CFG_IMP "cfg_imp.json"

namespace Ui {
class Dialog_importSummaryTable;
}

//-------------------------------------------------------------------------------------------------
class TParamNames
{
  private:
  public:
    TParamNames ();
   ~TParamNames ();

    enum TParamID
    {
        parNO_USE             = -1,
        parUNKNOWN            = -1000,

        parStub               =  0,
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
    };

    struct TData
    {
        TParamID ParamID;
        QString  Name;
        QString  ShortName;
        double   SomeParam1;
        double   SomeParam2;
    };

    QList <TData> Data;
    const QString UNKNOWN_PARAM_NAME       = "НЕИЗВЕСТНЫЙ";
    const QString UNKNOWN_PARAM_SHORT_NAME = "Неизв.";

    void Init();
    QString GetName (TParamID ParamID);
    QString GetShortName (TParamID ParamID);
    TParamID GetID (QString Name);
    TParamID GetIDByShortName (QString Name);
};

//------------------------------------------------------------------------------------------------
class Dialog_importSummaryTable : public QDialog
{
    Q_OBJECT
public:
    explicit Dialog_importSummaryTable(QWidget *parent = nullptr);
    ~Dialog_importSummaryTable();

    //static QString fname_config;

    struct { QList<QPair<int,QString>> name,type; QList<QPair<int,int>> idx2; } list_param;
    //QList<QPair<int,QString>> list_param_name,list_param_type;
    //QList<QPair<int,int>> list_param_index2;

    //QList< QPair<int, QString> > list_param;   //QList< QPair<int, QString> > list_param;// = { {0, "Param0"}, {1, "Param1"}}; // список инициализации
    //QList< QPair<int, QString> > list_param_type;

    bool GetResult(int &ncol,QVector<QString> &vector); //(QVector <DataPoint_OedometricCompression> &PointsList);

public slots:
    virtual void keyPressEvent (QKeyEvent *event);

protected:
    //virtual void resizeEvent (QResizeEvent *);

private slots:
    //void SlotOnRowSelection ();
    //void on_btnDelRows_clicked();
    //void SlotColumnTypeSelect (int ColIdx);
    //void SlotCenterTheHintText ();

    void on_pushButtonSave_clicked();

    void on_pushButtonLoad_clicked();

private:
    QList <TParamNames::TParamID> HeadersType;
    void PasteFromBuffer();
    void LoadSettings(QString fname=FNAME_CFG_IMP);
    void SaveSettings(QString fname=FNAME_CFG_IMP);

    //void ClearTable ();
    //void SetHeaderType (int ColNo, TParamNames::TParamID ParamID);
    //TParamNames::TParamID GetHeaderType (int ColNo);


    //QFrame *pFrameHint;
    //QLabel *pLabelHint;

    Ui::Dialog_importSummaryTable *ui;
};

class Delegate: public QItemDelegate
{
    Q_OBJECT
public:
    explicit Delegate(const QList< QPair <int, QString> > list,  QObject *parent = nullptr);

    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const;
    void setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const;
    void updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option, const QModelIndex& index) const;
private:
     QList< QPair<int, QString> > m_list;
};

//------------------------------------------------------------------------------------------------

#endif // DIALOG_IMPORTSUMMARYTABLE_H
