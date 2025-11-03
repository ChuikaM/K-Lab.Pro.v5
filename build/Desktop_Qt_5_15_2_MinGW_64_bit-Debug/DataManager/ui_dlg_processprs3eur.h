/********************************************************************************
** Form generated from reading UI file 'dlg_processprs3eur.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_PROCESSPRS3EUR_H
#define UI_DLG_PROCESSPRS3EUR_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"
#include "qnumpadspinbox.h"

QT_BEGIN_NAMESPACE

class Ui_DialogProcessPrs3EUR
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_7;
    QPushButton *btnTest1;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *btnClose;
    QPushButton *btnOk;
    QPushButton *btnCancel;
    QHBoxLayout *horizontalLayout_6;
    QToolButton *btnDiagramm0;
    QLabel *label;
    QLabel *lblMainTitle;
    QSplitter *splitter;
    QFrame *horizontalFrame;
    QHBoxLayout *horizontalLayout_13;
    QVBoxLayout *verticalLayout;
    QGroupBox *grpCommonData;
    QGridLayout *gridLayout_8;
    QHBoxLayout *horizontalLayout;
    QLabel *lblTitleID;
    QLabel *lblID;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_5;
    QLabel *lblTitleObjectDescription;
    QLabel *lblObjectDescription;
    QSpacerItem *horizontalSpacer_3;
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
    QHBoxLayout *horizontalLayout_4;
    QLabel *lblTitleObjectID;
    QLabel *lblObjectID;
    QSpacerItem *horizontalSpacer_2;
    QLabel *lblTitleObjectName;
    QLabel *lblObjectName;
    QSpacerItem *horizontalSpacer_4;
    QHBoxLayout *horizontalLayout_12;
    QLabel *lblTitleDescription;
    QLabel *lblDescription;
    QHBoxLayout *horizontalLayout_10;
    QLabel *lblTitleProbaDeep;
    QLabel *lblProbaDeep;
    QSpacerItem *horizontalSpacer_10;
    QLabel *lblTitleProbaNaturalPress;
    QLabel *lblProbaNaturalPress;
    QSpacerItem *horizontalSpacer_17;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_6;
    QHBoxLayout *horizontalLayout_11;
    QSpacerItem *horizontalSpacer_14;
    QLabel *lblTitleE;
    QNumpadSpinBox *spnEur;
    QLabel *lblUnitsE;
    QSpacerItem *horizontalSpacer_16;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_7;
    QTableWidget *tableWidget;
    QGroupBox *grpReport;
    QGridLayout *gridLayout_18;
    QHBoxLayout *horizontalLayout_23;
    QPushButton *btnReportView;
    QPushButton *btnReportDelete;
    QPushButton *btnReportNew;
    QLabel *lbNolReportMsg;
    QLabel *lblTitleReportFileName;
    QLabel *lblReportFileName;
    QPushButton *btnReportCreate;
    QSpacerItem *horizontalSpacer_23;
    QSpacerItem *horizontalSpacer_24;
    QFrame *frame;
    QGridLayout *gridLayout_3;
    QGridLayout *gridLayout_2;
    QStackedWidget *stkDiagramms;
    QWidget *pageSigmaEpsylon;
    QVBoxLayout *verticalLayout_4;
    QGroupBox *grpSigmaEpsylon;
    QGridLayout *gridLayout_5;
    QCustomPlot *pltSigmaEpsylon;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer_9;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_11;
    QWidget *pageCoulombMohr;
    QVBoxLayout *verticalLayout_3;
    QGroupBox *grpCoulombMohr;
    QGridLayout *gridLayout_4;
    QHBoxLayout *horizontalLayout_14;
    QSpacerItem *horizontalSpacer_12;
    QWidget *pageCalcE;
    QGridLayout *gridLayout_12;
    QGroupBox *grpSigmaEpsylon_2;
    QGridLayout *gridLayout_11;
    QGroupBox *grpCalcParamsE;
    QFormLayout *formLayout;
    QFrame *line_9;
    QRadioButton *rbtCalcParamsE_Auto;
    QLabel *label_5;
    QDoubleSpinBox *spnCalcParamsE_AutoK1;
    QLabel *label_12;
    QDoubleSpinBox *spnCalcParamsE_AutoK2;
    QFrame *line_6;
    QRadioButton *rbtCalcParamsE_Manual;
    QLabel *label_7;
    QLabel *label_8;
    QLabel *lblCalcParamsE_Point1_x;
    QLabel *label_13;
    QLabel *lblCalcParamsE_Point1_y;
    QPushButton *btnCalcParamsE_Point1;
    QLabel *label_15;
    QLabel *label_16;
    QLabel *lblCalcParamsE_Point2_x;
    QLabel *label_17;
    QLabel *lblCalcParamsE_Point2_y;
    QPushButton *btnCalcParamsE_Point2;
    QFrame *line_7;
    QHBoxLayout *horizontalLayout_18;
    QLabel *label_6;
    QLabel *lblCalcEHint;
    QSpacerItem *horizontalSpacer_19;
    QCustomPlot *pltSigmaEpsylon_2;
    QHBoxLayout *horizontalLayout_17;
    QGroupBox *groupBox_4;
    QGridLayout *gridLayout_21;
    QLabel *lblCalcEur;
    QPushButton *btnCalcParamE;
    QLabel *label_3;
    QGridLayout *gridLayout_20;
    QLabel *lblCalcE_unit;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout_22;
    QCheckBox *chkShowCalcLines_E;
    QSpacerItem *horizontalSpacer_27;
    QToolButton *btnCalcEOk;
    QToolButton *btnCalcECancel;
    QToolButton *btnCalcEClose;
    QWidget *pageCalcFiC;
    QGridLayout *gridLayout_10;
    QGroupBox *grpCoulombMohr_2;
    QGridLayout *gridLayout_9;
    QWidget *pageCommonView;
    QGridLayout *gridLayout_15;
    QGroupBox *grpSigmaEpsylon_3;
    QGridLayout *gridLayout_14;
    QHBoxLayout *horizontalLayout_20;
    QToolButton *btnDiagramm3;
    QSpacerItem *horizontalSpacer_21;
    QToolButton *btnDiagramm1;
    QLabel *label_10;
    QCustomPlot *pltSigmaEpsylon_0;
    QWidget *page;
    QGridLayout *gridLayout_17;
    QGroupBox *grpSigmaEpsylon_4;
    QGridLayout *gridLayout_16;
    QHBoxLayout *horizontalLayout_22;
    QPushButton *pushButton;
    QHBoxLayout *horizontalLayout_21;
    QLabel *label_4;
    QSpacerItem *horizontalSpacer_22;
    QCustomPlot *pltReportDeviatorEpsylon;

    void setupUi(QDialog *DialogProcessPrs3EUR)
    {
        if (DialogProcessPrs3EUR->objectName().isEmpty())
            DialogProcessPrs3EUR->setObjectName(QString::fromUtf8("DialogProcessPrs3EUR"));
        DialogProcessPrs3EUR->resize(1065, 683);
        gridLayout = new QGridLayout(DialogProcessPrs3EUR);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        btnTest1 = new QPushButton(DialogProcessPrs3EUR);
        btnTest1->setObjectName(QString::fromUtf8("btnTest1"));

        horizontalLayout_7->addWidget(btnTest1);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_5);

        btnClose = new QPushButton(DialogProcessPrs3EUR);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/exit_5.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnClose->setIcon(icon);

        horizontalLayout_7->addWidget(btnClose);

        btnOk = new QPushButton(DialogProcessPrs3EUR);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Ok_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnOk->setIcon(icon1);

        horizontalLayout_7->addWidget(btnOk);

        btnCancel = new QPushButton(DialogProcessPrs3EUR);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/PICS/Cancel.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCancel->setIcon(icon2);

        horizontalLayout_7->addWidget(btnCancel);


        gridLayout->addLayout(horizontalLayout_7, 4, 0, 1, 1);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        btnDiagramm0 = new QToolButton(DialogProcessPrs3EUR);
        btnDiagramm0->setObjectName(QString::fromUtf8("btnDiagramm0"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/PICS/proc_prs3_fce2_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDiagramm0->setIcon(icon3);
        btnDiagramm0->setIconSize(QSize(40, 40));

        horizontalLayout_6->addWidget(btnDiagramm0);

        label = new QLabel(DialogProcessPrs3EUR);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);
        label->setMaximumSize(QSize(40, 40));
        label->setPixmap(QPixmap(QString::fromUtf8(":/PICS/proc_prs3_fce2_m.png")));
        label->setScaledContents(true);

        horizontalLayout_6->addWidget(label);

        lblMainTitle = new QLabel(DialogProcessPrs3EUR);
        lblMainTitle->setObjectName(QString::fromUtf8("lblMainTitle"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(lblMainTitle->sizePolicy().hasHeightForWidth());
        lblMainTitle->setSizePolicy(sizePolicy1);
        lblMainTitle->setLayoutDirection(Qt::LeftToRight);
        lblMainTitle->setAlignment(Qt::AlignCenter);

        horizontalLayout_6->addWidget(lblMainTitle);


        gridLayout->addLayout(horizontalLayout_6, 0, 0, 1, 1);

        splitter = new QSplitter(DialogProcessPrs3EUR);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Horizontal);
        splitter->setHandleWidth(15);
        horizontalFrame = new QFrame(splitter);
        horizontalFrame->setObjectName(QString::fromUtf8("horizontalFrame"));
        horizontalLayout_13 = new QHBoxLayout(horizontalFrame);
        horizontalLayout_13->setObjectName(QString::fromUtf8("horizontalLayout_13"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        grpCommonData = new QGroupBox(horizontalFrame);
        grpCommonData->setObjectName(QString::fromUtf8("grpCommonData"));
        gridLayout_8 = new QGridLayout(grpCommonData);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout->setContentsMargins(-1, 0, -1, 0);
        lblTitleID = new QLabel(grpCommonData);
        lblTitleID->setObjectName(QString::fromUtf8("lblTitleID"));
        sizePolicy1.setHeightForWidth(lblTitleID->sizePolicy().hasHeightForWidth());
        lblTitleID->setSizePolicy(sizePolicy1);

        horizontalLayout->addWidget(lblTitleID);

        lblID = new QLabel(grpCommonData);
        lblID->setObjectName(QString::fromUtf8("lblID"));
        sizePolicy1.setHeightForWidth(lblID->sizePolicy().hasHeightForWidth());
        lblID->setSizePolicy(sizePolicy1);

        horizontalLayout->addWidget(lblID);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        gridLayout_8->addLayout(horizontalLayout, 2, 0, 1, 1);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_5->setContentsMargins(-1, 0, -1, 0);
        lblTitleObjectDescription = new QLabel(grpCommonData);
        lblTitleObjectDescription->setObjectName(QString::fromUtf8("lblTitleObjectDescription"));

        horizontalLayout_5->addWidget(lblTitleObjectDescription);

        lblObjectDescription = new QLabel(grpCommonData);
        lblObjectDescription->setObjectName(QString::fromUtf8("lblObjectDescription"));

        horizontalLayout_5->addWidget(lblObjectDescription);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_3);


        gridLayout_8->addLayout(horizontalLayout_5, 4, 0, 1, 1);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setSpacing(6);
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        horizontalLayout_9->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_9->setContentsMargins(-1, 0, -1, 0);
        lblTitleSkvazhinaID = new QLabel(grpCommonData);
        lblTitleSkvazhinaID->setObjectName(QString::fromUtf8("lblTitleSkvazhinaID"));
        sizePolicy1.setHeightForWidth(lblTitleSkvazhinaID->sizePolicy().hasHeightForWidth());
        lblTitleSkvazhinaID->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblTitleSkvazhinaID);

        lblSkvazhinaID = new QLabel(grpCommonData);
        lblSkvazhinaID->setObjectName(QString::fromUtf8("lblSkvazhinaID"));
        sizePolicy1.setHeightForWidth(lblSkvazhinaID->sizePolicy().hasHeightForWidth());
        lblSkvazhinaID->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblSkvazhinaID);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_7);

        lblSkvazhinaName = new QLabel(grpCommonData);
        lblSkvazhinaName->setObjectName(QString::fromUtf8("lblSkvazhinaName"));
        sizePolicy1.setHeightForWidth(lblSkvazhinaName->sizePolicy().hasHeightForWidth());
        lblSkvazhinaName->setSizePolicy(sizePolicy1);

        horizontalLayout_9->addWidget(lblSkvazhinaName);

        lblTitleSkvazhinaName = new QLabel(grpCommonData);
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
        lblTitleProbaID = new QLabel(grpCommonData);
        lblTitleProbaID->setObjectName(QString::fromUtf8("lblTitleProbaID"));
        sizePolicy1.setHeightForWidth(lblTitleProbaID->sizePolicy().hasHeightForWidth());
        lblTitleProbaID->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblTitleProbaID);

        lblProbaID = new QLabel(grpCommonData);
        lblProbaID->setObjectName(QString::fromUtf8("lblProbaID"));
        sizePolicy1.setHeightForWidth(lblProbaID->sizePolicy().hasHeightForWidth());
        lblProbaID->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblProbaID);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_6);

        lblTitleProbaName = new QLabel(grpCommonData);
        lblTitleProbaName->setObjectName(QString::fromUtf8("lblTitleProbaName"));
        sizePolicy1.setHeightForWidth(lblTitleProbaName->sizePolicy().hasHeightForWidth());
        lblTitleProbaName->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblTitleProbaName);

        lblProbaName = new QLabel(grpCommonData);
        lblProbaName->setObjectName(QString::fromUtf8("lblProbaName"));
        sizePolicy1.setHeightForWidth(lblProbaName->sizePolicy().hasHeightForWidth());
        lblProbaName->setSizePolicy(sizePolicy1);

        horizontalLayout_8->addWidget(lblProbaName);

        horizontalSpacer_15 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_15);


        gridLayout_8->addLayout(horizontalLayout_8, 6, 0, 1, 1);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_4->setContentsMargins(-1, 0, -1, 0);
        lblTitleObjectID = new QLabel(grpCommonData);
        lblTitleObjectID->setObjectName(QString::fromUtf8("lblTitleObjectID"));
        sizePolicy1.setHeightForWidth(lblTitleObjectID->sizePolicy().hasHeightForWidth());
        lblTitleObjectID->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblTitleObjectID);

        lblObjectID = new QLabel(grpCommonData);
        lblObjectID->setObjectName(QString::fromUtf8("lblObjectID"));
        sizePolicy1.setHeightForWidth(lblObjectID->sizePolicy().hasHeightForWidth());
        lblObjectID->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblObjectID);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        lblTitleObjectName = new QLabel(grpCommonData);
        lblTitleObjectName->setObjectName(QString::fromUtf8("lblTitleObjectName"));
        sizePolicy1.setHeightForWidth(lblTitleObjectName->sizePolicy().hasHeightForWidth());
        lblTitleObjectName->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblTitleObjectName);

        lblObjectName = new QLabel(grpCommonData);
        lblObjectName->setObjectName(QString::fromUtf8("lblObjectName"));
        sizePolicy1.setHeightForWidth(lblObjectName->sizePolicy().hasHeightForWidth());
        lblObjectName->setSizePolicy(sizePolicy1);

        horizontalLayout_4->addWidget(lblObjectName);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        gridLayout_8->addLayout(horizontalLayout_4, 3, 0, 1, 1);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        lblTitleDescription = new QLabel(grpCommonData);
        lblTitleDescription->setObjectName(QString::fromUtf8("lblTitleDescription"));

        horizontalLayout_12->addWidget(lblTitleDescription);

        lblDescription = new QLabel(grpCommonData);
        lblDescription->setObjectName(QString::fromUtf8("lblDescription"));

        horizontalLayout_12->addWidget(lblDescription);

        horizontalLayout_12->setStretch(1, 1);

        gridLayout_8->addLayout(horizontalLayout_12, 8, 0, 1, 1);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setSpacing(6);
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        horizontalLayout_10->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout_10->setContentsMargins(-1, 0, -1, 0);
        lblTitleProbaDeep = new QLabel(grpCommonData);
        lblTitleProbaDeep->setObjectName(QString::fromUtf8("lblTitleProbaDeep"));
        sizePolicy1.setHeightForWidth(lblTitleProbaDeep->sizePolicy().hasHeightForWidth());
        lblTitleProbaDeep->setSizePolicy(sizePolicy1);

        horizontalLayout_10->addWidget(lblTitleProbaDeep);

        lblProbaDeep = new QLabel(grpCommonData);
        lblProbaDeep->setObjectName(QString::fromUtf8("lblProbaDeep"));
        sizePolicy1.setHeightForWidth(lblProbaDeep->sizePolicy().hasHeightForWidth());
        lblProbaDeep->setSizePolicy(sizePolicy1);

        horizontalLayout_10->addWidget(lblProbaDeep);

        horizontalSpacer_10 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_10);

        lblTitleProbaNaturalPress = new QLabel(grpCommonData);
        lblTitleProbaNaturalPress->setObjectName(QString::fromUtf8("lblTitleProbaNaturalPress"));
        sizePolicy1.setHeightForWidth(lblTitleProbaNaturalPress->sizePolicy().hasHeightForWidth());
        lblTitleProbaNaturalPress->setSizePolicy(sizePolicy1);

        horizontalLayout_10->addWidget(lblTitleProbaNaturalPress);

        lblProbaNaturalPress = new QLabel(grpCommonData);
        lblProbaNaturalPress->setObjectName(QString::fromUtf8("lblProbaNaturalPress"));
        sizePolicy1.setHeightForWidth(lblProbaNaturalPress->sizePolicy().hasHeightForWidth());
        lblProbaNaturalPress->setSizePolicy(sizePolicy1);

        horizontalLayout_10->addWidget(lblProbaNaturalPress);

        horizontalSpacer_17 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_17);


        gridLayout_8->addLayout(horizontalLayout_10, 7, 0, 1, 1);


        verticalLayout->addWidget(grpCommonData);

        groupBox = new QGroupBox(horizontalFrame);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_6 = new QGridLayout(groupBox);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        horizontalSpacer_14 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_11->addItem(horizontalSpacer_14);

        lblTitleE = new QLabel(groupBox);
        lblTitleE->setObjectName(QString::fromUtf8("lblTitleE"));
        QFont font;
        font.setPointSize(14);
        font.setBold(true);
        font.setWeight(75);
        lblTitleE->setFont(font);
        lblTitleE->setAlignment(Qt::AlignCenter);

        horizontalLayout_11->addWidget(lblTitleE);

        spnEur = new QNumpadSpinBox(groupBox);
        spnEur->setObjectName(QString::fromUtf8("spnEur"));
        spnEur->setMaximum(999.990000000000009);
        spnEur->setSingleStep(0.010000000000000);

        horizontalLayout_11->addWidget(spnEur);

        lblUnitsE = new QLabel(groupBox);
        lblUnitsE->setObjectName(QString::fromUtf8("lblUnitsE"));
        QFont font1;
        font1.setPointSize(14);
        font1.setBold(false);
        font1.setWeight(50);
        lblUnitsE->setFont(font1);
        lblUnitsE->setAlignment(Qt::AlignCenter);

        horizontalLayout_11->addWidget(lblUnitsE);

        horizontalSpacer_16 = new QSpacerItem(443, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_11->addItem(horizontalSpacer_16);


        gridLayout_6->addLayout(horizontalLayout_11, 0, 0, 1, 1);


        verticalLayout->addWidget(groupBox);

        groupBox_2 = new QGroupBox(horizontalFrame);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_7 = new QGridLayout(groupBox_2);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        tableWidget = new QTableWidget(groupBox_2);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
        tableWidget->setSelectionBehavior(QAbstractItemView::SelectItems);

        gridLayout_7->addWidget(tableWidget, 0, 0, 1, 1);


        verticalLayout->addWidget(groupBox_2);

        grpReport = new QGroupBox(horizontalFrame);
        grpReport->setObjectName(QString::fromUtf8("grpReport"));
        gridLayout_18 = new QGridLayout(grpReport);
        gridLayout_18->setObjectName(QString::fromUtf8("gridLayout_18"));
        horizontalLayout_23 = new QHBoxLayout();
        horizontalLayout_23->setObjectName(QString::fromUtf8("horizontalLayout_23"));
        btnReportView = new QPushButton(grpReport);
        btnReportView->setObjectName(QString::fromUtf8("btnReportView"));
        btnReportView->setMinimumSize(QSize(129, 0));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/PICS/View_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnReportView->setIcon(icon4);

        horizontalLayout_23->addWidget(btnReportView);

        btnReportDelete = new QPushButton(grpReport);
        btnReportDelete->setObjectName(QString::fromUtf8("btnReportDelete"));
        btnReportDelete->setMinimumSize(QSize(129, 0));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/PICS/Del_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnReportDelete->setIcon(icon5);

        horizontalLayout_23->addWidget(btnReportDelete);

        btnReportNew = new QPushButton(grpReport);
        btnReportNew->setObjectName(QString::fromUtf8("btnReportNew"));
        btnReportNew->setMinimumSize(QSize(129, 0));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/PICS/Edit_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnReportNew->setIcon(icon6);

        horizontalLayout_23->addWidget(btnReportNew);


        gridLayout_18->addLayout(horizontalLayout_23, 4, 0, 1, 3);

        lbNolReportMsg = new QLabel(grpReport);
        lbNolReportMsg->setObjectName(QString::fromUtf8("lbNolReportMsg"));

        gridLayout_18->addWidget(lbNolReportMsg, 0, 0, 1, 1);

        lblTitleReportFileName = new QLabel(grpReport);
        lblTitleReportFileName->setObjectName(QString::fromUtf8("lblTitleReportFileName"));

        gridLayout_18->addWidget(lblTitleReportFileName, 2, 0, 1, 1);

        lblReportFileName = new QLabel(grpReport);
        lblReportFileName->setObjectName(QString::fromUtf8("lblReportFileName"));

        gridLayout_18->addWidget(lblReportFileName, 2, 1, 1, 4);

        btnReportCreate = new QPushButton(grpReport);
        btnReportCreate->setObjectName(QString::fromUtf8("btnReportCreate"));
        btnReportCreate->setMinimumSize(QSize(129, 0));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/PICS/report_01_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnReportCreate->setIcon(icon7);

        gridLayout_18->addWidget(btnReportCreate, 0, 1, 1, 1);

        horizontalSpacer_23 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_18->addItem(horizontalSpacer_23, 0, 2, 1, 3);

        horizontalSpacer_24 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_18->addItem(horizontalSpacer_24, 4, 3, 1, 2);


        verticalLayout->addWidget(grpReport);

        verticalLayout->setStretch(2, 1);

        horizontalLayout_13->addLayout(verticalLayout);

        splitter->addWidget(horizontalFrame);
        frame = new QFrame(splitter);
        frame->setObjectName(QString::fromUtf8("frame"));
        gridLayout_3 = new QGridLayout(frame);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        stkDiagramms = new QStackedWidget(frame);
        stkDiagramms->setObjectName(QString::fromUtf8("stkDiagramms"));
        pageSigmaEpsylon = new QWidget();
        pageSigmaEpsylon->setObjectName(QString::fromUtf8("pageSigmaEpsylon"));
        verticalLayout_4 = new QVBoxLayout(pageSigmaEpsylon);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        grpSigmaEpsylon = new QGroupBox(pageSigmaEpsylon);
        grpSigmaEpsylon->setObjectName(QString::fromUtf8("grpSigmaEpsylon"));
        gridLayout_5 = new QGridLayout(grpSigmaEpsylon);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        pltSigmaEpsylon = new QCustomPlot(grpSigmaEpsylon);
        pltSigmaEpsylon->setObjectName(QString::fromUtf8("pltSigmaEpsylon"));
        pltSigmaEpsylon->setMinimumSize(QSize(0, 300));
        pltSigmaEpsylon->setSizeIncrement(QSize(0, 0));

        gridLayout_5->addWidget(pltSigmaEpsylon, 1, 0, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_2 = new QLabel(grpSigmaEpsylon);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy);
        label_2->setMaximumSize(QSize(40, 40));
        label_2->setPixmap(QPixmap(QString::fromUtf8(":/PICS/proc_prs3_e_m.png")));
        label_2->setScaledContents(true);

        horizontalLayout_3->addWidget(label_2);

        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_9);


        gridLayout_5->addLayout(horizontalLayout_3, 0, 0, 1, 1);

        gridLayout_5->setRowStretch(1, 1);

        verticalLayout_4->addWidget(grpSigmaEpsylon);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer_11 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_11);


        verticalLayout_4->addLayout(horizontalLayout_2);

        verticalLayout_4->setStretch(0, 1);
        stkDiagramms->addWidget(pageSigmaEpsylon);
        pageCoulombMohr = new QWidget();
        pageCoulombMohr->setObjectName(QString::fromUtf8("pageCoulombMohr"));
        verticalLayout_3 = new QVBoxLayout(pageCoulombMohr);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        grpCoulombMohr = new QGroupBox(pageCoulombMohr);
        grpCoulombMohr->setObjectName(QString::fromUtf8("grpCoulombMohr"));
        gridLayout_4 = new QGridLayout(grpCoulombMohr);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));

        verticalLayout_3->addWidget(grpCoulombMohr);

        horizontalLayout_14 = new QHBoxLayout();
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        horizontalLayout_14->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalSpacer_12 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_14->addItem(horizontalSpacer_12);


        verticalLayout_3->addLayout(horizontalLayout_14);

        verticalLayout_3->setStretch(0, 1);
        stkDiagramms->addWidget(pageCoulombMohr);
        pageCalcE = new QWidget();
        pageCalcE->setObjectName(QString::fromUtf8("pageCalcE"));
        gridLayout_12 = new QGridLayout(pageCalcE);
        gridLayout_12->setObjectName(QString::fromUtf8("gridLayout_12"));
        grpSigmaEpsylon_2 = new QGroupBox(pageCalcE);
        grpSigmaEpsylon_2->setObjectName(QString::fromUtf8("grpSigmaEpsylon_2"));
        gridLayout_11 = new QGridLayout(grpSigmaEpsylon_2);
        gridLayout_11->setObjectName(QString::fromUtf8("gridLayout_11"));
        grpCalcParamsE = new QGroupBox(grpSigmaEpsylon_2);
        grpCalcParamsE->setObjectName(QString::fromUtf8("grpCalcParamsE"));
        formLayout = new QFormLayout(grpCalcParamsE);
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        line_9 = new QFrame(grpCalcParamsE);
        line_9->setObjectName(QString::fromUtf8("line_9"));
        line_9->setMinimumSize(QSize(20, 0));
        line_9->setFrameShape(QFrame::HLine);
        line_9->setFrameShadow(QFrame::Sunken);

        formLayout->setWidget(0, QFormLayout::SpanningRole, line_9);

        rbtCalcParamsE_Auto = new QRadioButton(grpCalcParamsE);
        rbtCalcParamsE_Auto->setObjectName(QString::fromUtf8("rbtCalcParamsE_Auto"));

        formLayout->setWidget(1, QFormLayout::SpanningRole, rbtCalcParamsE_Auto);

        label_5 = new QLabel(grpCalcParamsE);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        formLayout->setWidget(4, QFormLayout::LabelRole, label_5);

        spnCalcParamsE_AutoK1 = new QDoubleSpinBox(grpCalcParamsE);
        spnCalcParamsE_AutoK1->setObjectName(QString::fromUtf8("spnCalcParamsE_AutoK1"));
        spnCalcParamsE_AutoK1->setMaximum(1.000000000000000);
        spnCalcParamsE_AutoK1->setSingleStep(0.010000000000000);

        formLayout->setWidget(4, QFormLayout::FieldRole, spnCalcParamsE_AutoK1);

        label_12 = new QLabel(grpCalcParamsE);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        formLayout->setWidget(5, QFormLayout::LabelRole, label_12);

        spnCalcParamsE_AutoK2 = new QDoubleSpinBox(grpCalcParamsE);
        spnCalcParamsE_AutoK2->setObjectName(QString::fromUtf8("spnCalcParamsE_AutoK2"));
        spnCalcParamsE_AutoK2->setMaximum(1.000000000000000);
        spnCalcParamsE_AutoK2->setSingleStep(0.010000000000000);

        formLayout->setWidget(5, QFormLayout::FieldRole, spnCalcParamsE_AutoK2);

        line_6 = new QFrame(grpCalcParamsE);
        line_6->setObjectName(QString::fromUtf8("line_6"));
        line_6->setMinimumSize(QSize(20, 0));
        line_6->setFrameShape(QFrame::HLine);
        line_6->setFrameShadow(QFrame::Sunken);

        formLayout->setWidget(6, QFormLayout::SpanningRole, line_6);

        rbtCalcParamsE_Manual = new QRadioButton(grpCalcParamsE);
        rbtCalcParamsE_Manual->setObjectName(QString::fromUtf8("rbtCalcParamsE_Manual"));

        formLayout->setWidget(7, QFormLayout::SpanningRole, rbtCalcParamsE_Manual);

        label_7 = new QLabel(grpCalcParamsE);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setAlignment(Qt::AlignCenter);

        formLayout->setWidget(8, QFormLayout::SpanningRole, label_7);

        label_8 = new QLabel(grpCalcParamsE);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        formLayout->setWidget(9, QFormLayout::LabelRole, label_8);

        lblCalcParamsE_Point1_x = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point1_x->setObjectName(QString::fromUtf8("lblCalcParamsE_Point1_x"));

        formLayout->setWidget(9, QFormLayout::FieldRole, lblCalcParamsE_Point1_x);

        label_13 = new QLabel(grpCalcParamsE);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        formLayout->setWidget(10, QFormLayout::LabelRole, label_13);

        lblCalcParamsE_Point1_y = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point1_y->setObjectName(QString::fromUtf8("lblCalcParamsE_Point1_y"));

        formLayout->setWidget(10, QFormLayout::FieldRole, lblCalcParamsE_Point1_y);

        btnCalcParamsE_Point1 = new QPushButton(grpCalcParamsE);
        btnCalcParamsE_Point1->setObjectName(QString::fromUtf8("btnCalcParamsE_Point1"));

        formLayout->setWidget(11, QFormLayout::SpanningRole, btnCalcParamsE_Point1);

        label_15 = new QLabel(grpCalcParamsE);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setAlignment(Qt::AlignCenter);

        formLayout->setWidget(12, QFormLayout::SpanningRole, label_15);

        label_16 = new QLabel(grpCalcParamsE);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        formLayout->setWidget(13, QFormLayout::LabelRole, label_16);

        lblCalcParamsE_Point2_x = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point2_x->setObjectName(QString::fromUtf8("lblCalcParamsE_Point2_x"));

        formLayout->setWidget(13, QFormLayout::FieldRole, lblCalcParamsE_Point2_x);

        label_17 = new QLabel(grpCalcParamsE);
        label_17->setObjectName(QString::fromUtf8("label_17"));

        formLayout->setWidget(14, QFormLayout::LabelRole, label_17);

        lblCalcParamsE_Point2_y = new QLabel(grpCalcParamsE);
        lblCalcParamsE_Point2_y->setObjectName(QString::fromUtf8("lblCalcParamsE_Point2_y"));

        formLayout->setWidget(14, QFormLayout::FieldRole, lblCalcParamsE_Point2_y);

        btnCalcParamsE_Point2 = new QPushButton(grpCalcParamsE);
        btnCalcParamsE_Point2->setObjectName(QString::fromUtf8("btnCalcParamsE_Point2"));

        formLayout->setWidget(16, QFormLayout::SpanningRole, btnCalcParamsE_Point2);

        line_7 = new QFrame(grpCalcParamsE);
        line_7->setObjectName(QString::fromUtf8("line_7"));
        line_7->setFrameShape(QFrame::HLine);
        line_7->setFrameShadow(QFrame::Sunken);

        formLayout->setWidget(18, QFormLayout::LabelRole, line_7);


        gridLayout_11->addWidget(grpCalcParamsE, 1, 1, 1, 1);

        horizontalLayout_18 = new QHBoxLayout();
        horizontalLayout_18->setObjectName(QString::fromUtf8("horizontalLayout_18"));
        label_6 = new QLabel(grpSigmaEpsylon_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        sizePolicy.setHeightForWidth(label_6->sizePolicy().hasHeightForWidth());
        label_6->setSizePolicy(sizePolicy);
        label_6->setMaximumSize(QSize(40, 40));
        label_6->setPixmap(QPixmap(QString::fromUtf8(":/PICS/proc_prs3_e0_m.png")));
        label_6->setScaledContents(true);

        horizontalLayout_18->addWidget(label_6);

        lblCalcEHint = new QLabel(grpSigmaEpsylon_2);
        lblCalcEHint->setObjectName(QString::fromUtf8("lblCalcEHint"));
        QFont font2;
        font2.setItalic(true);
        lblCalcEHint->setFont(font2);

        horizontalLayout_18->addWidget(lblCalcEHint);

        horizontalSpacer_19 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_18->addItem(horizontalSpacer_19);


        gridLayout_11->addLayout(horizontalLayout_18, 0, 0, 1, 2);

        pltSigmaEpsylon_2 = new QCustomPlot(grpSigmaEpsylon_2);
        pltSigmaEpsylon_2->setObjectName(QString::fromUtf8("pltSigmaEpsylon_2"));
        pltSigmaEpsylon_2->setMinimumSize(QSize(0, 300));
        pltSigmaEpsylon_2->setSizeIncrement(QSize(0, 0));

        gridLayout_11->addWidget(pltSigmaEpsylon_2, 1, 0, 1, 1);

        gridLayout_11->setRowStretch(1, 1);
        gridLayout_11->setColumnStretch(0, 1);

        gridLayout_12->addWidget(grpSigmaEpsylon_2, 0, 0, 1, 1);

        horizontalLayout_17 = new QHBoxLayout();
        horizontalLayout_17->setObjectName(QString::fromUtf8("horizontalLayout_17"));
        groupBox_4 = new QGroupBox(pageCalcE);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        gridLayout_21 = new QGridLayout(groupBox_4);
        gridLayout_21->setObjectName(QString::fromUtf8("gridLayout_21"));
        lblCalcEur = new QLabel(groupBox_4);
        lblCalcEur->setObjectName(QString::fromUtf8("lblCalcEur"));

        gridLayout_21->addWidget(lblCalcEur, 0, 2, 1, 1);

        btnCalcParamE = new QPushButton(groupBox_4);
        btnCalcParamE->setObjectName(QString::fromUtf8("btnCalcParamE"));

        gridLayout_21->addWidget(btnCalcParamE, 0, 3, 1, 1);

        label_3 = new QLabel(groupBox_4);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout_21->addWidget(label_3, 0, 0, 1, 1);


        horizontalLayout_17->addWidget(groupBox_4);

        gridLayout_20 = new QGridLayout();
        gridLayout_20->setObjectName(QString::fromUtf8("gridLayout_20"));
        lblCalcE_unit = new QLabel(pageCalcE);
        lblCalcE_unit->setObjectName(QString::fromUtf8("lblCalcE_unit"));

        gridLayout_20->addWidget(lblCalcE_unit, 3, 0, 1, 1);


        horizontalLayout_17->addLayout(gridLayout_20);

        groupBox_3 = new QGroupBox(pageCalcE);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        gridLayout_22 = new QGridLayout(groupBox_3);
        gridLayout_22->setObjectName(QString::fromUtf8("gridLayout_22"));
        chkShowCalcLines_E = new QCheckBox(groupBox_3);
        chkShowCalcLines_E->setObjectName(QString::fromUtf8("chkShowCalcLines_E"));

        gridLayout_22->addWidget(chkShowCalcLines_E, 0, 0, 1, 1);


        horizontalLayout_17->addWidget(groupBox_3);

        horizontalSpacer_27 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_17->addItem(horizontalSpacer_27);

        btnCalcEOk = new QToolButton(pageCalcE);
        btnCalcEOk->setObjectName(QString::fromUtf8("btnCalcEOk"));
        btnCalcEOk->setIcon(icon1);
        btnCalcEOk->setIconSize(QSize(40, 40));

        horizontalLayout_17->addWidget(btnCalcEOk);

        btnCalcECancel = new QToolButton(pageCalcE);
        btnCalcECancel->setObjectName(QString::fromUtf8("btnCalcECancel"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/PICS/Cancel_2.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCalcECancel->setIcon(icon8);
        btnCalcECancel->setIconSize(QSize(40, 40));

        horizontalLayout_17->addWidget(btnCalcECancel);

        btnCalcEClose = new QToolButton(pageCalcE);
        btnCalcEClose->setObjectName(QString::fromUtf8("btnCalcEClose"));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/PICS/exit_51.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCalcEClose->setIcon(icon9);
        btnCalcEClose->setIconSize(QSize(40, 40));

        horizontalLayout_17->addWidget(btnCalcEClose);


        gridLayout_12->addLayout(horizontalLayout_17, 1, 0, 1, 1);

        stkDiagramms->addWidget(pageCalcE);
        pageCalcFiC = new QWidget();
        pageCalcFiC->setObjectName(QString::fromUtf8("pageCalcFiC"));
        gridLayout_10 = new QGridLayout(pageCalcFiC);
        gridLayout_10->setObjectName(QString::fromUtf8("gridLayout_10"));
        grpCoulombMohr_2 = new QGroupBox(pageCalcFiC);
        grpCoulombMohr_2->setObjectName(QString::fromUtf8("grpCoulombMohr_2"));
        gridLayout_9 = new QGridLayout(grpCoulombMohr_2);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));

        gridLayout_10->addWidget(grpCoulombMohr_2, 0, 0, 1, 1);

        stkDiagramms->addWidget(pageCalcFiC);
        pageCommonView = new QWidget();
        pageCommonView->setObjectName(QString::fromUtf8("pageCommonView"));
        gridLayout_15 = new QGridLayout(pageCommonView);
        gridLayout_15->setObjectName(QString::fromUtf8("gridLayout_15"));
        grpSigmaEpsylon_3 = new QGroupBox(pageCommonView);
        grpSigmaEpsylon_3->setObjectName(QString::fromUtf8("grpSigmaEpsylon_3"));
        gridLayout_14 = new QGridLayout(grpSigmaEpsylon_3);
        gridLayout_14->setObjectName(QString::fromUtf8("gridLayout_14"));
        horizontalLayout_20 = new QHBoxLayout();
        horizontalLayout_20->setObjectName(QString::fromUtf8("horizontalLayout_20"));
        btnDiagramm3 = new QToolButton(grpSigmaEpsylon_3);
        btnDiagramm3->setObjectName(QString::fromUtf8("btnDiagramm3"));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/PICS/proc_prs3_e0_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDiagramm3->setIcon(icon10);
        btnDiagramm3->setIconSize(QSize(40, 40));

        horizontalLayout_20->addWidget(btnDiagramm3);

        horizontalSpacer_21 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_20->addItem(horizontalSpacer_21);

        btnDiagramm1 = new QToolButton(grpSigmaEpsylon_3);
        btnDiagramm1->setObjectName(QString::fromUtf8("btnDiagramm1"));
        QIcon icon11;
        icon11.addFile(QString::fromUtf8(":/PICS/proc_prs3_e_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDiagramm1->setIcon(icon11);
        btnDiagramm1->setIconSize(QSize(40, 40));

        horizontalLayout_20->addWidget(btnDiagramm1);

        label_10 = new QLabel(grpSigmaEpsylon_3);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        sizePolicy.setHeightForWidth(label_10->sizePolicy().hasHeightForWidth());
        label_10->setSizePolicy(sizePolicy);
        label_10->setMaximumSize(QSize(40, 40));
        label_10->setPixmap(QPixmap(QString::fromUtf8(":/PICS/proc_prs3_e0_m.png")));
        label_10->setScaledContents(true);

        horizontalLayout_20->addWidget(label_10);


        gridLayout_14->addLayout(horizontalLayout_20, 0, 0, 1, 1);

        pltSigmaEpsylon_0 = new QCustomPlot(grpSigmaEpsylon_3);
        pltSigmaEpsylon_0->setObjectName(QString::fromUtf8("pltSigmaEpsylon_0"));
        pltSigmaEpsylon_0->setMinimumSize(QSize(480, 100));
        pltSigmaEpsylon_0->setSizeIncrement(QSize(0, 0));

        gridLayout_14->addWidget(pltSigmaEpsylon_0, 1, 0, 1, 1);

        gridLayout_14->setRowStretch(1, 1);

        gridLayout_15->addWidget(grpSigmaEpsylon_3, 0, 0, 1, 1);

        stkDiagramms->addWidget(pageCommonView);
        page = new QWidget();
        page->setObjectName(QString::fromUtf8("page"));
        gridLayout_17 = new QGridLayout(page);
        gridLayout_17->setObjectName(QString::fromUtf8("gridLayout_17"));
        grpSigmaEpsylon_4 = new QGroupBox(page);
        grpSigmaEpsylon_4->setObjectName(QString::fromUtf8("grpSigmaEpsylon_4"));
        gridLayout_16 = new QGridLayout(grpSigmaEpsylon_4);
        gridLayout_16->setObjectName(QString::fromUtf8("gridLayout_16"));
        horizontalLayout_22 = new QHBoxLayout();
        horizontalLayout_22->setObjectName(QString::fromUtf8("horizontalLayout_22"));
        pushButton = new QPushButton(grpSigmaEpsylon_4);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        horizontalLayout_22->addWidget(pushButton);

        horizontalLayout_22->setStretch(0, 2);

        gridLayout_16->addLayout(horizontalLayout_22, 1, 0, 1, 1);

        horizontalLayout_21 = new QHBoxLayout();
        horizontalLayout_21->setObjectName(QString::fromUtf8("horizontalLayout_21"));
        label_4 = new QLabel(grpSigmaEpsylon_4);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        sizePolicy.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy);
        label_4->setMaximumSize(QSize(40, 40));
        label_4->setPixmap(QPixmap(QString::fromUtf8(":/PICS/proc_prs3_e_m.png")));
        label_4->setScaledContents(true);

        horizontalLayout_21->addWidget(label_4);

        horizontalSpacer_22 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_21->addItem(horizontalSpacer_22);


        gridLayout_16->addLayout(horizontalLayout_21, 0, 0, 1, 1);

        pltReportDeviatorEpsylon = new QCustomPlot(grpSigmaEpsylon_4);
        pltReportDeviatorEpsylon->setObjectName(QString::fromUtf8("pltReportDeviatorEpsylon"));
        pltReportDeviatorEpsylon->setMinimumSize(QSize(0, 200));
        pltReportDeviatorEpsylon->setSizeIncrement(QSize(0, 0));

        gridLayout_16->addWidget(pltReportDeviatorEpsylon, 3, 0, 1, 1);

        gridLayout_16->setRowStretch(1, 2);
        gridLayout_16->setRowStretch(2, 1);

        gridLayout_17->addWidget(grpSigmaEpsylon_4, 0, 0, 1, 1);

        stkDiagramms->addWidget(page);

        gridLayout_2->addWidget(stkDiagramms, 0, 0, 1, 1);


        gridLayout_3->addLayout(gridLayout_2, 0, 0, 1, 1);

        splitter->addWidget(frame);

        gridLayout->addWidget(splitter, 1, 0, 1, 1);

        gridLayout->setRowStretch(1, 1);

        retranslateUi(DialogProcessPrs3EUR);
        QObject::connect(btnCancel, SIGNAL(clicked()), DialogProcessPrs3EUR, SLOT(reject()));
        QObject::connect(btnClose, SIGNAL(clicked()), DialogProcessPrs3EUR, SLOT(accept()));
        QObject::connect(btnOk, SIGNAL(clicked()), DialogProcessPrs3EUR, SLOT(accept()));

        btnClose->setDefault(false);
        btnOk->setDefault(false);
        btnCancel->setDefault(false);
        btnReportView->setDefault(false);
        btnReportDelete->setDefault(false);
        btnReportNew->setDefault(false);
        btnReportCreate->setDefault(false);
        stkDiagramms->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(DialogProcessPrs3EUR);
    } // setupUi

    void retranslateUi(QDialog *DialogProcessPrs3EUR)
    {
        DialogProcessPrs3EUR->setWindowTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "Dialog", nullptr));
        btnTest1->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "Test 1", nullptr));
        btnClose->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
        btnOk->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "Ok", nullptr));
        btnCancel->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
#if QT_CONFIG(tooltip)
        btnDiagramm0->setToolTip(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#endif // QT_CONFIG(tooltip)
        btnDiagramm0->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
        label->setText(QString());
        lblMainTitle->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\236\320\261\321\200\320\260\320\261\320\276\321\202\320\272\320\260 \320\264\320\260\320\275\320\275\321\213\321\205 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\276\320\262 \321\202\321\200\321\221\321\205\320\276\321\201\320\275\320\276\320\263\320\276 \321\201\320\266\320\260\321\202\320\270\321\217:  Eur", nullptr));
        grpCommonData->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\236\320\261\321\211\320\270\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        lblTitleID->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "ID", nullptr));
        lblID->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblTitleObjectDescription->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \320\276\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectDescription->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblTitleSkvazhinaID->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "ID \320\241\320\272\320\262\320\260\320\266\320\270\320\275\321\213", nullptr));
        lblSkvazhinaID->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblSkvazhinaName->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblTitleSkvazhinaName->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260", nullptr));
        lblTitleProbaID->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "ID \320\234\320\276\320\275\320\276\320\273\320\270\321\202\320\260", nullptr));
        lblProbaID->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblTitleProbaName->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\233\320\260\320\261\320\276\321\200\320\260\321\202\320\276\321\200\320\275\321\213\320\271 \342\204\226 \320\274\320\276\320\275\320\276\320\273\320\270\321\202\320\260", nullptr));
        lblProbaName->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblTitleObjectID->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "ID \320\236\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblObjectID->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblTitleObjectName->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\236\320\261\321\212\320\265\320\272\321\202", nullptr));
        lblObjectName->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblTitleDescription->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\224\320\276\320\277. \321\201\320\262\320\265\320\264\320\265\320\275\320\270\321\217", nullptr));
        lblDescription->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblTitleProbaDeep->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\223\320\273\321\203\320\261\320\270\320\275\320\260 \320\276\321\202\320\261\320\276\321\200\320\260 (\320\274)", nullptr));
        lblProbaDeep->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        lblTitleProbaNaturalPress->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\221\321\213\321\202. \320\264\320\260\320\262\320\273. (\320\272\320\237\320\260)", nullptr));
        lblProbaNaturalPress->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        groupBox->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\201\321\207\321\221\321\202\320\275\321\213\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\321\217", nullptr));
        lblTitleE->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "Eur", nullptr));
        lblUnitsE->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\234\320\237\320\260", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\224\320\260\320\275\320\275\321\213\320\265 \321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\276\320\262", nullptr));
        grpReport->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\236\321\202\321\207\321\221\321\202 \320\276\320\261 \320\270\321\201\320\277\321\213\321\202\320\260\320\275\320\270\321\217\321\205", nullptr));
        btnReportView->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\237\321\200\320\276\321\201\320\274\320\276\321\202\321\200\320\265\321\202\321\214 \320\276\321\202\321\207\321\221\321\202", nullptr));
        btnReportDelete->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \320\276\321\202\321\207\321\221\321\202", nullptr));
        btnReportNew->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214  \320\276\321\202\321\207\321\221\321\202", nullptr));
        lbNolReportMsg->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\236\321\202\321\207\321\221\321\202 \320\275\320\265 \321\201\321\204\320\276\321\200\320\274\320\270\321\200\320\276\320\262\320\260\320\275", nullptr));
        lblTitleReportFileName->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\244\320\260\320\271\320\273 \320\276\321\202\321\207\321\221\321\202\320\260:", nullptr));
        lblReportFileName->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "TextLabel", nullptr));
        btnReportCreate->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\241\321\204\320\276\321\200\320\274\320\270\321\200\320\276\320\262\320\260\321\202\321\214 \320\276\321\202\321\207\321\221\321\202", nullptr));
        grpSigmaEpsylon->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\224\320\270\320\260\320\263\321\200\320\260\320\274\320\274\320\260 \320\235\320\260\320\277\321\200\321\217\320\266\320\265\320\275\320\270\320\265 - \320\236\321\202\320\275. \320\264\320\265\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
        label_2->setText(QString());
        grpCoulombMohr->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\224\320\270\320\260\320\263\321\200\320\260\320\274\320\274\320\260 \320\234\320\276\321\200\320\260-\320\232\321\203\320\273\320\276\320\275\320\260", nullptr));
        grpSigmaEpsylon_2->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\260 E", nullptr));
        grpCalcParamsE->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\237\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213 \321\200\320\260\321\201\321\207\321\221\321\202\320\260 E", nullptr));
        rbtCalcParamsE_Auto->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\220\320\262\321\202\320\276", nullptr));
        label_5->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "K \320\275\320\260\321\207\320\260\320\273\320\260 \321\200\320\260\320\267\320\263\321\200.", nullptr));
        label_12->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "K \320\272\320\276\320\275\321\206\320\260 \321\200\320\260\320\267\320\263\321\200.", nullptr));
        rbtCalcParamsE_Manual->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\222\321\200\321\203\321\207\320\275\321\203\321\216", nullptr));
        label_7->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\235\320\260\321\207\320\260\320\273\321\214\320\275\320\260\321\217 \321\202\320\276\321\207\320\272\320\260", nullptr));
        label_8->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\316\2651 (\320\264.\320\265.)", nullptr));
        lblCalcParamsE_Point1_x->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "?????", nullptr));
        label_13->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\317\203 (\320\272\320\237\320\260)", nullptr));
        lblCalcParamsE_Point1_y->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "?????", nullptr));
        btnCalcParamsE_Point1->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\227\320\260\320\264\320\260\321\202\321\214", nullptr));
        label_15->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\232\320\276\320\275\320\265\321\207\320\275\320\260\321\217 \321\202\320\276\321\207\320\272\320\260", nullptr));
        label_16->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\316\2651 (\320\264.\320\265.)", nullptr));
        lblCalcParamsE_Point2_x->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "?????", nullptr));
        label_17->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\317\203 (\320\272\320\237\320\260)", nullptr));
        lblCalcParamsE_Point2_y->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "?????", nullptr));
        btnCalcParamsE_Point2->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\227\320\260\320\264\320\260\321\202\321\214", nullptr));
        label_6->setText(QString());
        lblCalcEHint->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\262\321\213\320\264\320\265\320\273\320\270\321\202\320\265 \320\275\321\203\320\266\320\275\321\213\320\271 \320\263\321\200\320\260\321\204\320\270\320\272 \320\264\320\273\321\217 \321\200\320\260\321\201\321\207\321\221\321\202\320\260 E50 \320\270 E", nullptr));
        groupBox_4->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202\320\275\321\213\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\321\217 (\320\234\320\237\320\260)", nullptr));
        lblCalcEur->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "?????", nullptr));
        btnCalcParamE->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "...", nullptr));
        label_3->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "E = ", nullptr));
        lblCalcE_unit->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "(\320\234\320\237\320\260)", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214 \321\200\320\260\321\201\321\207. \320\273\320\270\320\275\320\270\320\270", nullptr));
        chkShowCalcLines_E->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "E", nullptr));
#if QT_CONFIG(tooltip)
        btnCalcEOk->setToolTip(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#endif // QT_CONFIG(tooltip)
        btnCalcEOk->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#if QT_CONFIG(tooltip)
        btnCalcECancel->setToolTip(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#endif // QT_CONFIG(tooltip)
        btnCalcECancel->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#if QT_CONFIG(tooltip)
        btnCalcEClose->setToolTip(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
#endif // QT_CONFIG(tooltip)
        btnCalcEClose->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \317\206,c", nullptr));
        grpCoulombMohr_2->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\276\320\262 \317\206 \320\270 c", nullptr));
        grpSigmaEpsylon_3->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\276\320\262 E \320\270 \316\275", nullptr));
#if QT_CONFIG(tooltip)
        btnDiagramm3->setToolTip(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 E", nullptr));
#endif // QT_CONFIG(tooltip)
        btnDiagramm3->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\240\320\260\321\201\321\207\321\221\321\202 E", nullptr));
#if QT_CONFIG(tooltip)
        btnDiagramm1->setToolTip(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\224\320\270\320\260\320\263\321\200\320\260\320\274\320\274\320\260 \320\235\320\260\320\277\321\200\321\217\320\266\320\265\320\275\320\270\320\265 - \320\236\321\202\320\275. \320\264\320\265\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
#endif // QT_CONFIG(tooltip)
        btnDiagramm1->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\224\320\270\320\260\320\263\321\200\320\260\320\274\320\274\320\260 \320\235\320\260\320\277\321\200\321\217\320\266\320\265\320\275\320\270\320\265 - \320\236\321\202\320\275. \320\264\320\265\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
        label_10->setText(QString());
        grpSigmaEpsylon_4->setTitle(QCoreApplication::translate("DialogProcessPrs3EUR", "\320\224\320\270\320\260\320\263\321\200\320\260\320\274\320\274\320\260 \320\224\320\265\320\262\320\270\320\260\321\202\320\276\321\200 - \320\236\321\202\320\275. \320\264\320\265\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
        pushButton->setText(QCoreApplication::translate("DialogProcessPrs3EUR", "PushButton", nullptr));
        label_4->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class DialogProcessPrs3EUR: public Ui_DialogProcessPrs3EUR {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_PROCESSPRS3EUR_H
