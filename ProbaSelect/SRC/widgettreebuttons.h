#ifndef WIDGETTREEBUTTONS_H
#define WIDGETTREEBUTTONS_H

#include <QWidget>

#include "dm.h"

namespace Ui {
class WidgetTreeButtons;
}

class WidgetTreeButtons : public QWidget
{
    Q_OBJECT

public:
    explicit WidgetTreeButtons(QWidget *parent = 0);
    ~WidgetTreeButtons();

    void SetTreeView (QWidget *pTreeView);

    void SetVertical ();
    void SetHorizontal ();
    void SetButtonsWithText ();
    void SetButtonsWithoutText ();
signals:
    ClickedButtonAdd      ();
    ClickedButtonEdit     ();
    ClickedButtonDel      ();
    ClickedButtonView     ();
    ClickedButtonAddChild ();

private slots:
    void SlotClickedButtonAdd      ();
    void SlotClickedButtonEdit     ();
    void SlotClickedButtonDel      ();
    void SlotClickedButtonView     ();
    void SlotClickedButtonAddChild ();
private:
    Ui::WidgetTreeButtons *ui;
    bool Vertical;
    bool ButtonsWithText;

    void ShowSelectedButtonGroup ();
};

#endif // WIDGETTREEBUTTONS_H
