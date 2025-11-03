// https://stackoverflow.com/questions/23915700/how-to-make-a-qlineedit-not-editable-in-windows

#include "qlineview.h"


QLineView :: QLineView (QWidget *parent) : QLineEdit (parent) {}
QLineView ::~QLineView () {}

void QLineView::setReadOnly (bool state) 
{
//  QLineEdit::setReadOnly (state);
    if (state) 
    {
//      QPalette pal = this->activePalette_;
        QPalette pal = this->palette ();
        QColor color = pal.color (QPalette::Disabled, this->backgroundRole());
        pal.setColor (QPalette::Active, this->backgroundRole(), color);
        pal.setColor (QPalette::Inactive, this->backgroundRole(), color);
        this->setPalette (pal);
    }
    else 
    {
//      this->setPalette(this->activePalette_);
        this->setPalette(this->palette());
    }
}


 
