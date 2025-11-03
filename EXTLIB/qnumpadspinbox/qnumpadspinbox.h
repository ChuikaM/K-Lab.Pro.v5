#ifndef NUMPAD_SPIN_BOX_WIDGET_H
#define NUMPAD_SPIN_BOX_WIDGET_H

#include <QWidget>
#include <QRegExpValidator>
#include <QDoubleSpinBox>



class QNumpadSpinBox : public QDoubleSpinBox 
{
    Q_OBJECT

public:
    explicit QNumpadSpinBox (QWidget* parent);

    virtual void keyPressEvent (QKeyEvent *event);
};
#endif // NUMPAD_SPIN_BOX_WIDGET_H
