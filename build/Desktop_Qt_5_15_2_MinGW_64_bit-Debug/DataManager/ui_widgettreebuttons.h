/********************************************************************************
** Form generated from reading UI file 'widgettreebuttons.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGETTREEBUTTONS_H
#define UI_WIDGETTREEBUTTONS_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WidgetTreeButtons
{
public:
    QFormLayout *formLayout;
    QWidget *wgtVertical2;
    QGridLayout *gridLayout_4;
    QVBoxLayout *lytVertical2;
    QToolButton *btnViewV2;
    QToolButton *btnEditV2;
    QToolButton *btnDelV2;
    QToolButton *btnAddV2;
    QToolButton *btnAddSubV2;
    QWidget *wgtHorizontal1;
    QGridLayout *gridLayout_3;
    QHBoxLayout *lytHorizontal1;
    QPushButton *btnViewH1;
    QPushButton *btnEditH1;
    QPushButton *btnDelH1;
    QPushButton *btnAddH1;
    QPushButton *btnAddSubH1;
    QWidget *wgtHorizontal2;
    QGridLayout *gridLayout_6;
    QHBoxLayout *lytHorizontal2;
    QToolButton *btnViewH2;
    QToolButton *btnEditH2;
    QToolButton *btnDelH2;
    QToolButton *btnAddH2;
    QToolButton *btnAddSubH2;
    QWidget *wgtVertical1;
    QGridLayout *gridLayout_5;
    QVBoxLayout *lytVertical1;
    QPushButton *btnViewV1;
    QPushButton *btnEditV1;
    QPushButton *btnDelV1;
    QPushButton *btnAddV1;
    QPushButton *btnAddSubV1;

    void setupUi(QWidget *WidgetTreeButtons)
    {
        if (WidgetTreeButtons->objectName().isEmpty())
            WidgetTreeButtons->setObjectName(QString::fromUtf8("WidgetTreeButtons"));
        WidgetTreeButtons->resize(868, 522);
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(WidgetTreeButtons->sizePolicy().hasHeightForWidth());
        WidgetTreeButtons->setSizePolicy(sizePolicy);
        WidgetTreeButtons->setMinimumSize(QSize(0, 0));
        formLayout = new QFormLayout(WidgetTreeButtons);
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        wgtVertical2 = new QWidget(WidgetTreeButtons);
        wgtVertical2->setObjectName(QString::fromUtf8("wgtVertical2"));
        gridLayout_4 = new QGridLayout(wgtVertical2);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        lytVertical2 = new QVBoxLayout();
        lytVertical2->setObjectName(QString::fromUtf8("lytVertical2"));
        btnViewV2 = new QToolButton(wgtVertical2);
        btnViewV2->setObjectName(QString::fromUtf8("btnViewV2"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/View_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnViewV2->setIcon(icon);
        btnViewV2->setIconSize(QSize(50, 50));

        lytVertical2->addWidget(btnViewV2);

        btnEditV2 = new QToolButton(wgtVertical2);
        btnEditV2->setObjectName(QString::fromUtf8("btnEditV2"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Edit_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnEditV2->setIcon(icon1);
        btnEditV2->setIconSize(QSize(50, 50));

        lytVertical2->addWidget(btnEditV2);

        btnDelV2 = new QToolButton(wgtVertical2);
        btnDelV2->setObjectName(QString::fromUtf8("btnDelV2"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/PICS/Del_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDelV2->setIcon(icon2);
        btnDelV2->setIconSize(QSize(50, 50));

        lytVertical2->addWidget(btnDelV2);

        btnAddV2 = new QToolButton(wgtVertical2);
        btnAddV2->setObjectName(QString::fromUtf8("btnAddV2"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/PICS/Add_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnAddV2->setIcon(icon3);
        btnAddV2->setIconSize(QSize(50, 50));

        lytVertical2->addWidget(btnAddV2);

        btnAddSubV2 = new QToolButton(wgtVertical2);
        btnAddSubV2->setObjectName(QString::fromUtf8("btnAddSubV2"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/PICS/AddSub.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnAddSubV2->setIcon(icon4);
        btnAddSubV2->setIconSize(QSize(50, 50));

        lytVertical2->addWidget(btnAddSubV2);


        gridLayout_4->addLayout(lytVertical2, 0, 0, 1, 1);


        formLayout->setWidget(0, QFormLayout::LabelRole, wgtVertical2);

        wgtHorizontal1 = new QWidget(WidgetTreeButtons);
        wgtHorizontal1->setObjectName(QString::fromUtf8("wgtHorizontal1"));
        gridLayout_3 = new QGridLayout(wgtHorizontal1);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        lytHorizontal1 = new QHBoxLayout();
        lytHorizontal1->setObjectName(QString::fromUtf8("lytHorizontal1"));
        btnViewH1 = new QPushButton(wgtHorizontal1);
        btnViewH1->setObjectName(QString::fromUtf8("btnViewH1"));
        btnViewH1->setIcon(icon);

        lytHorizontal1->addWidget(btnViewH1);

        btnEditH1 = new QPushButton(wgtHorizontal1);
        btnEditH1->setObjectName(QString::fromUtf8("btnEditH1"));
        btnEditH1->setIcon(icon1);

        lytHorizontal1->addWidget(btnEditH1);

        btnDelH1 = new QPushButton(wgtHorizontal1);
        btnDelH1->setObjectName(QString::fromUtf8("btnDelH1"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/PICS/Del2.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDelH1->setIcon(icon5);

        lytHorizontal1->addWidget(btnDelH1);

        btnAddH1 = new QPushButton(wgtHorizontal1);
        btnAddH1->setObjectName(QString::fromUtf8("btnAddH1"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/PICS/Add3.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnAddH1->setIcon(icon6);

        lytHorizontal1->addWidget(btnAddH1);

        btnAddSubH1 = new QPushButton(wgtHorizontal1);
        btnAddSubH1->setObjectName(QString::fromUtf8("btnAddSubH1"));
        btnAddSubH1->setIcon(icon4);

        lytHorizontal1->addWidget(btnAddSubH1);


        gridLayout_3->addLayout(lytHorizontal1, 0, 0, 1, 1);


        formLayout->setWidget(0, QFormLayout::FieldRole, wgtHorizontal1);

        wgtHorizontal2 = new QWidget(WidgetTreeButtons);
        wgtHorizontal2->setObjectName(QString::fromUtf8("wgtHorizontal2"));
        gridLayout_6 = new QGridLayout(wgtHorizontal2);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        lytHorizontal2 = new QHBoxLayout();
        lytHorizontal2->setObjectName(QString::fromUtf8("lytHorizontal2"));
        btnViewH2 = new QToolButton(wgtHorizontal2);
        btnViewH2->setObjectName(QString::fromUtf8("btnViewH2"));
        btnViewH2->setIcon(icon);
        btnViewH2->setIconSize(QSize(50, 50));

        lytHorizontal2->addWidget(btnViewH2);

        btnEditH2 = new QToolButton(wgtHorizontal2);
        btnEditH2->setObjectName(QString::fromUtf8("btnEditH2"));
        btnEditH2->setIcon(icon1);
        btnEditH2->setIconSize(QSize(50, 50));

        lytHorizontal2->addWidget(btnEditH2);

        btnDelH2 = new QToolButton(wgtHorizontal2);
        btnDelH2->setObjectName(QString::fromUtf8("btnDelH2"));
        btnDelH2->setIcon(icon2);
        btnDelH2->setIconSize(QSize(50, 50));

        lytHorizontal2->addWidget(btnDelH2);

        btnAddH2 = new QToolButton(wgtHorizontal2);
        btnAddH2->setObjectName(QString::fromUtf8("btnAddH2"));
        btnAddH2->setIcon(icon3);
        btnAddH2->setIconSize(QSize(50, 50));

        lytHorizontal2->addWidget(btnAddH2);

        btnAddSubH2 = new QToolButton(wgtHorizontal2);
        btnAddSubH2->setObjectName(QString::fromUtf8("btnAddSubH2"));
        btnAddSubH2->setIcon(icon4);
        btnAddSubH2->setIconSize(QSize(50, 50));

        lytHorizontal2->addWidget(btnAddSubH2);


        gridLayout_6->addLayout(lytHorizontal2, 0, 0, 1, 1);


        formLayout->setWidget(1, QFormLayout::LabelRole, wgtHorizontal2);

        wgtVertical1 = new QWidget(WidgetTreeButtons);
        wgtVertical1->setObjectName(QString::fromUtf8("wgtVertical1"));
        gridLayout_5 = new QGridLayout(wgtVertical1);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        lytVertical1 = new QVBoxLayout();
        lytVertical1->setObjectName(QString::fromUtf8("lytVertical1"));
        btnViewV1 = new QPushButton(wgtVertical1);
        btnViewV1->setObjectName(QString::fromUtf8("btnViewV1"));
        btnViewV1->setIcon(icon);

        lytVertical1->addWidget(btnViewV1);

        btnEditV1 = new QPushButton(wgtVertical1);
        btnEditV1->setObjectName(QString::fromUtf8("btnEditV1"));
        btnEditV1->setIcon(icon1);

        lytVertical1->addWidget(btnEditV1);

        btnDelV1 = new QPushButton(wgtVertical1);
        btnDelV1->setObjectName(QString::fromUtf8("btnDelV1"));
        btnDelV1->setIcon(icon5);

        lytVertical1->addWidget(btnDelV1);

        btnAddV1 = new QPushButton(wgtVertical1);
        btnAddV1->setObjectName(QString::fromUtf8("btnAddV1"));
        btnAddV1->setIcon(icon6);

        lytVertical1->addWidget(btnAddV1);

        btnAddSubV1 = new QPushButton(wgtVertical1);
        btnAddSubV1->setObjectName(QString::fromUtf8("btnAddSubV1"));
        btnAddSubV1->setIcon(icon4);

        lytVertical1->addWidget(btnAddSubV1);


        gridLayout_5->addLayout(lytVertical1, 0, 0, 1, 1);


        formLayout->setWidget(1, QFormLayout::FieldRole, wgtVertical1);


        retranslateUi(WidgetTreeButtons);

        QMetaObject::connectSlotsByName(WidgetTreeButtons);
    } // setupUi

    void retranslateUi(QWidget *WidgetTreeButtons)
    {
        WidgetTreeButtons->setWindowTitle(QCoreApplication::translate("WidgetTreeButtons", "Form", nullptr));
        btnViewV2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnEditV2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnDelV2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnAddV2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnAddSubV2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnViewH1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\237\321\200\320\276\321\201\320\274\320\276\321\202\321\200\320\265\321\202\321\214", nullptr));
        btnEditH1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        btnDelH1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        btnAddH1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        btnAddSubH1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\224\320\276\320\261\320\260\320\262. \320\277\320\276\320\264\321\203\320\267\320\265\320\273", nullptr));
        btnViewH2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnEditH2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnDelH2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnAddH2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnAddSubH2->setText(QCoreApplication::translate("WidgetTreeButtons", "...", nullptr));
        btnViewV1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\237\321\200\320\276\321\201\320\274\320\276\321\202\321\200\320\265\321\202\321\214", nullptr));
        btnEditV1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        btnDelV1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        btnAddV1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        btnAddSubV1->setText(QCoreApplication::translate("WidgetTreeButtons", "\320\224\320\276\320\261\320\260\320\262. \320\277\320\276\320\264\321\203\320\267\320\265\320\273", nullptr));
    } // retranslateUi

};

namespace Ui {
    class WidgetTreeButtons: public Ui_WidgetTreeButtons {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGETTREEBUTTONS_H
