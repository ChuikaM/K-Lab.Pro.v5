/********************************************************************************
** Form generated from reading UI file 'dlg_reportparamsfileformat.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_REPORTPARAMSFILEFORMAT_H
#define UI_DLG_REPORTPARAMSFILEFORMAT_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QToolButton>

QT_BEGIN_NAMESPACE

class Ui_TDialog_ReportParamsFileFormat
{
public:
    QGridLayout *gridLayout_2;
    QFrame *frame;
    QGridLayout *gridLayout_3;
    QRadioButton *rbtMSWord;
    QRadioButton *rbtPdf;
    QGroupBox *grpMSWord;
    QGridLayout *gridLayout;
    QPushButton *btnMSWord;
    QLineEdit *edtMSWord;
    QToolButton *btnMSWord_EditTags;
    QRadioButton *rbtMSExcel;
    QGroupBox *grpMSExcel;
    QGridLayout *gridLayout_4;
    QPushButton *btnMSExcel;
    QLineEdit *edtMSExcel;
    QToolButton *btnMSExcel_EditTags;
    QDialogButtonBox *buttonBox;
    QLabel *label;

    void setupUi(QDialog *TDialog_ReportParamsFileFormat)
    {
        if (TDialog_ReportParamsFileFormat->objectName().isEmpty())
            TDialog_ReportParamsFileFormat->setObjectName(QString::fromUtf8("TDialog_ReportParamsFileFormat"));
        TDialog_ReportParamsFileFormat->resize(453, 240);
        gridLayout_2 = new QGridLayout(TDialog_ReportParamsFileFormat);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        frame = new QFrame(TDialog_ReportParamsFileFormat);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setFrameShape(QFrame::Panel);
        frame->setFrameShadow(QFrame::Raised);
        gridLayout_3 = new QGridLayout(frame);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        rbtMSWord = new QRadioButton(frame);
        rbtMSWord->setObjectName(QString::fromUtf8("rbtMSWord"));

        gridLayout_3->addWidget(rbtMSWord, 1, 0, 1, 1);

        rbtPdf = new QRadioButton(frame);
        rbtPdf->setObjectName(QString::fromUtf8("rbtPdf"));

        gridLayout_3->addWidget(rbtPdf, 0, 0, 1, 1);

        grpMSWord = new QGroupBox(frame);
        grpMSWord->setObjectName(QString::fromUtf8("grpMSWord"));
        gridLayout = new QGridLayout(grpMSWord);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        btnMSWord = new QPushButton(grpMSWord);
        btnMSWord->setObjectName(QString::fromUtf8("btnMSWord"));

        gridLayout->addWidget(btnMSWord, 0, 1, 1, 1);

        edtMSWord = new QLineEdit(grpMSWord);
        edtMSWord->setObjectName(QString::fromUtf8("edtMSWord"));

        gridLayout->addWidget(edtMSWord, 0, 0, 1, 1);

        btnMSWord_EditTags = new QToolButton(grpMSWord);
        btnMSWord_EditTags->setObjectName(QString::fromUtf8("btnMSWord_EditTags"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/Edit_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnMSWord_EditTags->setIcon(icon);
        btnMSWord_EditTags->setIconSize(QSize(20, 20));
        btnMSWord_EditTags->setPopupMode(QToolButton::DelayedPopup);
        btnMSWord_EditTags->setToolButtonStyle(Qt::ToolButtonIconOnly);
        btnMSWord_EditTags->setAutoRaise(true);

        gridLayout->addWidget(btnMSWord_EditTags, 0, 2, 1, 1);


        gridLayout_3->addWidget(grpMSWord, 1, 1, 1, 1);

        rbtMSExcel = new QRadioButton(frame);
        rbtMSExcel->setObjectName(QString::fromUtf8("rbtMSExcel"));

        gridLayout_3->addWidget(rbtMSExcel, 2, 0, 1, 1);

        grpMSExcel = new QGroupBox(frame);
        grpMSExcel->setObjectName(QString::fromUtf8("grpMSExcel"));
        gridLayout_4 = new QGridLayout(grpMSExcel);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        btnMSExcel = new QPushButton(grpMSExcel);
        btnMSExcel->setObjectName(QString::fromUtf8("btnMSExcel"));

        gridLayout_4->addWidget(btnMSExcel, 0, 1, 1, 1);

        edtMSExcel = new QLineEdit(grpMSExcel);
        edtMSExcel->setObjectName(QString::fromUtf8("edtMSExcel"));

        gridLayout_4->addWidget(edtMSExcel, 0, 0, 1, 1);

        btnMSExcel_EditTags = new QToolButton(grpMSExcel);
        btnMSExcel_EditTags->setObjectName(QString::fromUtf8("btnMSExcel_EditTags"));
        btnMSExcel_EditTags->setIcon(icon);
        btnMSExcel_EditTags->setIconSize(QSize(20, 20));
        btnMSExcel_EditTags->setAutoRaise(true);

        gridLayout_4->addWidget(btnMSExcel_EditTags, 0, 2, 1, 1);


        gridLayout_3->addWidget(grpMSExcel, 2, 1, 1, 1);


        gridLayout_2->addWidget(frame, 1, 0, 1, 2);

        buttonBox = new QDialogButtonBox(TDialog_ReportParamsFileFormat);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout_2->addWidget(buttonBox, 2, 0, 1, 2);

        label = new QLabel(TDialog_ReportParamsFileFormat);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label, 0, 0, 1, 2);


        retranslateUi(TDialog_ReportParamsFileFormat);
        QObject::connect(buttonBox, SIGNAL(accepted()), TDialog_ReportParamsFileFormat, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), TDialog_ReportParamsFileFormat, SLOT(reject()));

        QMetaObject::connectSlotsByName(TDialog_ReportParamsFileFormat);
    } // setupUi

    void retranslateUi(QDialog *TDialog_ReportParamsFileFormat)
    {
        TDialog_ReportParamsFileFormat->setWindowTitle(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "Dialog", nullptr));
        rbtMSWord->setText(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "MS Word", nullptr));
        rbtPdf->setText(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "pdf", nullptr));
        grpMSWord->setTitle(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "\320\244\320\260\320\271\320\273 \321\210\320\260\320\261\320\273\320\276\320\275\320\260", nullptr));
        btnMSWord->setText(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "...", nullptr));
        btnMSWord_EditTags->setText(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "...", "\320\237\321\200\320\260\320\262\320\272\320\260 \321\204\320\260\320\271\320\273\320\260 \321\210\320\260\320\261\320\273\320\276\320\275\320\260"));
        rbtMSExcel->setText(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "MS Excel", nullptr));
        grpMSExcel->setTitle(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "\320\244\320\260\320\271\320\273 \321\210\320\260\320\261\320\273\320\276\320\275\320\260", nullptr));
        btnMSExcel->setText(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "...", nullptr));
        btnMSExcel_EditTags->setText(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "...", "\320\237\321\200\320\260\320\262\320\272\320\260 \321\204\320\260\320\271\320\273\320\260 \321\210\320\260\320\261\320\273\320\276\320\275\320\260"));
        label->setText(QCoreApplication::translate("TDialog_ReportParamsFileFormat", "\320\244\320\276\321\200\320\274\320\260\321\202 \320\262\321\213\321\205\320\276\320\264\320\275\320\276\320\263\320\276 \321\204\320\260\320\271\320\273\320\260 \320\276\321\202\321\207\321\221\321\202\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TDialog_ReportParamsFileFormat: public Ui_TDialog_ReportParamsFileFormat {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_REPORTPARAMSFILEFORMAT_H
