/********************************************************************************
** Form generated from reading UI file 'toolbarwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TOOLBARWIDGET_H
#define UI_TOOLBARWIDGET_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ToolBarWidget
{
public:
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QToolButton *btnLogo;

    void setupUi(QWidget *ToolBarWidget)
    {
        if (ToolBarWidget->objectName().isEmpty())
            ToolBarWidget->setObjectName(QString::fromUtf8("ToolBarWidget"));
        ToolBarWidget->resize(1030, 84);
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(ToolBarWidget->sizePolicy().hasHeightForWidth());
        ToolBarWidget->setSizePolicy(sizePolicy);
        horizontalLayout = new QHBoxLayout(ToolBarWidget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(746, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnLogo = new QToolButton(ToolBarWidget);
        btnLogo->setObjectName(QString::fromUtf8("btnLogo"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/progressgeo3.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnLogo->setIcon(icon);
        btnLogo->setIconSize(QSize(200, 60));

        horizontalLayout->addWidget(btnLogo);


        retranslateUi(ToolBarWidget);

        QMetaObject::connectSlotsByName(ToolBarWidget);
    } // setupUi

    void retranslateUi(QWidget *ToolBarWidget)
    {
        ToolBarWidget->setWindowTitle(QCoreApplication::translate("ToolBarWidget", "Form", nullptr));
        btnLogo->setText(QCoreApplication::translate("ToolBarWidget", "...", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ToolBarWidget: public Ui_ToolBarWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TOOLBARWIDGET_H
