/********************************************************************************
** Form generated from reading UI file 'dlg_metadataprs3_sigma3question.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_METADATAPRS3_SIGMA3QUESTION_H
#define UI_DLG_METADATAPRS3_SIGMA3QUESTION_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_DialogMetaDataPrs3_Sigma3Question
{
public:
    QGridLayout *gridLayout_2;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QRadioButton *rbtRecalcDeviator;
    QSpacerItem *verticalSpacer_3;
    QRadioButton *rbtCancel;
    QRadioButton *rbtRecalcSigma1;
    QSpacerItem *verticalSpacer_2;
    QSpacerItem *verticalSpacer;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label_2;
    QLabel *label;
    QLabel *label_3;
    QLabel *label_4;
    QSpacerItem *verticalSpacer_4;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *DialogMetaDataPrs3_Sigma3Question)
    {
        if (DialogMetaDataPrs3_Sigma3Question->objectName().isEmpty())
            DialogMetaDataPrs3_Sigma3Question->setObjectName(QString::fromUtf8("DialogMetaDataPrs3_Sigma3Question"));
        DialogMetaDataPrs3_Sigma3Question->resize(447, 291);
        gridLayout_2 = new QGridLayout(DialogMetaDataPrs3_Sigma3Question);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        groupBox = new QGroupBox(DialogMetaDataPrs3_Sigma3Question);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        rbtRecalcDeviator = new QRadioButton(groupBox);
        rbtRecalcDeviator->setObjectName(QString::fromUtf8("rbtRecalcDeviator"));

        gridLayout->addWidget(rbtRecalcDeviator, 2, 0, 1, 1);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer_3, 7, 0, 1, 1);

        rbtCancel = new QRadioButton(groupBox);
        rbtCancel->setObjectName(QString::fromUtf8("rbtCancel"));

        gridLayout->addWidget(rbtCancel, 6, 0, 1, 1);

        rbtRecalcSigma1 = new QRadioButton(groupBox);
        rbtRecalcSigma1->setObjectName(QString::fromUtf8("rbtRecalcSigma1"));

        gridLayout->addWidget(rbtRecalcSigma1, 4, 0, 1, 1);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer_2, 5, 0, 1, 1);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer, 3, 0, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_2 = new QLabel(groupBox);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout->addWidget(label_2);

        label = new QLabel(groupBox);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout->addWidget(label_3);


        verticalLayout->addLayout(horizontalLayout);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        verticalLayout->addWidget(label_4);


        gridLayout->addLayout(verticalLayout, 0, 0, 1, 1);

        verticalSpacer_4 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer_4, 1, 0, 1, 1);

        gridLayout->setRowStretch(2, 1);

        gridLayout_2->addWidget(groupBox, 0, 0, 1, 1);

        buttonBox = new QDialogButtonBox(DialogMetaDataPrs3_Sigma3Question);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Ok);

        gridLayout_2->addWidget(buttonBox, 1, 0, 1, 1);


        retranslateUi(DialogMetaDataPrs3_Sigma3Question);
        QObject::connect(buttonBox, SIGNAL(accepted()), DialogMetaDataPrs3_Sigma3Question, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), DialogMetaDataPrs3_Sigma3Question, SLOT(reject()));

        QMetaObject::connectSlotsByName(DialogMetaDataPrs3_Sigma3Question);
    } // setupUi

    void retranslateUi(QDialog *DialogMetaDataPrs3_Sigma3Question)
    {
        DialogMetaDataPrs3_Sigma3Question->setWindowTitle(QCoreApplication::translate("DialogMetaDataPrs3_Sigma3Question", "Dialog", nullptr));
        groupBox->setTitle(QString());
        rbtRecalcDeviator->setText(QCoreApplication::translate("DialogMetaDataPrs3_Sigma3Question", "\320\237\321\200\320\270\320\274\320\265\320\275\320\270\321\202\321\214 \320\275\320\276\320\262\320\276\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265 \320\270 \320\277\320\265\321\200\320\265\321\201\321\207\320\270\321\202\320\260\321\202\321\214 \320\262\320\265\320\273\320\270\321\207\320\270\320\275\321\213\n"
"\320\264\320\265\320\262\320\270\320\260\321\202\320\276\321\200\320\260 \320\275\320\260\320\277\321\200\321\217\320\266\320\265\320\275\320\270\320\271 \320\262 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260 \320\277\320\276 \317\2541 \320\270 \317\2543", nullptr));
        rbtCancel->setText(QCoreApplication::translate("DialogMetaDataPrs3_Sigma3Question", "\320\222\320\265\321\200\320\275\321\203\321\202\321\214 \320\277\321\200\320\265\320\266\320\275\320\265\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265 \317\2543", nullptr));
        rbtRecalcSigma1->setText(QCoreApplication::translate("DialogMetaDataPrs3_Sigma3Question", "\320\237\321\200\320\270\320\274\320\265\320\275\320\270\321\202\321\214 \320\275\320\276\320\262\320\276\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265 \320\270 \320\277\320\265\321\200\320\265\321\201\321\207\320\270\321\202\320\260\321\202\321\214 \320\262\320\265\320\273\320\270\321\207\320\270\320\275\321\213\n"
"\317\2541 \320\262 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260 \320\277\320\276 \317\2543 \320\270 \320\264\320\265\320\262\320\270\320\260\321\202\320\276\321\200\321\203 \320\275\320\260\320\277\321\200\321\217\320\266\320\265\320\275\320\270\320\271", nullptr));
        label_2->setText(QCoreApplication::translate("DialogMetaDataPrs3_Sigma3Question", "TextLabel", nullptr));
        label->setText(QCoreApplication::translate("DialogMetaDataPrs3_Sigma3Question", "\320\222\321\213 \320\267\320\260\320\264\320\260\320\273\320\270 \320\275\320\276\320\262\320\276\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265 \317\2543: ", nullptr));
        label_3->setText(QCoreApplication::translate("DialogMetaDataPrs3_Sigma3Question", "\320\272\320\237\320\260", nullptr));
        label_4->setText(QCoreApplication::translate("DialogMetaDataPrs3_Sigma3Question", "\320\237\320\276\320\266\320\260\320\273\321\203\320\271\321\201\321\202\320\260, \320\262\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \321\201\320\277\320\276\321\201\320\276\320\261 \320\265\320\263\320\276 \320\270\321\201\320\277\320\276\320\273\321\214\320\267\320\276\320\262\320\260\320\275\320\270\321\217:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DialogMetaDataPrs3_Sigma3Question: public Ui_DialogMetaDataPrs3_Sigma3Question {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_METADATAPRS3_SIGMA3QUESTION_H
