#include "dlg_treeelementselect.h"
//#include "ui_dialogtreeelementselect.h"
#include "ui_dlg_treeelementselect.h"

#include <QTreeView>

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogTreeElementSelect :: DialogTreeElementSelect (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogTreeElementSelect)
{
    ui->setupUi(this);

    // элемент управления данными
    pDM = 0;

    ModelIndexObject    = QModelIndex ();
    ModelIndexSkvazhina = QModelIndex ();
    ModelIndexProba     = QModelIndex ();
    ModelIndexObrazec   = QModelIndex ();

    pWidgetFilter  = 0;
    pWidgetView    = 0;
    pWidgetButtons = 0;

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogTreeElementSelect :: ~DialogTreeElementSelect ()
{
    delete ui;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogTreeElementSelect :: SetDataManager (TDataManager *argpDM)
{
    pDM = argpDM;
    if (!pDM) return;

    if (pWidgetFilter  != 0) delete pWidgetFilter ;
    if (pWidgetView    != 0) delete pWidgetView   ;
    if (pWidgetButtons != 0) delete pWidgetButtons;

    pWidgetFilter  = 0;
    pWidgetView    = 0;
    pWidgetButtons = 0;

    pWidgetFilter  = pDM->MakeWidgetTreeFilter (this);
    ui->verticalLayout->addWidget (pWidgetFilter );
    pWidgetView    = pDM->MakeWidgetTreeView (this);
    ui->verticalLayout->addWidget (pWidgetView   );
    pWidgetButtons = pDM->MakeWidgetTreeButtons (this, pWidgetView);
    ui->verticalLayout->addWidget (pWidgetButtons);
    pDM->WidgetTreeButtonsSetHorizontal (pWidgetButtons);
    pDM->WidgetTreeButtonsSetType01     (pWidgetButtons);

    pDM->WidgetsSendRepaintSignal ();

    TDBSignals *p_signals = pDM->GetDBSignals ();
    QObject :: connect (p_signals, SIGNAL(SignalItemSelected()), this, SLOT(SlotSelectChanged()));
    QObject :: connect (p_signals, SIGNAL(SignalItemSelectedObject   (const TDBTableRecordObject    &)), this, SLOT(SlotOnObjectSelect   (const TDBTableRecordObject    &)));
    QObject :: connect (p_signals, SIGNAL(SignalItemSelectedSkvazhina(const TDBTableRecordSkvazhina &)), this, SLOT(SlotOnSkvazhinaSelect(const TDBTableRecordSkvazhina &)));
    QObject :: connect (p_signals, SIGNAL(SignalItemSelectedProba    (const TDBTableRecordProba     &)), this, SLOT(SlotOnProbaSelect    (const TDBTableRecordProba     &)));
    QObject :: connect (p_signals, SIGNAL(SignalItemSelectedObrazec  (const TDBTableRecordObrazec   &)), this, SLOT(SlotOnObrazecSelect  (const TDBTableRecordObrazec   &)));
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogTreeElementSelect :: SetModeObject    ()
{
    ui->lblMainTitle->setText ("Выбор объекта");
    WantedNodeType = trndtypeOBJECT;
}
void DialogTreeElementSelect :: SetModeSkvazhina ()
{
    ui->lblMainTitle->setText ("Выбор скважины");
    WantedNodeType = trndtypeSKVAZHINA;
}
void DialogTreeElementSelect :: SetModeProba     ()
{
    ui->lblMainTitle->setText ("Выбор пробы");
    WantedNodeType = trndtypePROBA;
}
void DialogTreeElementSelect :: SetModeObrazec   ()
{
    ui->lblMainTitle->setText ("Выбор образца (эксперимента)");
    WantedNodeType = trndtypeOBRAZEC;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogTreeElementSelect :: SlotSelectChanged ()
{
/*
    QPushButton *ok_button = ui->buttonBox->button (QDialogButtonBox::Ok);
    if (ok_button) ok_button->setEnabled (false);
*/
    FillSelectedIndexes ();

    ui->btnOk->setEnabled (false);
    return;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogTreeElementSelect :: SlotOnObjectSelect    (const TDBTableRecordObject    &object)
{
    if (WantedNodeType != trndtypeOBJECT) return;
//  ui->lblProbaName->setText (object.NAME);
    FillSelectedIndexes ();

    Q_UNUSED (object)

    ui->btnOk->setEnabled (true );
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogTreeElementSelect :: SlotOnSkvazhinaSelect (const TDBTableRecordSkvazhina &skvazhina)
{
    if (WantedNodeType != trndtypeSKVAZHINA) return;
//  ui->lblProbaName->setText (skvazhina.NAME);
    FillSelectedIndexes ();

    Q_UNUSED (skvazhina)

    ui->btnOk->setEnabled (true );
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogTreeElementSelect :: SlotOnProbaSelect (const TDBTableRecordProba &proba)
{
    if (WantedNodeType == trndtypePROBA)      ;
    else                                return;

//  ui->lblProbaName->setText (proba.PROBA_NAME);
    FillSelectedIndexes ();

    Q_UNUSED (proba)

    ui->btnOk->setEnabled (true );
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogTreeElementSelect :: SlotOnObrazecSelect   (const TDBTableRecordObrazec    &obrazec)
{
    if (WantedNodeType != trndtypeOBRAZEC) return;
//  ui->lblProbaName->setText (obrazec.DESCRIPTION);
    FillSelectedIndexes ();

    Q_UNUSED (obrazec)

    ui->btnOk->setEnabled (true );
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogTreeElementSelect::on_btnOk_clicked()
{
    accept ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
QModelIndex DialogTreeElementSelect :: GetSelectedIndex ()
{
    return pDM->TreeViewSelectedElementIndex (pWidgetView);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogTreeElementSelect :: FillSelectedIndexes ()
{
    QAbstractItemModel    *p_mod_main ; // основная модель древовидной структуры
    TDataBaseTreeNodeType item_type;
    QModelIndex idx_main ; // индекс выделенного элемента в основной модели

    p_mod_main  = pDM->GetpTreeModel      ();
    idx_main  = GetSelectedIndex ();
    item_type = (TDataBaseTreeNodeType) p_mod_main->data (idx_main, trrltypeTYPE).toInt ();

    if (item_type == trndtypeOBJECT)
    {
        ModelIndexObject    = idx_main;
        ModelIndexSkvazhina = QModelIndex ();
        ModelIndexProba     = QModelIndex ();
        ModelIndexObrazec   = QModelIndex ();
    }
    else if (item_type == trndtypeSKVAZHINA)
    {
        ModelIndexObject    = idx_main.parent ();
        ModelIndexSkvazhina = idx_main;
        ModelIndexProba     = QModelIndex ();
        ModelIndexObrazec   = QModelIndex ();
    }
    else if (item_type == trndtypePROBA)
    {
        ModelIndexObject    = idx_main.parent ().parent ();
        ModelIndexSkvazhina = idx_main.parent ();
        ModelIndexProba     = idx_main;
        ModelIndexObrazec   = QModelIndex ();
    }
    else if (item_type == trndtypeOBRAZEC)
    {
        ModelIndexObject    = idx_main.parent ().parent ().parent ();
        ModelIndexSkvazhina = idx_main.parent ().parent ();
        ModelIndexProba     = idx_main.parent ();
        ModelIndexObrazec   = idx_main;
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

void DialogTreeElementSelect::on_btnCancel_clicked()
{
    reject ();
}
