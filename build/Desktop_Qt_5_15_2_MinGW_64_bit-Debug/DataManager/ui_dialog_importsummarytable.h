/********************************************************************************
** Form generated from reading UI file 'dialog_importsummarytable.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DIALOG_IMPORTSUMMARYTABLE_H
#define UI_DIALOG_IMPORTSUMMARYTABLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_Dialog_importSummaryTable
{
public:
    QGridLayout *gridLayout;
    QTableWidget *tableWidget;
    QDialogButtonBox *buttonBox;
    QLabel *label;
    QLabel *label_info;
    QPushButton *pushButtonSave;
    QPushButton *pushButtonLoad;

    void setupUi(QDialog *Dialog_importSummaryTable)
    {
        if (Dialog_importSummaryTable->objectName().isEmpty())
            Dialog_importSummaryTable->setObjectName(QString::fromUtf8("Dialog_importSummaryTable"));
        Dialog_importSummaryTable->resize(530, 540);
        gridLayout = new QGridLayout(Dialog_importSummaryTable);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        tableWidget = new QTableWidget(Dialog_importSummaryTable);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        gridLayout->addWidget(tableWidget, 2, 0, 1, 3);

        buttonBox = new QDialogButtonBox(Dialog_importSummaryTable);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout->addWidget(buttonBox, 3, 2, 1, 1);

        label = new QLabel(Dialog_importSummaryTable);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label, 0, 0, 1, 3);

        label_info = new QLabel(Dialog_importSummaryTable);
        label_info->setObjectName(QString::fromUtf8("label_info"));

        gridLayout->addWidget(label_info, 1, 0, 1, 3);

        pushButtonSave = new QPushButton(Dialog_importSummaryTable);
        pushButtonSave->setObjectName(QString::fromUtf8("pushButtonSave"));

        gridLayout->addWidget(pushButtonSave, 3, 0, 1, 1);

        pushButtonLoad = new QPushButton(Dialog_importSummaryTable);
        pushButtonLoad->setObjectName(QString::fromUtf8("pushButtonLoad"));

        gridLayout->addWidget(pushButtonLoad, 3, 1, 1, 1);


        retranslateUi(Dialog_importSummaryTable);
        QObject::connect(buttonBox, SIGNAL(accepted()), Dialog_importSummaryTable, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), Dialog_importSummaryTable, SLOT(reject()));

        QMetaObject::connectSlotsByName(Dialog_importSummaryTable);
    } // setupUi

    void retranslateUi(QDialog *Dialog_importSummaryTable)
    {
        Dialog_importSummaryTable->setWindowTitle(QCoreApplication::translate("Dialog_importSummaryTable", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("Dialog_importSummaryTable", "\320\222\320\262\320\276\320\264 \320\264\320\260\320\275\320\275\321\213\321\205 \320\270\320\267 Excel", nullptr));
        label_info->setText(QCoreApplication::translate("Dialog_importSummaryTable", "TextLabel", nullptr));
        pushButtonSave->setText(QCoreApplication::translate("Dialog_importSummaryTable", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214 \320\272\320\276\320\277\320\270\321\216 \320\275\320\260\321\201\321\202\321\200\320\276\320\265\320\272", nullptr));
        pushButtonLoad->setText(QCoreApplication::translate("Dialog_importSummaryTable", "\320\227\320\260\320\263\321\200\321\203\320\267\320\270\321\202\321\214 \320\275\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Dialog_importSummaryTable: public Ui_Dialog_importSummaryTable {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DIALOG_IMPORTSUMMARYTABLE_H
