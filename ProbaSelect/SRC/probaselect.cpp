#include "probaselect.h"
#include "widgettreeview.h"
#include "widgettreebuttons.h"
#include "widgettreefilter.h"


/*==================================================================*/
/*               служебные и вспомогательные методы                 */
/*==================================================================*/

/*------------------------------------------------------------------*/
/* constructor                                                      */
/*------------------------------------------------------------------*/
ProbaSelect :: ProbaSelect ()
{
    // формирование сигналов элемента Signals по появлению сигналов менеджера данных
/*
    QObject :: connect (&DM, SIGNAL(SignalDBOpened ()), &(this->Signals), SIGNAL(SignalDBOpened ()));
    QObject :: connect (&DM, SIGNAL(SignalDBClosed ()), &(this->Signals), SIGNAL(SignalDBClosed ()));
*/
    QObject :: connect (&DM, SIGNAL(SignalDataOpened ()), &(this->Signals), SIGNAL(SignalDataOpened ()));
    QObject :: connect (&DM, SIGNAL(SignalDataClosed ()), &(this->Signals), SIGNAL(SignalDataClosed ()));

    QObject :: connect (&DM, SIGNAL(SignalAddedRecObject      ()), &(this->Signals), SIGNAL(SignalAddedRecObject      ()));
    QObject :: connect (&DM, SIGNAL(SignalAddedRecSkvazhina   ()), &(this->Signals), SIGNAL(SignalAddedRecSkvazhina   ()));
    QObject :: connect (&DM, SIGNAL(SignalAddedRecProba       ()), &(this->Signals), SIGNAL(SignalAddedRecProba       ()));
    QObject :: connect (&DM, SIGNAL(SignalAddedRecObrazec     ()), &(this->Signals), SIGNAL(SignalAddedRecObrazec     ()));

    QObject :: connect (&DM, SIGNAL(SignalDeletedRecObject    ()), &(this->Signals), SIGNAL(SignalDeletedRecObject    ()));
    QObject :: connect (&DM, SIGNAL(SignalDeletedRecSkvazhini ()), &(this->Signals), SIGNAL(SignalDeletedRecSkvazhini ()));
    QObject :: connect (&DM, SIGNAL(SignalDeletedRecProba     ()), &(this->Signals), SIGNAL(SignalDeletedRecProba     ()));
    QObject :: connect (&DM, SIGNAL(SignalDeletedRecObrazec   ()), &(this->Signals), SIGNAL(SignalDeletedRecObrazec   ()));

    QObject :: connect (&DM, SIGNAL(SignalUpdatedRecObject    ()), &(this->Signals), SIGNAL(SignalUpdatedRecObject    ()));
    QObject :: connect (&DM, SIGNAL(SignalUpdatedRecSkvazhini ()), &(this->Signals), SIGNAL(SignalUpdatedRecSkvazhini ()));
    QObject :: connect (&DM, SIGNAL(SignalUpdatedRecProba     ()), &(this->Signals), SIGNAL(SignalUpdatedRecProba     ()));
    QObject :: connect (&DM, SIGNAL(SignalUpdatedRecObrazec   ()), &(this->Signals), SIGNAL(SignalUpdatedRecObrazec   ()));

    QObject :: connect (&DM, SIGNAL(SignalReadedRecObject     ()), &(this->Signals), SIGNAL(SignalReadedRecObject     ()));
    QObject :: connect (&DM, SIGNAL(SignalReadedRecSkvazhini  ()), &(this->Signals), SIGNAL(SignalReadedRecSkvazhini  ()));
    QObject :: connect (&DM, SIGNAL(SignalReadedRecProba      ()), &(this->Signals), SIGNAL(SignalReadedRecProba      ()));
    QObject :: connect (&DM, SIGNAL(SignalReadedRecObrazec    ()), &(this->Signals), SIGNAL(SignalReadedRecObrazec    ()));
/*
    QObject :: connect (&DM, SIGNAL(SignalTreeModelOpened ()), &(this->Signals), SIGNAL(SignalTreeModelOpened ()));
    QObject :: connect (&DM, SIGNAL(SignalTreeModelClosed ()), &(this->Signals), SIGNAL(SignalTreeModelClosed ()));
*/
    QObject :: connect (&DM, SIGNAL(SignalDataChangedObject    ()), &(this->Signals), SIGNAL(SignalDataChangedObject    ()));
    QObject :: connect (&DM, SIGNAL(SignalDataChangedSkvazhini ()), &(this->Signals), SIGNAL(SignalDataChangedSkvazhini ()));
    QObject :: connect (&DM, SIGNAL(SignalDataChangedProba     ()), &(this->Signals), SIGNAL(SignalDataChangedProba     ()));
    QObject :: connect (&DM, SIGNAL(SignalDataChangedObrazec   ()), &(this->Signals), SIGNAL(SignalDataChangedObrazec   ()));

//  pParent = argpParent;
/*
    pWidgetTreeView = new WidgetTreeView (pParent);
    pWidgetTreeView->SetDM (&DM);
*/
//  pWidgetTreeView = 0;
}

