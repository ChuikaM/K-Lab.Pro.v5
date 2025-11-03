#ifndef WIDGETTREEVIEW_H
#define WIDGETTREEVIEW_H

#include <QWidget>
#include <QmodelIndex>

//#include "probaselect.h"
#include "datamanager.h"
#include "widgettreebuttons.h"

class InLineButtons;
class CChoicePathDelegate;
class InLineSignals;

namespace Ui {
class WidgetTreeView;
}

/*------------------------------------------------------------------*/
/* class WidgetTreeView                                             */
/*------------------------------------------------------------------*/
class WidgetTreeView : public QWidget
{
    Q_OBJECT

public:

    explicit WidgetTreeView (QWidget *pParent = 0);
    ~WidgetTreeView();

//  void SetMainObject (ProbaSelect  *pMainObject);
    void SetMainObject (TDataManager *pMainObject);
/*
    void SetDM      (TDataManager *argpDM);
    void SetButtons (TDataManager *argpDM);
*/
    void ConnectToButtons (WidgetTreeButtons *pButtons);

    QModelIndex SelectedElementIndex ();
    void        SelectElementByIndex (QModelIndex TreeModel);
    void        SelectProbaByID      (int ProbaID);

signals:
    void SignalCurrentChanged ();
    void SignalCurrChangedToObject    (const TDBTableRecordObject    &);
    void SignalCurrChangedToSkvazhina (const TDBTableRecordSkvazhina &);
    void SignalCurrChangedToProba     (const TDBTableRecordProba     &);
    void SignalCurrChangedToObrazec   (const TDBTableRecordObrazec   &);

public slots:
    void SlotOnDataBaseStatusChanged ();

    void SlotElementView ();
    void SlotElementEdit ();
    void SlotElementDel  ();
    void SlotElementAdd  (bool AddChild = false);
    void SlotElementAddChild ();

    void SlotObjectView    ();
    void SlotObjectEdit    ();
    void SlotObjectDel     ();
    void SlotObjectAdd     ();

    void SlotSkvazhinaView ();
    void SlotSkvazhinaEdit ();
    void SlotSkvazhinaDel  ();
    void SlotSkvazhinaAdd  ();

    void SlotProbaView     ();
    void SlotProbaEdit     ();
    void SlotProbaDel      ();
    void SlotProbaAdd      ();

    void SlotObrazecView   ();
    void SlotObrazecEdit   ();
    void SlotObrazecDel    ();
    void SlotObrazecAdd    ();

    void TreeViewUpdate ();


    void SlotCurrentChanged ();
private:
    Ui::WidgetTreeView *ui;

    void SetCommonParams ();
//  ProbaSelect  *pMainObject;
    TDataManager *pMainObject;

    bool GetIdxMainAndType (QModelIndex &IdxMain, TDataBaseTreeNodeType &Type);
/*
    void ShowMsg (QString txt);
    void ShowWrn (QString txt);
    void ShowErr (QString txt);
*/
};


/*==================================================================*/
/* классы - делегаты и их вспомогательные классы                    */
/*==================================================================*/


/*------------------------------------------------------------------*/
#include <QLabel>
#include <QLineedit>
#include <QToolButton>
#include <QHBoxLayout>
#include <QItemDelegate>
#include <QStyleOptionViewItem>
/*
class TmpLineEdit : public QLineEdit
{
Q_OBJECT

public:
    explicit TmpLineEdit (const QModelIndex &index, QWidget *parent = 0);
   ~TmpLineEdit ()
    {
    }
    QString getChoice () {return fileName;}
protected:
    void resizeEvent(QResizeEvent *); // в этой функции делаем так чтобы текст не залезал под кнопку

private slots:
    void pressButton ( ); // здесь вызов диалога выбора файла/каталога

private:
    QToolButton *clearButton;
    QModelIndex indexSource;
    QString fileName;
};
*/
/*------------------------------------------------------------------*/
/* class InLineButtons                                              */
/*------------------------------------------------------------------*/
class InLineButtons : public QWidget
{
Q_OBJECT

public:
    explicit InLineButtons (const QModelIndex &index, QWidget *parent = 0);
   ~InLineButtons ();

    void SetLabelText (QString s);
protected:
//  void resizeEvent(QResizeEvent *); // в этой функции делаем так чтобы текст не залезал под кнопку

private slots:
    void pressButton ( ); // здесь вызов диалога выбора файла/каталога
    void SlotPressButtonAdd  ();
    void SlotPressButtonDel  ();
    void SlotPressButtonView ();
    void SlotPressButtonEdit ();

    void SlotPressButtonObjectAdd  ();
    void SlotPressButtonObjectDel  ();
    void SlotPressButtonObjectView ();
    void SlotPressButtonObjectEdit ();

    void SlotPressButtonSkvazhinaAdd  ();
    void SlotPressButtonSkvazhinaDel  ();
    void SlotPressButtonSkvazhinaView ();
    void SlotPressButtonSkvazhinaEdit ();

    void SlotPressButtonProbaAdd  ();
    void SlotPressButtonProbaDel  ();
    void SlotPressButtonProbaView ();
    void SlotPressButtonProbaEdit ();

