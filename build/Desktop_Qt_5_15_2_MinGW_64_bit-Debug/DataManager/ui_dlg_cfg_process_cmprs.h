/********************************************************************************
** Form generated from reading UI file 'dlg_cfg_process_cmprs.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_CFG_PROCESS_CMPRS_H
#define UI_DLG_CFG_PROCESS_CMPRS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QRadioButton>

QT_BEGIN_NAMESPACE

class Ui_TDialogCfgProcessCmprs
{
public:
    QGridLayout *gridLayout_2;
    QLabel *label;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QRadioButton *rbtSmoothPPA;
    QRadioButton *rbtSmoothSplInt;
    QCheckBox *chkSmoothSetDefault;
    QRadioButton *rbtSmoothLinear;
    QFrame *line;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *TDialogCfgProcessCmprs)
    {
        if (TDialogCfgProcessCmprs->objectName().isEmpty())
            TDialogCfgProcessCmprs->setObjectName(QString::fromUtf8("TDialogCfgProcessCmprs"));
        TDialogCfgProcessCmprs->resize(342, 201);
        gridLayout_2 = new QGridLayout(TDialogCfgProcessCmprs);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        label = new QLabel(TDialogCfgProcessCmprs);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        groupBox = new QGroupBox(TDialogCfgProcessCmprs);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        rbtSmoothPPA = new QRadioButton(groupBox);
        rbtSmoothPPA->setObjectName(QString::fromUtf8("rbtSmoothPPA"));

        gridLayout->addWidget(rbtSmoothPPA, 1, 0, 1, 1);

        rbtSmoothSplInt = new QRadioButton(groupBox);
        rbtSmoothSplInt->setObjectName(QString::fromUtf8("rbtSmoothSplInt"));

        gridLayout->addWidget(rbtSmoothSplInt, 2, 0, 1, 1);

        chkSmoothSetDefault = new QCheckBox(groupBox);
        chkSmoothSetDefault->setObjectName(QString::fromUtf8("chkSmoothSetDefault"));

        gridLayout->addWidget(chkSmoothSetDefault, 4, 0, 1, 1);

        rbtSmoothLinear = new QRadioButton(groupBox);
        rbtSmoothLinear->setObjectName(QString::fromUtf8("rbtSmoothLinear"));

        gridLayout->addWidget(rbtSmoothLinear, 0, 0, 1, 1);

        line = new QFrame(groupBox);
        line->setObjectName(QString::fromUtf8("line"));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        gridLayout->addWidget(line, 3, 0, 1, 1);


        gridLayout_2->addWidget(groupBox, 1, 0, 1, 1);

        buttonBox = new QDialogButtonBox(TDialogCfgProcessCmprs);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout_2->addWidget(buttonBox, 2, 0, 1, 1);

        gridLayout_2->setRowStretch(1, 1);

        retranslateUi(TDialogCfgProcessCmprs);
        QObject::connect(buttonBox, SIGNAL(accepted()), TDialogCfgProcessCmprs, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), TDialogCfgProcessCmprs, SLOT(reject()));

        QMetaObject::connectSlotsByName(TDialogCfgProcessCmprs);
    } // setupUi

    void retranslateUi(QDialog *TDialogCfgProcessCmprs)
    {
        TDialogCfgProcessCmprs->setWindowTitle(QCoreApplication::translate("TDialogCfgProcessCmprs", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("TDialogCfgProcessCmprs", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \320\276\320\261\321\200\320\260\320\261\320\276\321\202\320\272\320\270 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\276\320\262 \n"
"\320\272\320\276\320\274\320\277\321\200\320\265\321\201\321\201\320\270\320\276\320\275\320\275\320\276\320\263\320\276 \321\201\320\266\320\260\321\202\320\270\321\217", nullptr));
        groupBox->setTitle(QCoreApplication::translate("TDialogCfgProcessCmprs", "\320\241\320\263\320\273\320\260\320\266\320\270\320\262\320\260\320\275\320\270\320\265 \320\272\320\276\320\274\320\277\321\200\320\265\321\201\321\201\320\270\320\276\320\275\320\275\320\276\320\271 \320\272\321\200\320\270\320\262\320\276\320\271", nullptr));
        rbtSmoothPPA->setText(QCoreApplication::translate("TDialogCfgProcessCmprs", "\320\232\321\203\321\201\320\276\321\207\320\275\320\276-\320\277\320\276\320\273\320\270\320\275\320\276\320\274\320\270\320\260\320\273\321\214\320\275\320\276\320\265", nullptr));
        rbtSmoothSplInt->setText(QCoreApplication::translate("TDialogCfgProcessCmprs", "\320\232\321\203\320\261\320\270\321\207\320\265\321\201\320\272\320\270\320\274\320\270 \321\201\320\277\320\273\320\260\320\271\320\275\320\260\320\274\320\270", nullptr));
        chkSmoothSetDefault->setText(QCoreApplication::translate("TDialogCfgProcessCmprs", "\320\230\321\201\320\277\320\276\320\273\321\214\320\267\320\276\320\262\320\260\321\202\321\214  \320\277\320\276 \321\203\320\274\320\276\320\273\321\207\320\260\320\275\320\270\321\216", nullptr));
        rbtSmoothLinear->setText(QCoreApplication::translate("TDialogCfgProcessCmprs", "\320\233\320\270\320\275\320\265\320\271\320\275\320\276\320\265", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TDialogCfgProcessCmprs: public Ui_TDialogCfgProcessCmprs {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_CFG_PROCESS_CMPRS_H
