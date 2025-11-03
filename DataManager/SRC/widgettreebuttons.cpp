#include "widgettreebuttons.h"
#include "ui_widgettreebuttons.h"

#include "datamanager.h"
#include "widgettreeview.h"

WidgetTreeButtons::WidgetTreeButtons(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WidgetTreeButtons)
{
    ui->setupUi(this);

    Vertical = false;
    ButtonsWithText = true;
    ShowSelectedButtonGroup ();

    QObject :: connect (ui->btnAddH1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonAdd()));
    QObject :: connect (ui->btnAddH2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonAdd()));
    QObject :: connect (ui->btnAddV1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonAdd()));
    QObject :: connect (ui->btnAddV2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonAdd()));

    QObject :: connect (ui->btnDelH1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonDel()));
    QObject :: connect (ui->btnDelH2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonDel()));
    QObject :: connect (ui->btnDelV1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonDel()));
    QObject :: connect (ui->btnDelV2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonDel()));

    QObject :: connect (ui->btnEditH1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonEdit()));
    QObject :: connect (ui->btnEditH2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonEdit()));
    QObject :: connect (ui->btnEditV1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonEdit()));
    QObject :: connect (ui->btnEditV2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonEdit()));

    QObject :: connect (ui->btnViewH1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonView()));
    QObject :: connect (ui->btnViewH2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonView()));
    QObject :: connect (ui->btnViewV1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonView()));
    QObject :: connect (ui->btnViewV2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonView()));

    QObject :: connect (ui->btnAddSubH1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonAddChild()));
    QObject :: connect (ui->btnAddSubH2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonAddChild()));
    QObject :: connect (ui->btnAddSubV1, SIGNAL(clicked()), this, SLOT(SlotClickedButtonAddChild()));
    QObject :: connect (ui->btnAddSubV2, SIGNAL(clicked()), this, SLOT(SlotClickedButtonAddChild()));
}

WidgetTreeButtons::~WidgetTreeButtons()
{
    delete ui;
}

void WidgetTreeButtons :: SetTreeView (QWidget *pTreeView)
{
    WidgetTreeView *p_tree_view;
    p_tree_view = (WidgetTreeView *) pTreeView;
    p_tree_view->ConnectToButtons (this);
}

void WidgetTreeButtons :: SetVertical ()
{
    Vertical = true;
    ShowSelectedButtonGroup ();
}
void WidgetTreeButtons :: SetHorizontal ()
{
    Vertical = false;
    ShowSelectedButtonGroup ();
}
void WidgetTreeButtons :: SetButtonsWithText ()
{
    ButtonsWithText = true;
    ShowSelectedButtonGroup ();
}
void WidgetTreeButtons :: SetButtonsWithoutText ()
{
    ButtonsWithText = false;
    ShowSelectedButtonGroup ();
}
void WidgetTreeButtons :: ShowSelectedButtonGroup ()
{
    ui->wgtHorizontal1->setVisible (false);
    ui->wgtHorizontal2->setVisible (false);
    ui->wgtVertical1  ->setVisible (false);
    ui->wgtVertical2  ->setVisible (false);

    if (Vertical)
    {
        if (ButtonsWithText) ui->wgtVertical1->setVisible (true);
        else                 ui->wgtVertical2->setVisible (true);
    }
    else
    {
        if (ButtonsWithText) ui->wgtHorizontal1->setVisible (true);
        else                 ui->wgtHorizontal2->setVisible (true);
    }
    return;
}
void WidgetTreeButtons :: SlotClickedButtonAdd      () {emit ClickedButtonAdd     ();}
void WidgetTreeButtons :: SlotClickedButtonEdit     () {emit ClickedButtonEdit    ();}
void WidgetTreeButtons :: SlotClickedButtonDel      () {emit ClickedButtonDel     ();}
void WidgetTreeButtons :: SlotClickedButtonView     () {emit ClickedButtonView    ();}
void WidgetTreeButtons :: SlotClickedButtonAddChild () {emit ClickedButtonAddChild();}