    void SlotPressButtonObrazecAdd  ();
    void SlotPressButtonObrazecDel  ();
    void SlotPressButtonObrazecView ();
    void SlotPressButtonObrazecEdit ();

    void SlotPressButtonExperimentDataAdd  ();
    void SlotPressButtonExperimentDataDel  ();
    void SlotPressButtonExperimentDataView ();
    void SlotPressButtonExperimentDataEdit ();
private:
    QModelIndex indexSource;

    QLabel      *pLabel;
    QToolButton *pViewButton;
    QToolButton *pEditButton;
    QToolButton *pAddButton ;
    QToolButton *pDelButton ;
    QHBoxLayout *pLayout;

    // элементы для строки - объекта
    QToolButton *pButtonL1AddSkvazhina;

    QToolButton *pButtonL1AddObject    ;
    QToolButton *pButtonL1DelObject    ;
    QToolButton *pButtonL1EditObject   ;
    QToolButton *pButtonL1ViewObject   ;

    // элементы для строки - скважины
    QToolButton *pButtonL2AddProba     ;

    QToolButton *pButtonL2AddSkvazhina ;
    QToolButton *pButtonL2DelSkvazhina ;
    QToolButton *pButtonL2EditSkvazhina;
    QToolButton *pButtonL2VieSkvazhina ;

    // элементы для строки - пробы
    QToolButton *pButtonL3AddObrazec   ;
    QToolButton *pButtonL3AddExperiment;
    QToolButton *pButtonL3AddObrab     ;

    QToolButton *pButtonL3AddProba     ;
    QToolButton *pButtonL3DelProba     ;
    QToolButton *pButtonL3EditProba    ;
    QToolButton *pButtonL3VieProba     ;
};

/*------------------------------------------------------------------*/
// Виджет готов, теперь дело за делегатом:
/*------------------------------------------------------------------*/
class CChoicePathDelegate : public QItemDelegate
{
public:
    CChoicePathDelegate (QObject *parent = 0);

    QWidget *createEditor  (QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const; // создаем редактор делегата - это наш виджет
    void     setEditorData (QWidget *editor, const QModelIndex &index) const;                                     // устанавливаем данные в редакторе
    void     setModelData  (QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const;          // а здесь данные из редактора передаем уже в модель
//  void     updateEditorGeometry (QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const;
//  void     paint         (QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
private:
//  ViewButton *pViewButton;
//  QLabel     *pLabel     ;
};
/*------------------------------------------------------------------*/
class TInLineSignals : public QObject
{
Q_OBJECT

public:
    explicit TInLineSignals () : QObject () {}
   ~TInLineSignals () {}

    void EmitSignalAddRecord  () {emit SignalAddRecord  ();}
    void EmitSignalDelRecord  () {emit SignalDelRecord  ();}
    void EmitSignalViewRecord () {emit SignalViewRecord ();}
    void EmitSignalEditRecord () {emit SignalEditRecord ();}

    void EmitSignalObjectAdd     () {emit SignalObjectAdd     ();}
    void EmitSignalObjectDel     () {emit SignalObjectDel     ();}
    void EmitSignalObjectView    () {emit SignalObjectView    ();}
    void EmitSignalObjectEdit    () {emit SignalObjectEdit    ();}

    void EmitSignalSkvazhinaAdd  () {emit SignalSkvazhinaAdd  ();}
    void EmitSignalSkvazhinaDel  () {emit SignalSkvazhinaDel  ();}
    void EmitSignalSkvazhinaView () {emit SignalSkvazhinaView ();}
    void EmitSignalSkvazhinaEdit () {emit SignalSkvazhinaEdit ();}

    void EmitSignalProbaAdd      () {emit SignalProbaAdd      ();}
    void EmitSignalProbaDel      () {emit SignalProbaDel      ();}
    void EmitSignalProbaView     () {emit SignalProbaView     ();}
    void EmitSignalProbaEdit     () {emit SignalProbaEdit     ();}

    void EmitSignalObrazecAdd    () {emit SignalObrazecAdd    ();}
    void EmitSignalObrazecDel    () {emit SignalObrazecDel    ();}
    void EmitSignalObrazecView   () {emit SignalObrazecView   ();}
    void EmitSignalObrazecEdit   () {emit SignalObrazecEdit   ();}

signals:

    void SignalAddRecord  ();
    void SignalDelRecord  ();
    void SignalViewRecord ();
    void SignalEditRecord ();

    void SignalObjectAdd     ();
    void SignalObjectDel     ();
    void SignalObjectView    ();
    void SignalObjectEdit    ();

    void SignalSkvazhinaAdd  ();
    void SignalSkvazhinaDel  ();
    void SignalSkvazhinaView ();
    void SignalSkvazhinaEdit ();

    void SignalProbaAdd      ();
    void SignalProbaDel      ();
    void SignalProbaView     ();
    void SignalProbaEdit     ();

    void SignalObrazecAdd    ();
    void SignalObrazecDel    ();
    void SignalObrazecView   ();
    void SignalObrazecEdit   ();
};


#endif // WIDGETTREEVIEW_H
