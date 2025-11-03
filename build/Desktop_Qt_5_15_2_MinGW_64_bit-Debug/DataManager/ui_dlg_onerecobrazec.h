/********************************************************************************
** Form generated from reading UI file 'dlg_onerecobrazec.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_ONERECOBRAZEC_H
#define UI_DLG_ONERECOBRAZEC_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_DBOneRecDialogObrazec
{
public:
    QGridLayout *gridLayout_2;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label;
    QLabel *lblMainTitle;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_8;
    QHBoxLayout *horizontalLayout_4;
    QLabel *lblTitleObjectID;
    QLabel *lblObjectID;
    QSpacerItem *horizontalSpacer_2;
    QLabel *lblTitleObjectName;
    QLabel *lblObjectName;
    QSpacerItem *horizontalSpacer_4;
    QHBoxLayout *horizontalLayout_5;
    QLabel *lblTitleObjectDescription;
    QLabel *lblObjectDescription;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout;
    QLabel *lblTitleID;
    QLabel *lblID;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_9;
    QLabel *lblTitleSkvazhinaID;
    QLabel *lblSkvazhinaID;
    QSpacerItem *horizontalSpacer_7;
    QLabel *lblSkvazhinaName;
    QLabel *lblTitleSkvazhinaName;
    QSpacerItem *horizontalSpacer_8;
    QHBoxLayout *horizontalLayout_8;
    QLabel *lblTitleProbaID;
    QLabel *lblProbaID;
    QSpacerItem *horizontalSpacer_6;
    QLabel *lblTitleProbaName;
    QLabel *lblProbaName;
    QSpacerItem *horizontalSpacer_15;
    QLabel *lblTitleProbaDeep;
    QLabel *lblProbaDeep;
    QHBoxLayout *horizontalLayout_2;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout;
    QLabel *lblTitleExperimentDate;
    QSpacerItem *horizontalSpacer_9;
    QSpinBox *spnOrazecNo;
    QLabel *lblTitleExperimentDate_2;
    QSpacerItem *horizontalSpacer_10;
    QLabel *lblTitleExperimentType;
    QLineEdit *edtDescription;
    QComboBox *cmbExperimentType;
    QLabel *lblTitleOrazecNo;
    QLabel *lblTitleDescription;
    QLabel *lblTitleExperimentDate_3;
    QDateTimeEdit *edtExperimentDate;
    QDoubleSpinBox *spnDiameter;
    QDoubleSpinBox *spnHeight;
    QHBoxLayout *horizontalLayout_7;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *btnClose;
    QPushButton *btnOk;
    QPushButton *btnCancel;

    void setupUi(QDialog *DBOneRecDialogObrazec)
    {
        if (DBOneRecDialogObrazec->objectName().isEmpty())
            DBOneRecDialogObrazec->setObjectName(QString::fromUtf8("DBOneRecDialogObrazec"));
        DBOneRecDialogObrazec->resize(571, 403);
        gridLayout_2 = new QGridLayout(DBOneRecDialogObrazec);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label = new QLabel(DBOneRecDialogObrazec);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);
        label->setMaximumSize(QSize(40, 40));
        label->setPixmap(QPixmap(QString::fromUtf8(":/ProbaSelect/SRC/PICS/obrazec_m.png")));
        label->setScaledContents(true);

        horizontalLayout_6->addWidget(label);

        lblMainTitle = new QLabel(DBOneRecDialogObrazec);
        lblMainTitle->setObjectName(QString::fromUtf8("lblMainTitle"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(lblMainTitle->sizePolicy().hasHeightForWidth());
        lblMainTitle->setSizePolicy(sizePolicy1);
        lblMainTitle->setLayoutDirection(Qt::LeftToRight);
        lblMainTitle->setAlignment(Qt::AlignCenter);

        horizontalLayout_6->addWidget(lblMainTitle);


        verticalLayout->addLayout(horizontalLayout_6);

        groupBox = new QGroupBox(DBOneRecDialogObrazec);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_8 = new QGridLayout(groupBox);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_4->setContentsMargins(-1, 0, -1, 0);
        lblTitleObjectID = new QLabel(groupBox);
        lblTitleObjectID->setObjectName(QString::fromUtf8("lblTitleObjectID"));
        sizePolicy1.setHeightForWidth(lblTitleObjectID->sizePolicy().hasHeightForWidth());
        lblTitleObjectID->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblTitleObjectID);

        lblObjectID = new QLabel(groupBox);
        lblObjectID->setObjectName(QString::fromUtf8("lblObjectID"));
        sizePolicy1.setHeightForWidth(lblObjectID->sizePolicy().hasHeightForWidth());
        lblObjectID->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblObjectID);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        lblTitleObjectName = new QLabel(groupBox);
        lblTitleObjectName->setObjectName(QString::fromUtf8("lblTitleObjectName"));
        sizePolicy1.setHeightForWidth(lblTitleObjectName->sizePolicy().hasHeightForWidth());
        lblTitleObjectName->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblTitleObjectName);

        lblObjectName = new QLabel(groupBox);
        lblObjectName->setObjectName(QString::fromUtf8("lblObjectName"));
        sizePolicy1.setHeightForWidth(lblObjectName->sizePolicy().hasHeightForWidth());
        lblObjectName->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblObjectName);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        gridLayout_8->addLayout(horizontalLayout_4, 3, 0, 1, 1);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_5->setContentsMargins(-1, 0, -1, 0);
        lblTitleObjectDescription = new QLabel(groupBox);
        lblTitleObjectDescription->setObjectName(QString::fromUtf8("lblTitleObjectDescription"));

        horizontalLayout_5->addWidget(lblTitleObjectDescription);

        lblObjectDescription = new QLabel(groupBox);
        lblObjectDescription->setObjectName(QString::fromUtf8("lblObjectDescription"));

        horizontalLayout_5->addWidget(lblObjectDescription);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_3);


        gridLayout_8->addLayout(horizontalLayout_5, 4, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout->setContentsMargins(-1, 0, -1, 0);
        lblTitleID = new QLabel(groupBox);
        lblTitleID->setObjectName(QString::fromUtf8("lblTitleID"));
        sizePolicy1.setHeightForWidth(lblTitleID->sizePolicy().hasHeightForWidth());
        lblTitleID->setSizePolicy(sizePolicy1);

        horizontalLayout->addWidget(lblTitleID);

        lblID = new QLabel(groupBox);
        lblID->setObjectName(QString::fromUtf8("lblID"));
        sizePolicy1.setHeightForWidth(lblID->sizePolicy().hasHeightForWidth());
        lblID->setSizePolicy(sizePolicy1);

        horizontalLayout->addWidget(lblID);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        gridLayout_8->addLayout(horizontalLayout, 2, 0, 1, 1);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setSpacing(6);
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        horizontalLayout_9->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_9->setContentsMargins(-1, 0, -1, 0);
        lblTitleSkvazhinaID = new QLabel(groupBox);
        lblTitleSkvazhinaID->setObjectName(QString::fromUtf8("lblTitleSkvazhinaID"));
        sizePolicy1.setHeightForWidth(lblTitleSkvazhinaID->sizePolicy().hasHeightForWidth());
        lblTitleSkvazhinaID->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblTitleSkvazhinaID);

        lblSkvazhinaID = new QLabel(groupBox);
        lblSkvazhinaID->setObjectName(QString::fromUtf8("lblSkvazhinaID"));
        sizePolicy1.setHeightForWidth(lblSkvazhinaID->sizePolicy().hasHeightForWidth());
        lblSkvazhinaID->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblSkvazhinaID);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_7);

        lblSkvazhinaName = new QLabel(groupBox);
        lblSkvazhinaName->setObjectName(QString::fromUtf8("lblSkvazhinaName"));
        sizePolicy1.setHeightForWidth(lblSkvazhinaName->sizePolicy().hasHeightForWidth());
        lblSkvazhinaName->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblSkvazhinaName);

        lblTitleSkvazhinaName = new QLabel(groupBox);
        lblTitleSkvazhinaName->setObjectName(QString::fromUtf8("lblTitleSkvazhinaName"));
        sizePolicy1.setHeightForWidth(lblTitleSkvazhinaName->sizePolicy().hasHeightForWidth());
        lblTitleSkvazhinaName->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblTitleSkvazhinaName);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_8);


        gridLayout_8->addLayout(horizontalLayout_9, 5, 0, 1, 1);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        horizontalLayout_8->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_8->setContentsMargins(-1, 0, -1, 0);
        lblTitleProbaID = new QLabel(groupBox);
        lblTitleProbaID->setObjectName(QString::fromUtf8("lblTitleProbaID"));
        sizePolicy1.setHeightForWidth(lblTitleProbaID->sizePolicy().hasHeightForWidth());
        lblTitleProbaID->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblTitleProbaID);

        lblProbaID = new QLabel(groupBox);
        lblProbaID->setObjectName(QString::fromUtf8("lblProbaID"));
        sizePolicy1.setHeightForWidth(lblProbaID->sizePolicy().hasHeightForWidth());
        lblProbaID->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblProbaID);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_6);

        lblTitleProbaName = new QLabel(groupBox);
        lblTitleProbaName->setObjectName(QString::fromUtf8("lblTitleProbaName"));
        sizePolicy1.setHeightForWidth(lblTitleProbaName->sizePolicy().hasHeightForWidth());
        lblTitleProbaName->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblTitleProbaName);

        lblProbaName = new QLabel(groupBox);
        lblProbaName->setObjectName(QString::fromUtf8("lblProbaName"));
        sizePolicy1.setHeightForWidth(lblProbaName->sizePolicy().hasHeightForWidth());
        lblProbaName->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblProbaName);

        horizontalSpacer_15 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_15);

        lblTitleProbaDeep = new QLabel(groupBox);
        lblTitleProbaDeep->setObjectName(QString::fromUtf8("lblTitleProbaDeep"));
        sizePolicy1.setHeightForWidth(lblTitleProbaDeep->sizePolicy().hasHeightForWidth());
        lblTitleProbaDeep->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblTitleProbaDeep);

        lblProbaDeep = new QLabel(groupBox);
        lblProbaDeep->setObjectName(QString::fromUtf8("lblProbaDeep"));
        sizePolicy1.setHeightForWidth(lblProbaDeep->sizePolicy().hasHeightForWidth());
        lblProbaDeep->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblProbaDeep);


        gridLayout_8->addLayout(horizontalLayout_8, 6, 0, 1, 1);


        verticalLayout->addWidget(groupBox);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        groupBox_2 = new QGroupBox(DBOneRecDialogObrazec);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout = new QGridLayout(groupBox_2);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        lblTitleExperimentDate = new QLabel(groupBox_2);
        lblTitleExperimentDate->setObjectName(QString::fromUtf8("lblTitleExperimentDate"));

        gridLayout->addWidget(lblTitleExperimentDate, 1, 0, 1, 1);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_9, 0, 3, 1, 1);

        spnOrazecNo = new QSpinBox(groupBox_2);
        spnOrazecNo->setObjectName(QString::fromUtf8("spnOrazecNo"));

        gridLayout->addWidget(spnOrazecNo, 0, 1, 1, 1);

        lblTitleExperimentDate_2 = new QLabel(groupBox_2);
        lblTitleExperimentDate_2->setObjectName(QString::fromUtf8("lblTitleExperimentDate_2"));

        gridLayout->addWidget(lblTitleExperimentDate_2, 2, 0, 1, 1);

        horizontalSpacer_10 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_10, 0, 7, 1, 1);

        lblTitleExperimentType = new QLabel(groupBox_2);
        lblTitleExperimentType->setObjectName(QString::fromUtf8("lblTitleExperimentType"));

        gridLayout->addWidget(lblTitleExperimentType, 0, 4, 1, 1);

        edtDescription = new QLineEdit(groupBox_2);
        edtDescription->setObjectName(QString::fromUtf8("edtDescription"));

        gridLayout->addWidget(edtDescription, 3, 1, 1, 7);

        cmbExperimentType = new QComboBox(groupBox_2);
        cmbExperimentType->addItem(QString());
        cmbExperimentType->addItem(QString());
        cmbExperimentType->addItem(QString());
        cmbExperimentType->setObjectName(QString::fromUtf8("cmbExperimentType"));

        gridLayout->addWidget(cmbExperimentType, 0, 6, 1, 1);

        lblTitleOrazecNo = new QLabel(groupBox_2);
        lblTitleOrazecNo->setObjectName(QString::fromUtf8("lblTitleOrazecNo"));

        gridLayout->addWidget(lblTitleOrazecNo, 0, 0, 1, 1);

        lblTitleDescription = new QLabel(groupBox_2);
        lblTitleDescription->setObjectName(QString::fromUtf8("lblTitleDescription"));

        gridLayout->addWidget(lblTitleDescription, 3, 0, 1, 1);

        lblTitleExperimentDate_3 = new QLabel(groupBox_2);
        lblTitleExperimentDate_3->setObjectName(QString::fromUtf8("lblTitleExperimentDate_3"));

        gridLayout->addWidget(lblTitleExperimentDate_3, 2, 4, 1, 1);

        edtExperimentDate = new QDateTimeEdit(groupBox_2);
        edtExperimentDate->setObjectName(QString::fromUtf8("edtExperimentDate"));

        gridLayout->addWidget(edtExperimentDate, 1, 1, 1, 1);

        spnDiameter = new QDoubleSpinBox(groupBox_2);
        spnDiameter->setObjectName(QString::fromUtf8("spnDiameter"));
        spnDiameter->setMaximum(99999.990000000005239);

        gridLayout->addWidget(spnDiameter, 2, 1, 1, 1);

        spnHeight = new QDoubleSpinBox(groupBox_2);
        spnHeight->setObjectName(QString::fromUtf8("spnHeight"));
        spnHeight->setMaximum(99999.990000000005239);

        gridLayout->addWidget(spnHeight, 2, 6, 1, 1);


        horizontalLayout_2->addWidget(groupBox_2);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_5);

        btnClose = new QPushButton(DBOneRecDialogObrazec);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/exit_5g.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnClose->setIcon(icon);

        horizontalLayout_7->addWidget(btnClose);

        btnOk = new QPushButton(DBOneRecDialogObrazec);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Ok_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnOk->setIcon(icon1);

        horizontalLayout_7->addWidget(btnOk);

        btnCancel = new QPushButton(DBOneRecDialogObrazec);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/PICS/Cancel.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCancel->setIcon(icon2);

        horizontalLayout_7->addWidget(btnCancel);


        verticalLayout->addLayout(horizontalLayout_7);

        verticalLayout->setStretch(2, 1);

        gridLayout_2->addLayout(verticalLayout, 0, 0, 1, 1);


        retranslateUi(DBOneRecDialogObrazec);
        QObject::connect(btnClose, SIGNAL(clicked()), DBOneRecDialogObrazec, SLOT(close()));
        QObject::connect(btnCancel, SIGNAL(clicked()), DBOneRecDialogObrazec, SLOT(reject()));
        QObject::connect(btnOk, SIGNAL(clicked()), DBOneRecDialogObrazec, SLOT(accept()));

        btnClose->setDefault(false);
        btnOk->setDefault(false);
        btnCancel->setDefault(false);


        QMetaObject::connectSlotsByName(DBOneRecDialogObrazec);
    } // setupUi

    void retranslateUi(QDialog *DBOneRecDialogObrazec)
    {
        DBOneRecDialogObrazec->setWindowTitle(QCoreApplication::translate("DBOneRecDialogObrazec", "Dialog", nullptr));
        label->setText(QString());
        lblMainTitle->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        groupBox->setTitle(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\236\320\261\321\211\320\270\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        lblTitleObjectID->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "ID \320\236\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectID->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        lblTitleObjectName->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\236\320\261\321\212\320\265\320\272\321\202", nullptr));
        lblObjectName->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        lblTitleObjectDescription->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \320\276\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectDescription->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        lblTitleID->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "ID", nullptr));
        lblID->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        lblTitleSkvazhinaID->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "ID \320\241\320\272\320\262\320\260\320\266\320\270\320\275\321\213", nullptr));
        lblSkvazhinaID->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        lblSkvazhinaName->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        lblTitleSkvazhinaName->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260", nullptr));
        lblTitleProbaID->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "ID \320\274\320\276\320\275\320\276\320\273\320\270\321\202\320\260", nullptr));
        lblProbaID->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        lblTitleProbaName->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\233\320\260\320\261\320\276\321\200.\342\204\226 \320\274\320\276\320\275\320\276\320\273\320\270\321\202\320\260", nullptr));
        lblProbaName->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        lblTitleProbaDeep->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\223\320\273\321\203\320\261\320\270\320\275\320\260 \320\276\321\202\320\261\320\276\321\200\320\260 \320\276\320\261\321\200\320\260\320\267\321\206\320\260 (\320\274)", nullptr));
        lblProbaDeep->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "TextLabel", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\224\320\260\320\275\320\275\321\213\320\265 \320\276\320\261\321\200\320\260\320\267\321\206\320\260", nullptr));
        lblTitleExperimentDate->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\224\320\260\321\202\320\260 \320\262\321\213\321\200\320\265\320\267\320\272\320\270", nullptr));
        lblTitleExperimentDate_2->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\224\320\270\320\260\320\274\320\265\321\202\321\200 (\320\274\320\274)", nullptr));
        lblTitleExperimentType->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\242\320\270\320\277 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        cmbExperimentType->setItemText(0, QCoreApplication::translate("DBOneRecDialogObrazec", "\320\242\321\200\321\221\321\205\320\276\321\201\320\275\320\276\320\265 \321\201\320\266\320\260\321\202\320\270\320\265", nullptr));
        cmbExperimentType->setItemText(1, QCoreApplication::translate("DBOneRecDialogObrazec", "\320\232\320\276\320\274\320\277\321\200\320\265\321\201\321\201\320\270\320\276\320\275\320\275\320\276\320\265 \321\201\320\266\320\260\321\202\320\270\320\265", nullptr));
        cmbExperimentType->setItemText(2, QCoreApplication::translate("DBOneRecDialogObrazec", "\320\236\320\264\320\275\320\276\320\277\320\273\320\276\321\201\320\272\320\276\321\201\321\202\320\275\320\276\320\271 \321\201\321\200\320\265\320\267", nullptr));

        lblTitleOrazecNo->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\342\204\226 \320\276\320\261\321\200\320\260\320\267\321\206\320\260", nullptr));
        lblTitleDescription->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\237\320\276\321\217\321\201\320\275\320\265\320\275\320\270\321\217", nullptr));
        lblTitleExperimentDate_3->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\222\321\213\321\201\320\276\321\202\320\260 (\320\274\320\274)", nullptr));
        btnClose->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
        btnOk->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "Ok", nullptr));
        btnCancel->setText(QCoreApplication::translate("DBOneRecDialogObrazec", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DBOneRecDialogObrazec: public Ui_DBOneRecDialogObrazec {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_ONERECOBRAZEC_H
