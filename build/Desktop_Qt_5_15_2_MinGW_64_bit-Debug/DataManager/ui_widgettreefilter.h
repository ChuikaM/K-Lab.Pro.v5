/********************************************************************************
** Form generated from reading UI file 'widgettreefilter.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGETTREEFILTER_H
#define UI_WIDGETTREEFILTER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WidgetTreeFilter
{
public:
    QGridLayout *gridLayout_2;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QRadioButton *rbtFiltr0;
    QRadioButton *rbtFiltr1;
    QComboBox *cmbFiltr1;
    QRadioButton *rbtFiltr2;
    QLineEdit *edtFiltr2;

    void setupUi(QWidget *WidgetTreeFilter)
    {
        if (WidgetTreeFilter->objectName().isEmpty())
            WidgetTreeFilter->setObjectName(QString::fromUtf8("WidgetTreeFilter"));
        WidgetTreeFilter->resize(633, 123);
        gridLayout_2 = new QGridLayout(WidgetTreeFilter);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(1, 9, 1, 9);
        groupBox = new QGroupBox(WidgetTreeFilter);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        rbtFiltr0 = new QRadioButton(groupBox);
        rbtFiltr0->setObjectName(QString::fromUtf8("rbtFiltr0"));

        gridLayout->addWidget(rbtFiltr0, 0, 0, 1, 1);

        rbtFiltr1 = new QRadioButton(groupBox);
        rbtFiltr1->setObjectName(QString::fromUtf8("rbtFiltr1"));

        gridLayout->addWidget(rbtFiltr1, 1, 0, 1, 1);

        cmbFiltr1 = new QComboBox(groupBox);
        cmbFiltr1->setObjectName(QString::fromUtf8("cmbFiltr1"));

        gridLayout->addWidget(cmbFiltr1, 1, 1, 1, 1);

        rbtFiltr2 = new QRadioButton(groupBox);
        rbtFiltr2->setObjectName(QString::fromUtf8("rbtFiltr2"));

        gridLayout->addWidget(rbtFiltr2, 2, 0, 1, 1);

        edtFiltr2 = new QLineEdit(groupBox);
        edtFiltr2->setObjectName(QString::fromUtf8("edtFiltr2"));

        gridLayout->addWidget(edtFiltr2, 2, 1, 1, 1);


        gridLayout_2->addWidget(groupBox, 0, 0, 1, 1);


        retranslateUi(WidgetTreeFilter);

        QMetaObject::connectSlotsByName(WidgetTreeFilter);
    } // setupUi

    void retranslateUi(QWidget *WidgetTreeFilter)
    {
        WidgetTreeFilter->setWindowTitle(QCoreApplication::translate("WidgetTreeFilter", "Form", nullptr));
        groupBox->setTitle(QCoreApplication::translate("WidgetTreeFilter", "\320\244\320\270\320\273\321\214\321\202\321\200 \320\277\320\276 \320\276\320\261\321\212\320\265\320\272\321\202\320\260\320\274", nullptr));
        rbtFiltr0->setText(QCoreApplication::translate("WidgetTreeFilter", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214 \320\262\321\201\320\265 \320\276\320\261\321\212\320\265\320\272\321\202\321\213", nullptr));
        rbtFiltr1->setText(QCoreApplication::translate("WidgetTreeFilter", "\320\222\321\213\320\261\321\200\320\260\320\275\320\275\321\213\320\271 \320\276\320\261\321\212\320\265\320\272\321\202", nullptr));
        rbtFiltr2->setText(QCoreApplication::translate("WidgetTreeFilter", "\320\236\320\261\321\212\320\265\320\272\321\202, \321\201\320\276\320\264\320\265\321\200\320\266\320\260\321\211\320\270\320\271 \320\262 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\320\270:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class WidgetTreeFilter: public Ui_WidgetTreeFilter {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGETTREEFILTER_H
