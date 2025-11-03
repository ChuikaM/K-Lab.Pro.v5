#ifndef WIDGETTREEVIEW_H
#define WIDGETTREEVIEW_H

#include <QWidget>

#include "probaselect.h"

namespace Ui {
class WidgetTreeView;
}

class WidgetTreeView : public QWidget
{
    Q_OBJECT

public:

    explicit WidgetTreeView (QWidget *pParent = 0);
    ~WidgetTreeView();

    void SetMainObject (ProbaSelect *pMainObject);
/*
    void SetDM      (TDataManager *argpDM);
    void SetButtons (TDataManager *argpDM);
*/
    void ConnectToButtons (WidgetTreeButtons *pButtons);

signals:
    SignalCurrentChanged ();
    SignalCurrChangedToObject    (const TDBTableRecordObject    &);
    SignalCurrChangedToSkvazhina (const TDBTableRecordSkvazhina &);
    SignalCurrChangedToProba     (const TDBTableRecordProba     &);
    SignalCurrChangedToObrazec   (const TDBTableRecordObrazec   &);

public slots:
    void SlotOnDataBaseStatusChanged ();

    void SlotElementView ();
    void SlotElementEdit ();
    void SlotElementDel  ();
    void SlotElementAdd  (bool AddChild = false);
    void SlotElementAddChild ();

    void SlotCurrentChanged ();
private:
    Ui::WidgetTreeView *ui;

    void SetCommonParams ();
    ProbaSelect *pMainObject;

    void ShowMsg (QString txt);
    void ShowWrn (QString txt);
    void ShowErr (QString txt);
};

#endif // WIDGETTREEVIEW_H