/*------------------------------------------------------------------*/
/* destructor                                                       */
/*------------------------------------------------------------------*/
ProbaSelect :: ~ProbaSelect ()
{
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* About - Get text message about this plugin                       */
/*------------------------------------------------------------------*/
QString ProbaSelect :: About ()
{
    QString about = QString ("ProbaSelect plugin\n");
    about = about + QString ("Version ") +
                    QString::number(PLUGIN_VERSION_NO) +
                    "." +
                    QString::number(PLUGIN_SUBVERSION_NO) +
                    QString (", build ") +
                    QString (__DATE__)   +
                    QString (" ")        +
                    QString (__TIME__)   ;
    return about;
}
/*------------------------------------------------------------------*/
/*
QWidget * ProbaSelect :: MakeTestWidget (QWidget *pParent)
{
    if (pWidgetTreeView != 0) delete pWidgetTreeView;
    pWidgetTreeView = 0;

    pWidgetTreeView = new WidgetTreeView (pParent);
    pWidgetTreeView->SetDM (&DM);
    return pWidgetTreeView;
}
*/

/*------------------------------------------------------------------*/
QWidget * ProbaSelect :: MakeWidgetTreeView    (QWidget *pParent)
{
/*
    if (pWidgetTreeView != 0) delete pWidgetTreeView;
    pWidgetTreeView = 0;

    pWidgetTreeView = new WidgetTreeView (pParent);
    pWidgetTreeView->SetMainObject (this);
    return pWidgetTreeView;
*/
    WidgetTreeView    *p_widget_tree_view = new WidgetTreeView (pParent);
    p_widget_tree_view->SetMainObject (this);

    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrentChanged ()), &Signals, SIGNAL (SignalItemSelected ()));

    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrChangedToObject    (const TDBTableRecordObject    &)), &Signals, SIGNAL (SignalItemSelectedObject    (const TDBTableRecordObject    &)));
    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrChangedToSkvazhina (const TDBTableRecordSkvazhina &)), &Signals, SIGNAL (SignalItemSelectedSkvazhina (const TDBTableRecordSkvazhina &)));
    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrChangedToProba     (const TDBTableRecordProba     &)), &Signals, SIGNAL (SignalItemSelectedProba     (const TDBTableRecordProba     &)));
    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrChangedToObrazec   (const TDBTableRecordObrazec   &)), &Signals, SIGNAL (SignalItemSelectedObrazec   (const TDBTableRecordObrazec   &)));

    return p_widget_tree_view;
}
/*------------------------------------------------------------------*/
QWidget * ProbaSelect :: MakeWidgetTreeButtons (QWidget *pParent, QWidget *pTreeView)
{
/*
    if (pWidgetTreeButtons != 0) delete pWidgetTreeButtons;
    pWidgetTreeButtons = 0;

    pWidgetTreeButtons = new WidgetTreeButtons (pParent);
//  pWidgetTreeButtons->SetMainObject (this);
    return pWidgetTreeButtons;
*/
    WidgetTreeButtons *p_widget_tree_buttons = new WidgetTreeButtons (pParent);
    p_widget_tree_buttons->SetTreeView (pTreeView);
    return p_widget_tree_buttons;
}
/*------------------------------------------------------------------*/
QWidget * ProbaSelect :: MakeWidgetTreeFilter  (QWidget *pParent)
{
/*
    if (pWidgetTreeView != 0) delete pWidgetTreeView;
    pWidgetTreeView = 0;

    pWidgetTreeView = new WidgetTreeView (pParent);
    pWidgetTreeView->SetDM (&DM);
    return pWidgetTreeView;
*/
    WidgetTreeFilter    *p_widget_tree_filter = new WidgetTreeFilter (pParent);
    p_widget_tree_filter->SetMainObject (this);
    return p_widget_tree_filter;
}
/*------------------------------------------------------------------*/
void ProbaSelect :: WidgetTreeButtonsSetVertical   (QWidget *pTreeButtons)
{
    WidgetTreeButtons *p_tree_buttons;
    p_tree_buttons = (WidgetTreeButtons *) pTreeButtons;
    p_tree_buttons->SetVertical ();
}
void ProbaSelect :: WidgetTreeButtonsSetHorizontal (QWidget *pTreeButtons)
{
    WidgetTreeButtons *p_tree_buttons;
    p_tree_buttons = (WidgetTreeButtons *) pTreeButtons;
    p_tree_buttons->SetHorizontal ();
}
void ProbaSelect :: WidgetTreeButtonsSetType01     (QWidget *pTreeButtons)
{
    WidgetTreeButtons *p_tree_buttons;
    p_tree_buttons = (WidgetTreeButtons *) pTreeButtons;
    p_tree_buttons->SetButtonsWithText ();
}
void ProbaSelect :: WidgetTreeButtonsSetType02     (QWidget *pTreeButtons)
{
    WidgetTreeButtons *p_tree_buttons;
    p_tree_buttons = (WidgetTreeButtons *) pTreeButtons;
    p_tree_buttons->SetButtonsWithoutText ();
}
void ProbaSelect :: WidgetsSendRepaintSignal ()
{
    DM.SendDataChangedSignal ();
}

/*------------------------------------------------------------------*/
