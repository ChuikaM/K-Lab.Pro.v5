/********************************************************************************
** Form generated from reading UI file 'mk_dlggoodlinesetting.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MK_DLGGOODLINESETTING_H
#define UI_MK_DLGGOODLINESETTING_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_Mk_DlgGoodLineSetting
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QDoubleSpinBox *doubleSpin_fi;
    QLabel *label_2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QDoubleSpinBox *doubleSpinBox_C;
    QLabel *label_4;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton;
    QPushButton *pushButton_Save;
    QPushButton *pushButton_Exit;

    void setupUi(QDialog *Mk_DlgGoodLineSetting)
    {
        if (Mk_DlgGoodLineSetting->objectName().isEmpty())
            Mk_DlgGoodLineSetting->setObjectName(QString::fromUtf8("Mk_DlgGoodLineSetting"));
        Mk_DlgGoodLineSetting->resize(392, 248);
        Mk_DlgGoodLineSetting->setMinimumSize(QSize(392, 248));
        verticalLayout = new QVBoxLayout(Mk_DlgGoodLineSetting);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label = new QLabel(Mk_DlgGoodLineSetting);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font;
        font.setFamily(QString::fromUtf8("Arial"));
        font.setPointSize(12);
        label->setFont(font);

        horizontalLayout_2->addWidget(label);

        doubleSpin_fi = new QDoubleSpinBox(Mk_DlgGoodLineSetting);
        doubleSpin_fi->setObjectName(QString::fromUtf8("doubleSpin_fi"));
        doubleSpin_fi->setDecimals(4);
        doubleSpin_fi->setMaximum(359.990000000000009);

        horizontalLayout_2->addWidget(doubleSpin_fi);

        label_2 = new QLabel(Mk_DlgGoodLineSetting);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_2->addWidget(label_2);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_3 = new QLabel(Mk_DlgGoodLineSetting);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_3->addWidget(label_3);

        doubleSpinBox_C = new QDoubleSpinBox(Mk_DlgGoodLineSetting);
        doubleSpinBox_C->setObjectName(QString::fromUtf8("doubleSpinBox_C"));
        doubleSpinBox_C->setMaximum(1999.990000000000009);

        horizontalLayout_3->addWidget(doubleSpinBox_C);

        label_4 = new QLabel(Mk_DlgGoodLineSetting);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_3->addWidget(label_4);


        verticalLayout->addLayout(horizontalLayout_3);

        verticalSpacer = new QSpacerItem(20, 130, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pushButton = new QPushButton(Mk_DlgGoodLineSetting);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        horizontalLayout->addWidget(pushButton);

        pushButton_Save = new QPushButton(Mk_DlgGoodLineSetting);
        pushButton_Save->setObjectName(QString::fromUtf8("pushButton_Save"));

        horizontalLayout->addWidget(pushButton_Save);

        pushButton_Exit = new QPushButton(Mk_DlgGoodLineSetting);
        pushButton_Exit->setObjectName(QString::fromUtf8("pushButton_Exit"));

        horizontalLayout->addWidget(pushButton_Exit);


        verticalLayout->addLayout(horizontalLayout);


        retranslateUi(Mk_DlgGoodLineSetting);

        QMetaObject::connectSlotsByName(Mk_DlgGoodLineSetting);
    } // setupUi

    void retranslateUi(QDialog *Mk_DlgGoodLineSetting)
    {
        Mk_DlgGoodLineSetting->setWindowTitle(QCoreApplication::translate("Mk_DlgGoodLineSetting", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("Mk_DlgGoodLineSetting", "\317\206", nullptr));
        label_2->setText(QCoreApplication::translate("Mk_DlgGoodLineSetting", "\320\263\321\200\320\260\320\264.", nullptr));
        label_3->setText(QCoreApplication::translate("Mk_DlgGoodLineSetting", "\320\241", nullptr));
        label_4->setText(QCoreApplication::translate("Mk_DlgGoodLineSetting", "\320\272\320\237\320\260", nullptr));
        pushButton->setText(QCoreApplication::translate("Mk_DlgGoodLineSetting", "\320\235\320\260\321\200\320\270\321\201\320\276\320\262\320\260\321\202\321\214", nullptr));
        pushButton_Save->setText(QCoreApplication::translate("Mk_DlgGoodLineSetting", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
        pushButton_Exit->setText(QCoreApplication::translate("Mk_DlgGoodLineSetting", "\320\222\321\213\321\205\320\276\320\264", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Mk_DlgGoodLineSetting: public Ui_Mk_DlgGoodLineSetting {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MK_DLGGOODLINESETTING_H
