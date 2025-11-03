/********************************************************************************
** Form generated from reading UI file 'widgettreeview.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGETTREEVIEW_H
#define UI_WIDGETTREEVIEW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QTreeView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WidgetTreeView
{
public:
    QGridLayout *gridLayout;
    QTreeView *treeView;

    void setupUi(QWidget *WidgetTreeView)
    {
        if (WidgetTreeView->objectName().isEmpty())
            WidgetTreeView->setObjectName(QString::fromUtf8("WidgetTreeView"));
        WidgetTreeView->resize(400, 300);
        gridLayout = new QGridLayout(WidgetTreeView);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(1, 9, 1, 9);
        treeView = new QTreeView(WidgetTreeView);
        treeView->setObjectName(QString::fromUtf8("treeView"));
        treeView->setSizeAdjustPolicy(QAbstractScrollArea::AdjustIgnored);
        treeView->setIconSize(QSize(35, 35));
        treeView->setAllColumnsShowFocus(true);

        gridLayout->addWidget(treeView, 0, 0, 1, 1);


        retranslateUi(WidgetTreeView);

        QMetaObject::connectSlotsByName(WidgetTreeView);
    } // setupUi

    void retranslateUi(QWidget *WidgetTreeView)
    {
        WidgetTreeView->setWindowTitle(QCoreApplication::translate("WidgetTreeView", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class WidgetTreeView: public Ui_WidgetTreeView {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGETTREEVIEW_H
