/********************************************************************************
** Form generated from reading UI file 'mkdlggoodlinesetting1.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MKDLGGOODLINESETTING1_H
#define UI_MKDLGGOODLINESETTING1_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MKDlgGoodLineSetting1
{
public:
    QVBoxLayout *verticalLayout_2;
    QTabWidget *tabWidget;
    QWidget *tab;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QDoubleSpinBox *doubleSpin_fi;
    QLabel *label_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_3;
    QDoubleSpinBox *doubleSpinBox_C;
    QLabel *label_4;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *pushButtonCalcRound;
    QWidget *tab_2;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_5;
    QDoubleSpinBox *doubleSpinBoxR1;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_6;
    QDoubleSpinBox *doubleSpinBoxR2;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_7;
    QDoubleSpinBox *doubleSpinBoxR3;
    QHBoxLayout *horizontalLayout_7;
    QPushButton *pushButton_NewCalc;
    QPushButton *pushButton_Save;
    QLabel *label_NewCalcLine;

    void setupUi(QDialog *MKDlgGoodLineSetting1)
    {
        if (MKDlgGoodLineSetting1->objectName().isEmpty())
            MKDlgGoodLineSetting1->setObjectName(QString::fromUtf8("MKDlgGoodLineSetting1"));
        MKDlgGoodLineSetting1->resize(400, 300);
        verticalLayout_2 = new QVBoxLayout(MKDlgGoodLineSetting1);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        tabWidget = new QTabWidget(MKDlgGoodLineSetting1);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setMaximumSize(QSize(16777215, 16777215));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        verticalLayout = new QVBoxLayout(tab);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(tab);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font;
        font.setFamily(QString::fromUtf8("Arial"));
        font.setPointSize(12);
        label->setFont(font);

        horizontalLayout->addWidget(label);

        doubleSpin_fi = new QDoubleSpinBox(tab);
        doubleSpin_fi->setObjectName(QString::fromUtf8("doubleSpin_fi"));
        doubleSpin_fi->setDecimals(4);
        doubleSpin_fi->setMaximum(359.990000000000009);

        horizontalLayout->addWidget(doubleSpin_fi);

        label_2 = new QLabel(tab);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout->addWidget(label_2);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_3 = new QLabel(tab);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_2->addWidget(label_3);

        doubleSpinBox_C = new QDoubleSpinBox(tab);
        doubleSpinBox_C->setObjectName(QString::fromUtf8("doubleSpinBox_C"));
        doubleSpinBox_C->setMaximum(1999.990000000000009);

        horizontalLayout_2->addWidget(doubleSpinBox_C);

        label_4 = new QLabel(tab);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_2->addWidget(label_4);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        pushButtonCalcRound = new QPushButton(tab);
        pushButtonCalcRound->setObjectName(QString::fromUtf8("pushButtonCalcRound"));

        horizontalLayout_3->addWidget(pushButtonCalcRound);


        verticalLayout->addLayout(horizontalLayout_3);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        tab_2->setEnabled(false);
        tab_2->setMaximumSize(QSize(16777215, 16777215));
        verticalLayout_3 = new QVBoxLayout(tab_2);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_5 = new QLabel(tab_2);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_4->addWidget(label_5);

        doubleSpinBoxR1 = new QDoubleSpinBox(tab_2);
        doubleSpinBoxR1->setObjectName(QString::fromUtf8("doubleSpinBoxR1"));
        doubleSpinBoxR1->setDecimals(3);
        doubleSpinBoxR1->setMinimum(0.700000000000000);
        doubleSpinBoxR1->setMaximum(1.400000000000000);
        doubleSpinBoxR1->setSingleStep(0.010000000000000);
        doubleSpinBoxR1->setValue(1.000000000000000);

        horizontalLayout_4->addWidget(doubleSpinBoxR1);


        verticalLayout_3->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_6 = new QLabel(tab_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_5->addWidget(label_6);

        doubleSpinBoxR2 = new QDoubleSpinBox(tab_2);
        doubleSpinBoxR2->setObjectName(QString::fromUtf8("doubleSpinBoxR2"));
        doubleSpinBoxR2->setDecimals(3);
        doubleSpinBoxR2->setMinimum(0.700000000000000);
        doubleSpinBoxR2->setMaximum(1.400000000000000);
        doubleSpinBoxR2->setSingleStep(0.010000000000000);
        doubleSpinBoxR2->setValue(1.000000000000000);

        horizontalLayout_5->addWidget(doubleSpinBoxR2);


        verticalLayout_3->addLayout(horizontalLayout_5);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_7 = new QLabel(tab_2);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_6->addWidget(label_7);

        doubleSpinBoxR3 = new QDoubleSpinBox(tab_2);
        doubleSpinBoxR3->setObjectName(QString::fromUtf8("doubleSpinBoxR3"));
        doubleSpinBoxR3->setDecimals(3);
        doubleSpinBoxR3->setMinimum(0.700000000000000);
        doubleSpinBoxR3->setMaximum(1.400000000000000);
        doubleSpinBoxR3->setSingleStep(0.010000000000000);
        doubleSpinBoxR3->setValue(1.000000000000000);

        horizontalLayout_6->addWidget(doubleSpinBoxR3);


        verticalLayout_3->addLayout(horizontalLayout_6);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        pushButton_NewCalc = new QPushButton(tab_2);
        pushButton_NewCalc->setObjectName(QString::fromUtf8("pushButton_NewCalc"));

        horizontalLayout_7->addWidget(pushButton_NewCalc);

        pushButton_Save = new QPushButton(tab_2);
        pushButton_Save->setObjectName(QString::fromUtf8("pushButton_Save"));

        horizontalLayout_7->addWidget(pushButton_Save);


        verticalLayout_3->addLayout(horizontalLayout_7);

        label_NewCalcLine = new QLabel(tab_2);
        label_NewCalcLine->setObjectName(QString::fromUtf8("label_NewCalcLine"));

        verticalLayout_3->addWidget(label_NewCalcLine);

        tabWidget->addTab(tab_2, QString());

        verticalLayout_2->addWidget(tabWidget);


        retranslateUi(MKDlgGoodLineSetting1);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MKDlgGoodLineSetting1);
    } // setupUi

    void retranslateUi(QDialog *MKDlgGoodLineSetting1)
    {
        MKDlgGoodLineSetting1->setWindowTitle(QCoreApplication::translate("MKDlgGoodLineSetting1", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "\317\206", nullptr));
        label_2->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "\320\263\321\200\320\260\320\264.", nullptr));
        label_3->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "\320\241", nullptr));
        label_4->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "\320\272\320\237\320\260", nullptr));
        pushButtonCalcRound->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "\320\240\320\260\321\201\321\201\321\207\320\270\321\202\320\260\321\202\321\214 \320\272\321\200\321\203\320\263\320\270", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("MKDlgGoodLineSetting1", "\320\240\320\260\321\201\321\207\321\221\321\202 \320\272\321\200\321\203\320\263\320\276\320\262", nullptr));
        label_5->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "R1*", nullptr));
        label_6->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "R2*", nullptr));
        label_7->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "R3*", nullptr));
        pushButton_NewCalc->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "\320\240\320\260\321\201\321\201\321\207\320\265\321\202", nullptr));
        pushButton_Save->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "Save", nullptr));
        label_NewCalcLine->setText(QCoreApplication::translate("MKDlgGoodLineSetting1", "TextLabel", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("MKDlgGoodLineSetting1", "\320\232\320\276\321\200\321\200\320\265\320\272\321\202\320\270\321\200\320\276\320\262\320\272\320\260 \320\272\321\200\321\203\320\263\320\276\320\262", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MKDlgGoodLineSetting1: public Ui_MKDlgGoodLineSetting1 {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MKDLGGOODLINESETTING1_H
