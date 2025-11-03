/********************************************************************************
** Form generated from reading UI file 'dlg_exp_fromtable_cmprs.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_EXP_FROMTABLE_CMPRS_H
#define UI_DLG_EXP_FROMTABLE_CMPRS_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_Dialog_ExpFromTable_Cmprs
{
public:
    QGridLayout *gridLayout;
    QDialogButtonBox *buttonBox;
    QPushButton *btnDelRows;
    QTableWidget *tableWidget;
    QLabel *label;

    void setupUi(QDialog *Dialog_ExpFromTable_Cmprs)
    {
        if (Dialog_ExpFromTable_Cmprs->objectName().isEmpty())
            Dialog_ExpFromTable_Cmprs->setObjectName(QString::fromUtf8("Dialog_ExpFromTable_Cmprs"));
        Dialog_ExpFromTable_Cmprs->resize(530, 540);
        gridLayout = new QGridLayout(Dialog_ExpFromTable_Cmprs);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        buttonBox = new QDialogButtonBox(Dialog_ExpFromTable_Cmprs);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout->addWidget(buttonBox, 2, 1, 1, 1);

        btnDelRows = new QPushButton(Dialog_ExpFromTable_Cmprs);
        btnDelRows->setObjectName(QString::fromUtf8("btnDelRows"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/Del_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDelRows->setIcon(icon);
        btnDelRows->setIconSize(QSize(20, 20));

        gridLayout->addWidget(btnDelRows, 2, 0, 1, 1);

        tableWidget = new QTableWidget(Dialog_ExpFromTable_Cmprs);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        gridLayout->addWidget(tableWidget, 1, 0, 1, 2);

        label = new QLabel(Dialog_ExpFromTable_Cmprs);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label, 0, 0, 1, 2);


        retranslateUi(Dialog_ExpFromTable_Cmprs);
        QObject::connect(buttonBox, SIGNAL(accepted()), Dialog_ExpFromTable_Cmprs, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), Dialog_ExpFromTable_Cmprs, SLOT(reject()));

        QMetaObject::connectSlotsByName(Dialog_ExpFromTable_Cmprs);
    } // setupUi

    void retranslateUi(QDialog *Dialog_ExpFromTable_Cmprs)
    {
        Dialog_ExpFromTable_Cmprs->setWindowTitle(QCoreApplication::translate("Dialog_ExpFromTable_Cmprs", "Dialog", nullptr));
        btnDelRows->setText(QCoreApplication::translate("Dialog_ExpFromTable_Cmprs", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \320\262\321\213\320\264\320\265\320\273\320\265\320\275\320\275\321\213\320\265 \321\201\321\202\321\200\320\276\320\272\320\270", nullptr));
        label->setText(QCoreApplication::translate("Dialog_ExpFromTable_Cmprs", "\320\242\320\265\321\201\321\202\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265 \320\262\320\262\320\276\320\264\320\260 \320\277\321\200\320\276\320\270\320\267\320\262\320\276\320\273\321\214\320\275\321\213\321\205 \320\264\320\260\320\275\320\275\321\213\321\205 \320\270\320\267 Excel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Dialog_ExpFromTable_Cmprs: public Ui_Dialog_ExpFromTable_Cmprs {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_EXP_FROMTABLE_CMPRS_H
