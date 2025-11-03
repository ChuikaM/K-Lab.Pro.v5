/********************************************************************************
** Form generated from reading UI file 'dlg_processslump_curvetypeselect.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_PROCESSSLUMP_CURVETYPESELECT_H
#define UI_DLG_PROCESSSLUMP_CURVETYPESELECT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QRadioButton>

QT_BEGIN_NAMESPACE

class Ui_DialogProcessSlump_CurveTypeSelect
{
public:
    QGridLayout *gridLayout_2;
    QLabel *label;
    QGroupBox *grpSoakType;
    QGridLayout *gridLayout;
    QRadioButton *rbtSoakAtEnd;
    QRadioButton *rbtSoakAtBegin;
    QRadioButton *rbtSoakCombined;
    QRadioButton *rbtSoakPartial;
    QGroupBox *grpAddParams;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *DialogProcessSlump_CurveTypeSelect)
    {
        if (DialogProcessSlump_CurveTypeSelect->objectName().isEmpty())
            DialogProcessSlump_CurveTypeSelect->setObjectName(QString::fromUtf8("DialogProcessSlump_CurveTypeSelect"));
        DialogProcessSlump_CurveTypeSelect->resize(420, 262);
        gridLayout_2 = new QGridLayout(DialogProcessSlump_CurveTypeSelect);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        label = new QLabel(DialogProcessSlump_CurveTypeSelect);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font;
        font.setPointSize(10);
        label->setFont(font);
        label->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        grpSoakType = new QGroupBox(DialogProcessSlump_CurveTypeSelect);
        grpSoakType->setObjectName(QString::fromUtf8("grpSoakType"));
        gridLayout = new QGridLayout(grpSoakType);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        rbtSoakAtEnd = new QRadioButton(grpSoakType);
        rbtSoakAtEnd->setObjectName(QString::fromUtf8("rbtSoakAtEnd"));

        gridLayout->addWidget(rbtSoakAtEnd, 0, 0, 1, 1);

        rbtSoakAtBegin = new QRadioButton(grpSoakType);
        rbtSoakAtBegin->setObjectName(QString::fromUtf8("rbtSoakAtBegin"));

        gridLayout->addWidget(rbtSoakAtBegin, 1, 0, 1, 1);

        rbtSoakCombined = new QRadioButton(grpSoakType);
        rbtSoakCombined->setObjectName(QString::fromUtf8("rbtSoakCombined"));

        gridLayout->addWidget(rbtSoakCombined, 2, 0, 1, 1);

        rbtSoakPartial = new QRadioButton(grpSoakType);
        rbtSoakPartial->setObjectName(QString::fromUtf8("rbtSoakPartial"));

        gridLayout->addWidget(rbtSoakPartial, 3, 0, 1, 1);


        gridLayout_2->addWidget(grpSoakType, 1, 0, 1, 1);

        grpAddParams = new QGroupBox(DialogProcessSlump_CurveTypeSelect);
        grpAddParams->setObjectName(QString::fromUtf8("grpAddParams"));

        gridLayout_2->addWidget(grpAddParams, 2, 0, 1, 1);

        buttonBox = new QDialogButtonBox(DialogProcessSlump_CurveTypeSelect);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout_2->addWidget(buttonBox, 3, 0, 1, 1);

        gridLayout_2->setRowStretch(1, 1);
        gridLayout_2->setRowStretch(2, 1);

        retranslateUi(DialogProcessSlump_CurveTypeSelect);
        QObject::connect(buttonBox, SIGNAL(accepted()), DialogProcessSlump_CurveTypeSelect, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), DialogProcessSlump_CurveTypeSelect, SLOT(reject()));

        QMetaObject::connectSlotsByName(DialogProcessSlump_CurveTypeSelect);
    } // setupUi

    void retranslateUi(QDialog *DialogProcessSlump_CurveTypeSelect)
    {
        DialogProcessSlump_CurveTypeSelect->setWindowTitle(QCoreApplication::translate("DialogProcessSlump_CurveTypeSelect", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("DialogProcessSlump_CurveTypeSelect", "\320\237\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213 \320\270\321\201\320\277\320\276\320\273\321\214\320\267\320\276\320\262\320\260\320\275\320\270\321\217 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260 \320\262 \320\276\320\261\321\200\320\260\320\261\320\276\321\202\320\272\320\265", nullptr));
        grpSoakType->setTitle(QCoreApplication::translate("DialogProcessSlump_CurveTypeSelect", "\320\230\321\201\320\277\320\276\320\273\321\214\320\267\320\276\320\262\320\260\321\202\321\214 \320\277\321\200\320\270 \321\200\320\260\321\201\321\207\321\221\321\202\320\265 \320\272\320\260\320\272 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202:", nullptr));
        rbtSoakAtEnd->setText(QCoreApplication::translate("DialogProcessSlump_CurveTypeSelect", " \321\201 \320\267\320\260\320\274\320\260\321\207\320\270\320\262\320\260\320\275\320\270\320\265\320\274 \320\275\320\260 \320\277\320\276\321\201\320\273\320\265\320\264\320\275\320\265\320\271 \321\201\321\202\321\203\320\277\320\265\320\275\320\270", nullptr));
        rbtSoakAtBegin->setText(QCoreApplication::translate("DialogProcessSlump_CurveTypeSelect", "\321\201 \320\277\321\200\320\265\320\264\320\262\320\260\321\200\320\270\321\202\320\265\320\273\321\214\320\275\321\213\320\274 \320\267\320\260\320\274\320\260\321\207\320\270\320\262\320\260\320\275\320\270\320\265\320\274", nullptr));
        rbtSoakCombined->setText(QCoreApplication::translate("DialogProcessSlump_CurveTypeSelect", "\321\201 \"\320\272\320\276\320\274\320\261\320\270\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\275\321\213\320\274 \320\267\320\260\320\274\320\260\321\207\320\270\320\262\320\260\320\275\320\270\320\265\320\274\"", nullptr));
        rbtSoakPartial->setText(QCoreApplication::translate("DialogProcessSlump_CurveTypeSelect", "\321\201 \321\207\320\260\321\201\321\202\320\270\321\207\320\275\321\213\320\274 \320\277\321\200\320\265\320\264\320\262. \320\267\320\260\320\274\320\260\321\207\320\270\320\262\320\260\320\275\320\270\320\265\320\274 \320\270 \320\264\320\276\321\203\320\262\320\273\320\260\320\266\320\275\320\265\320\275\320\270\320\265\320\274 \320\275\320\260 \320\277\320\276\321\201\320\273. \321\201\321\202\321\203\320\277\320\265\320\275\320\270", nullptr));
        grpAddParams->setTitle(QCoreApplication::translate("DialogProcessSlump_CurveTypeSelect", "\320\224\320\276\320\277. \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DialogProcessSlump_CurveTypeSelect: public Ui_DialogProcessSlump_CurveTypeSelect {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_PROCESSSLUMP_CURVETYPESELECT_H
