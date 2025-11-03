#include "qnumpadspinbox.h"
#include <QApplication>
#include <QKeyEvent>

QNumpadSpinBox :: QNumpadSpinBox (QWidget *parent) : QDoubleSpinBox(parent)
{
}
void QNumpadSpinBox :: keyPressEvent (QKeyEvent *Event)
{
    if (Event->key() == Qt::Key_Period)
    {
        int key = Qt::Key_Comma;
        QChar dec_point_chr = QLocale().decimalPoint();
        QKeyEvent* pe = new QKeyEvent (QEvent::KeyPress, key, Qt::NoModifier, dec_point_chr);
        QApplication :: sendEvent (this, pe);
        QKeyEvent* re = new QKeyEvent (QEvent::KeyRelease, key, Qt::NoModifier, dec_point_chr);
        QApplication :: sendEvent (this, re);
    }
    else QDoubleSpinBox :: keyPressEvent (Event);
}
