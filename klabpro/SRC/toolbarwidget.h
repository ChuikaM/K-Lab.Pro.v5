#ifndef TOOLBARWIDGET_H
#define TOOLBARWIDGET_H

#include <QWidget>
#include <QToolButton>

namespace Ui {
class ToolBarWidget;
}

class ToolBarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ToolBarWidget(QWidget *parent = 0);
    ~ToolBarWidget();

private:
    Ui::ToolBarWidget *ui;
//  QToolButton *pToolButtonLogo;
signals:
    void SignalLogoButtonPressed ();
};

#endif // TOOLBARWIDGET_H
