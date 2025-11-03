#ifndef __Q_LINE_VIEW_H__
#define __Q_LINE_VIEW_H__

// https://stackoverflow.com/questions/23915700/how-to-make-a-qlineedit-not-editable-in-windows

#include <QtCore>
#include <QLineEdit>
#include <QPalette>


class QLineView : public QLineEdit
{

Q_OBJECT

public:

    explicit QLineView (QWidget *parent = 0);
    ~QLineView ();

    virtual void setReadOnly (bool state);
};

#endif /*__Q_LINE_VIEW_H__*/

 
