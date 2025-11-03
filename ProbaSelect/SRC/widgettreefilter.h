#ifndef WIDGETTREEFILTER_H
#define WIDGETTREEFILTER_H

#include <QWidget>
#include "probaselect.h"

namespace Ui {
class WidgetTreeFilter;
}

class WidgetTreeFilter : public QWidget
{
    Q_OBJECT

public:
    explicit WidgetTreeFilter(QWidget *parent = 0);
    ~WidgetTreeFilter();

    void SetMainObject (ProbaSelect *pMainObject);

private slots:
    void SlotSetFilter ();
    void SlotOnDataBaseStatusChanged ();

private:
    Ui::WidgetTreeFilter *ui;
    ProbaSelect *pMainObject;
    void ConnectUISignals    ();
    void DisconnectUISignals ();
    void ShowCurrentFilter ();
    void ComboBoxFill ();
};

#endif // WIDGETTREEFILTER_H
