/********************************************************************************
** Form generated from reading UI file 'dlg_treeelementselect.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_TREEELEMENTSELECT_H
#define UI_DLG_TREEELEMENTSELECT_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_DialogTreeElementSelect
{
public:
    QGridLayout *gridLayout_2;
    QLabel *lblMainTitle;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnCancel;
    QPushButton *btnOk;

    void setupUi(QDialog *DialogTreeElementSelect)
    {
        if (DialogTreeElementSelect->objectName().isEmpty())
            DialogTreeElementSelect->setObjectName(QString::fromUtf8("DialogTreeElementSelect"));
        DialogTreeElementSelect->resize(545, 579);
        gridLayout_2 = new QGridLayout(DialogTreeElementSelect);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        lblMainTitle = new QLabel(DialogTreeElementSelect);
        lblMainTitle->setObjectName(QString::fromUtf8("lblMainTitle"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(lblMainTitle->sizePolicy().hasHeightForWidth());
        lblMainTitle->setSizePolicy(sizePolicy);
        lblMainTitle->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(lblMainTitle, 0, 0, 1, 1);

        groupBox = new QGroupBox(DialogTreeElementSelect);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));

        gridLayout->addLayout(verticalLayout, 6, 0, 1, 1);


        gridLayout_2->addWidget(groupBox, 1, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnCancel = new QPushButton(DialogTreeElementSelect);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/Cancel_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCancel->setIcon(icon);

        horizontalLayout->addWidget(btnCancel);

        btnOk = new QPushButton(DialogTreeElementSelect);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Ok_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnOk->setIcon(icon1);

        horizontalLayout->addWidget(btnOk);


        gridLayout_2->addLayout(horizontalLayout, 2, 0, 1, 1);

        gridLayout_2->setRowStretch(1, 1);

        retranslateUi(DialogTreeElementSelect);

        QMetaObject::connectSlotsByName(DialogTreeElementSelect);
    } // setupUi

    void retranslateUi(QDialog *DialogTreeElementSelect)
    {
        DialogTreeElementSelect->setWindowTitle(QCoreApplication::translate("DialogTreeElementSelect", "Dialog", nullptr));
        lblMainTitle->setText(QCoreApplication::translate("DialogTreeElementSelect", "TextLabel", nullptr));
        groupBox->setTitle(QString());
        btnCancel->setText(QCoreApplication::translate("DialogTreeElementSelect", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
        btnOk->setText(QCoreApplication::translate("DialogTreeElementSelect", "\320\222\321\213\320\261\321\200\320\260\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DialogTreeElementSelect: public Ui_DialogTreeElementSelect {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_TREEELEMENTSELECT_H
