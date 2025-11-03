/********************************************************************************
** Form generated from reading UI file 'tempdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TEMPDIALOG_H
#define UI_TEMPDIALOG_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Dialog
{
public:
    QDialogButtonBox *buttonBox;
    QTabWidget *tabWidget;
    QWidget *tab;
    QGridLayout *gridLayout_5;
    QGroupBox *groupBox_8;
    QGridLayout *gridLayout_4;
    QToolButton *toolButton_5;
    QToolButton *toolButton_2;
    QTableWidget *tableWidget;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_6;
    QLabel *label_2;
    QLabel *label_8;
    QLabel *label_5;
    QLineEdit *lineEdit_2;
    QToolButton *toolButton;
    QLabel *label_6;
    QLineEdit *lineEdit;
    QLabel *label_7;
    QLineEdit *lineEdit_3;
    QLabel *label_9;
    QLineEdit *lineEdit_4;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout_3;
    QHBoxLayout *horizontalLayout;
    QLabel *label_4;
    QLabel *label_3;
    QLabel *label_10;
    QSpacerItem *horizontalSpacer;
    QWidget *tab_2;
    QGridLayout *gridLayout_9;
    QGroupBox *groupBox_5;
    QGridLayout *gridLayout_8;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_17;
    QLabel *label_18;
    QLabel *label_19;
    QSpacerItem *horizontalSpacer_2;
    QGroupBox *groupBox_4;
    QGridLayout *gridLayout_7;
    QLabel *label_11;
    QLabel *label_12;
    QLabel *label_13;
    QLineEdit *lineEdit_5;
    QToolButton *toolButton_6;
    QLabel *label_14;
    QLineEdit *lineEdit_6;
    QLabel *label_15;
    QLineEdit *lineEdit_7;
    QLabel *label_16;
    QLineEdit *lineEdit_8;
    QGroupBox *groupBox_9;
    QGridLayout *gridLayout_10;
    QTableWidget *tableWidget_2;
    QToolButton *toolButton_7;
    QToolButton *toolButton_9;
    QWidget *tab_3;
    QGridLayout *gridLayout_13;
    QGroupBox *groupBox_6;
    QGridLayout *gridLayout_11;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_20;
    QLabel *label_21;
    QLabel *label_22;
    QSpacerItem *horizontalSpacer_3;
    QGroupBox *groupBox_7;
    QGridLayout *gridLayout_12;
    QLineEdit *lineEdit_10;
    QLabel *label_25;
    QToolButton *toolButton_11;
    QLabel *label_24;
    QLineEdit *lineEdit_12;
    QLineEdit *lineEdit_11;
    QLabel *label_28;
    QLabel *label_26;
    QLineEdit *lineEdit_9;
    QLabel *label_23;
    QLabel *label_27;
    QGroupBox *groupBox_10;
    QGridLayout *gridLayout_14;
    QTabWidget *tabWidget_2;
    QWidget *tab_5;
    QGridLayout *gridLayout_15;
    QTableWidget *tableWidget_3;
    QWidget *tab_6;
    QTableWidget *tableWidget_4;
    QHBoxLayout *horizontalLayout_4;
    QToolButton *toolButton_8;
    QToolButton *toolButton_10;
    QToolButton *toolButton_12;
    QSpacerItem *horizontalSpacer_4;
    QWidget *tab_4;
    QToolButton *toolButton_4;
    QToolButton *toolButton_3;

    void setupUi(QDialog *Dialog)
    {
        if (Dialog->objectName().isEmpty())
            Dialog->setObjectName(QString::fromUtf8("Dialog"));
        Dialog->resize(1563, 816);
        buttonBox = new QDialogButtonBox(Dialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setGeometry(QRect(1020, 760, 341, 32));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);
        tabWidget = new QTabWidget(Dialog);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(160, 160, 1112, 757));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        gridLayout_5 = new QGridLayout(tab);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        groupBox_8 = new QGroupBox(tab);
        groupBox_8->setObjectName(QString::fromUtf8("groupBox_8"));
        gridLayout_4 = new QGridLayout(groupBox_8);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        toolButton_5 = new QToolButton(groupBox_8);
        toolButton_5->setObjectName(QString::fromUtf8("toolButton_5"));
        QIcon icon;
        icon.addFile(QString::fromUtf8("../../SRC/PICS/skvazhina05.png"), QSize(), QIcon::Normal, QIcon::Off);
        toolButton_5->setIcon(icon);
        toolButton_5->setIconSize(QSize(40, 40));
        toolButton_5->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_5->setAutoRaise(true);
        toolButton_5->setArrowType(Qt::NoArrow);

        gridLayout_4->addWidget(toolButton_5, 1, 1, 1, 1);

        toolButton_2 = new QToolButton(groupBox_8);
        toolButton_2->setObjectName(QString::fromUtf8("toolButton_2"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8("../../SRC/PICS/AddSub.png"), QSize(), QIcon::Normal, QIcon::Off);
        toolButton_2->setIcon(icon1);
        toolButton_2->setIconSize(QSize(40, 40));
        toolButton_2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_2->setAutoRaise(true);
        toolButton_2->setArrowType(Qt::NoArrow);

        gridLayout_4->addWidget(toolButton_2, 1, 0, 1, 1);

        tableWidget = new QTableWidget(groupBox_8);
        if (tableWidget->columnCount() < 12)
            tableWidget->setColumnCount(12);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(6, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(7, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(8, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(9, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(10, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(11, __qtablewidgetitem11);
        if (tableWidget->rowCount() < 8)
            tableWidget->setRowCount(8);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        tableWidget->setVerticalHeaderItem(0, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        tableWidget->setVerticalHeaderItem(1, __qtablewidgetitem13);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        tableWidget->setVerticalHeaderItem(2, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        tableWidget->setVerticalHeaderItem(3, __qtablewidgetitem15);
        QTableWidgetItem *__qtablewidgetitem16 = new QTableWidgetItem();
        tableWidget->setVerticalHeaderItem(4, __qtablewidgetitem16);
        QTableWidgetItem *__qtablewidgetitem17 = new QTableWidgetItem();
        tableWidget->setVerticalHeaderItem(5, __qtablewidgetitem17);
        QTableWidgetItem *__qtablewidgetitem18 = new QTableWidgetItem();
        tableWidget->setVerticalHeaderItem(6, __qtablewidgetitem18);
        QTableWidgetItem *__qtablewidgetitem19 = new QTableWidgetItem();
        tableWidget->setVerticalHeaderItem(7, __qtablewidgetitem19);
        QTableWidgetItem *__qtablewidgetitem20 = new QTableWidgetItem();
        tableWidget->setItem(0, 0, __qtablewidgetitem20);
        QTableWidgetItem *__qtablewidgetitem21 = new QTableWidgetItem();
        tableWidget->setItem(0, 1, __qtablewidgetitem21);
        QTableWidgetItem *__qtablewidgetitem22 = new QTableWidgetItem();
        tableWidget->setItem(0, 2, __qtablewidgetitem22);
        QTableWidgetItem *__qtablewidgetitem23 = new QTableWidgetItem();
        tableWidget->setItem(0, 5, __qtablewidgetitem23);
        QTableWidgetItem *__qtablewidgetitem24 = new QTableWidgetItem();
        tableWidget->setItem(1, 0, __qtablewidgetitem24);
        QTableWidgetItem *__qtablewidgetitem25 = new QTableWidgetItem();
        tableWidget->setItem(1, 1, __qtablewidgetitem25);
        QTableWidgetItem *__qtablewidgetitem26 = new QTableWidgetItem();
        tableWidget->setItem(1, 2, __qtablewidgetitem26);
        QTableWidgetItem *__qtablewidgetitem27 = new QTableWidgetItem();
        tableWidget->setItem(1, 5, __qtablewidgetitem27);
        QTableWidgetItem *__qtablewidgetitem28 = new QTableWidgetItem();
        tableWidget->setItem(2, 0, __qtablewidgetitem28);
        QTableWidgetItem *__qtablewidgetitem29 = new QTableWidgetItem();
        tableWidget->setItem(2, 1, __qtablewidgetitem29);
        QTableWidgetItem *__qtablewidgetitem30 = new QTableWidgetItem();
        tableWidget->setItem(2, 2, __qtablewidgetitem30);
        QTableWidgetItem *__qtablewidgetitem31 = new QTableWidgetItem();
        tableWidget->setItem(2, 5, __qtablewidgetitem31);
        QTableWidgetItem *__qtablewidgetitem32 = new QTableWidgetItem();
        tableWidget->setItem(3, 0, __qtablewidgetitem32);
        QTableWidgetItem *__qtablewidgetitem33 = new QTableWidgetItem();
        tableWidget->setItem(3, 1, __qtablewidgetitem33);
        QTableWidgetItem *__qtablewidgetitem34 = new QTableWidgetItem();
        tableWidget->setItem(3, 2, __qtablewidgetitem34);
        QTableWidgetItem *__qtablewidgetitem35 = new QTableWidgetItem();
        tableWidget->setItem(3, 5, __qtablewidgetitem35);
        QTableWidgetItem *__qtablewidgetitem36 = new QTableWidgetItem();
        tableWidget->setItem(4, 0, __qtablewidgetitem36);
        QTableWidgetItem *__qtablewidgetitem37 = new QTableWidgetItem();
        tableWidget->setItem(4, 1, __qtablewidgetitem37);
        QTableWidgetItem *__qtablewidgetitem38 = new QTableWidgetItem();
        tableWidget->setItem(4, 2, __qtablewidgetitem38);
        QTableWidgetItem *__qtablewidgetitem39 = new QTableWidgetItem();
        tableWidget->setItem(4, 5, __qtablewidgetitem39);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        gridLayout_4->addWidget(tableWidget, 0, 0, 1, 4);


        gridLayout_5->addWidget(groupBox_8, 2, 0, 1, 1);

        groupBox_2 = new QGroupBox(tab);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_6 = new QGridLayout(groupBox_2);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        label_2 = new QLabel(groupBox_2);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        gridLayout_6->addWidget(label_2, 0, 0, 1, 2);

        label_8 = new QLabel(groupBox_2);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout_6->addWidget(label_8, 0, 2, 1, 2);

        label_5 = new QLabel(groupBox_2);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout_6->addWidget(label_5, 1, 0, 1, 1);

        lineEdit_2 = new QLineEdit(groupBox_2);
        lineEdit_2->setObjectName(QString::fromUtf8("lineEdit_2"));

        gridLayout_6->addWidget(lineEdit_2, 1, 1, 1, 3);

        toolButton = new QToolButton(groupBox_2);
        toolButton->setObjectName(QString::fromUtf8("toolButton"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/PICS/Edit_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        toolButton->setIcon(icon2);
        toolButton->setIconSize(QSize(50, 60));
        toolButton->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton->setAutoRaise(true);
        toolButton->setArrowType(Qt::NoArrow);

        gridLayout_6->addWidget(toolButton, 1, 4, 4, 1);

        label_6 = new QLabel(groupBox_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        gridLayout_6->addWidget(label_6, 2, 0, 1, 1);

        lineEdit = new QLineEdit(groupBox_2);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));

        gridLayout_6->addWidget(lineEdit, 2, 1, 1, 3);

        label_7 = new QLabel(groupBox_2);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        gridLayout_6->addWidget(label_7, 3, 0, 1, 3);

        lineEdit_3 = new QLineEdit(groupBox_2);
        lineEdit_3->setObjectName(QString::fromUtf8("lineEdit_3"));

        gridLayout_6->addWidget(lineEdit_3, 3, 3, 1, 1);

        label_9 = new QLabel(groupBox_2);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        gridLayout_6->addWidget(label_9, 4, 0, 1, 3);

        lineEdit_4 = new QLineEdit(groupBox_2);
        lineEdit_4->setObjectName(QString::fromUtf8("lineEdit_4"));

        gridLayout_6->addWidget(lineEdit_4, 4, 3, 1, 1);


        gridLayout_5->addWidget(groupBox_2, 1, 0, 1, 1);

        groupBox_3 = new QGroupBox(tab);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        groupBox_3->setFlat(true);
        gridLayout_3 = new QGridLayout(groupBox_3);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_4 = new QLabel(groupBox_3);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setMaximumSize(QSize(40, 40));
        label_4->setPixmap(QPixmap(QString::fromUtf8("../../SRC/PICS/objects_m.png")));
        label_4->setScaledContents(true);

        horizontalLayout->addWidget(label_4);

        label_3 = new QLabel(groupBox_3);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        QFont font;
        font.setPointSize(12);
        label_3->setFont(font);

        horizontalLayout->addWidget(label_3);

        label_10 = new QLabel(groupBox_3);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setFont(font);

        horizontalLayout->addWidget(label_10);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        horizontalLayout->setStretch(1, 1);

        gridLayout_3->addLayout(horizontalLayout, 0, 0, 1, 1);


        gridLayout_5->addWidget(groupBox_3, 0, 0, 1, 1);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        gridLayout_9 = new QGridLayout(tab_2);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        groupBox_5 = new QGroupBox(tab_2);
        groupBox_5->setObjectName(QString::fromUtf8("groupBox_5"));
        groupBox_5->setFlat(true);
        gridLayout_8 = new QGridLayout(groupBox_5);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_17 = new QLabel(groupBox_5);
        label_17->setObjectName(QString::fromUtf8("label_17"));
        label_17->setMaximumSize(QSize(40, 40));
        label_17->setPixmap(QPixmap(QString::fromUtf8("../../SRC/PICS/skvazhina_m.png")));
        label_17->setScaledContents(true);

        horizontalLayout_2->addWidget(label_17);

        label_18 = new QLabel(groupBox_5);
        label_18->setObjectName(QString::fromUtf8("label_18"));
        label_18->setFont(font);

        horizontalLayout_2->addWidget(label_18);

        label_19 = new QLabel(groupBox_5);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        label_19->setFont(font);

        horizontalLayout_2->addWidget(label_19);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        horizontalLayout_2->setStretch(1, 1);

        gridLayout_8->addLayout(horizontalLayout_2, 0, 0, 1, 1);


        gridLayout_9->addWidget(groupBox_5, 0, 0, 1, 1);

        groupBox_4 = new QGroupBox(tab_2);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        gridLayout_7 = new QGridLayout(groupBox_4);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        label_11 = new QLabel(groupBox_4);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout_7->addWidget(label_11, 0, 0, 1, 2);

        label_12 = new QLabel(groupBox_4);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        gridLayout_7->addWidget(label_12, 0, 2, 1, 2);

        label_13 = new QLabel(groupBox_4);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        gridLayout_7->addWidget(label_13, 1, 0, 1, 1);

        lineEdit_5 = new QLineEdit(groupBox_4);
        lineEdit_5->setObjectName(QString::fromUtf8("lineEdit_5"));

        gridLayout_7->addWidget(lineEdit_5, 1, 1, 1, 3);

        toolButton_6 = new QToolButton(groupBox_4);
        toolButton_6->setObjectName(QString::fromUtf8("toolButton_6"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8("../../SRC/PICS/Edit_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        toolButton_6->setIcon(icon3);
        toolButton_6->setIconSize(QSize(50, 60));
        toolButton_6->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_6->setAutoRaise(true);
        toolButton_6->setArrowType(Qt::NoArrow);

        gridLayout_7->addWidget(toolButton_6, 1, 4, 4, 1);

        label_14 = new QLabel(groupBox_4);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        gridLayout_7->addWidget(label_14, 2, 0, 1, 1);

        lineEdit_6 = new QLineEdit(groupBox_4);
        lineEdit_6->setObjectName(QString::fromUtf8("lineEdit_6"));

        gridLayout_7->addWidget(lineEdit_6, 2, 1, 1, 3);

        label_15 = new QLabel(groupBox_4);
        label_15->setObjectName(QString::fromUtf8("label_15"));

        gridLayout_7->addWidget(label_15, 3, 0, 1, 3);

        lineEdit_7 = new QLineEdit(groupBox_4);
        lineEdit_7->setObjectName(QString::fromUtf8("lineEdit_7"));

        gridLayout_7->addWidget(lineEdit_7, 3, 3, 1, 1);

        label_16 = new QLabel(groupBox_4);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        gridLayout_7->addWidget(label_16, 4, 0, 1, 3);

        lineEdit_8 = new QLineEdit(groupBox_4);
        lineEdit_8->setObjectName(QString::fromUtf8("lineEdit_8"));

        gridLayout_7->addWidget(lineEdit_8, 4, 3, 1, 1);


        gridLayout_9->addWidget(groupBox_4, 1, 0, 1, 1);

        groupBox_9 = new QGroupBox(tab_2);
        groupBox_9->setObjectName(QString::fromUtf8("groupBox_9"));
        gridLayout_10 = new QGridLayout(groupBox_9);
        gridLayout_10->setObjectName(QString::fromUtf8("gridLayout_10"));
        tableWidget_2 = new QTableWidget(groupBox_9);
        if (tableWidget_2->columnCount() < 11)
            tableWidget_2->setColumnCount(11);
        QTableWidgetItem *__qtablewidgetitem40 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(0, __qtablewidgetitem40);
        QTableWidgetItem *__qtablewidgetitem41 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(1, __qtablewidgetitem41);
        QTableWidgetItem *__qtablewidgetitem42 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(2, __qtablewidgetitem42);
        QTableWidgetItem *__qtablewidgetitem43 = new QTableWidgetItem();
        __qtablewidgetitem43->setTextAlignment(Qt::AlignCenter);
        tableWidget_2->setHorizontalHeaderItem(3, __qtablewidgetitem43);
        QTableWidgetItem *__qtablewidgetitem44 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(4, __qtablewidgetitem44);
        QTableWidgetItem *__qtablewidgetitem45 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(5, __qtablewidgetitem45);
        QTableWidgetItem *__qtablewidgetitem46 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(6, __qtablewidgetitem46);
        QTableWidgetItem *__qtablewidgetitem47 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(7, __qtablewidgetitem47);
        QTableWidgetItem *__qtablewidgetitem48 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(8, __qtablewidgetitem48);
        QTableWidgetItem *__qtablewidgetitem49 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(9, __qtablewidgetitem49);
        QTableWidgetItem *__qtablewidgetitem50 = new QTableWidgetItem();
        tableWidget_2->setHorizontalHeaderItem(10, __qtablewidgetitem50);
        if (tableWidget_2->rowCount() < 3)
            tableWidget_2->setRowCount(3);
        QTableWidgetItem *__qtablewidgetitem51 = new QTableWidgetItem();
        tableWidget_2->setVerticalHeaderItem(0, __qtablewidgetitem51);
        QTableWidgetItem *__qtablewidgetitem52 = new QTableWidgetItem();
        tableWidget_2->setVerticalHeaderItem(1, __qtablewidgetitem52);
        QTableWidgetItem *__qtablewidgetitem53 = new QTableWidgetItem();
        tableWidget_2->setVerticalHeaderItem(2, __qtablewidgetitem53);
        QTableWidgetItem *__qtablewidgetitem54 = new QTableWidgetItem();
        tableWidget_2->setItem(0, 0, __qtablewidgetitem54);
        QTableWidgetItem *__qtablewidgetitem55 = new QTableWidgetItem();
        tableWidget_2->setItem(0, 1, __qtablewidgetitem55);
        QTableWidgetItem *__qtablewidgetitem56 = new QTableWidgetItem();
        tableWidget_2->setItem(0, 4, __qtablewidgetitem56);
        QTableWidgetItem *__qtablewidgetitem57 = new QTableWidgetItem();
        tableWidget_2->setItem(1, 0, __qtablewidgetitem57);
        QTableWidgetItem *__qtablewidgetitem58 = new QTableWidgetItem();
        tableWidget_2->setItem(1, 1, __qtablewidgetitem58);
        QTableWidgetItem *__qtablewidgetitem59 = new QTableWidgetItem();
        tableWidget_2->setItem(1, 4, __qtablewidgetitem59);
        QTableWidgetItem *__qtablewidgetitem60 = new QTableWidgetItem();
        tableWidget_2->setItem(2, 0, __qtablewidgetitem60);
        QTableWidgetItem *__qtablewidgetitem61 = new QTableWidgetItem();
        tableWidget_2->setItem(2, 1, __qtablewidgetitem61);
        QTableWidgetItem *__qtablewidgetitem62 = new QTableWidgetItem();
        tableWidget_2->setItem(2, 4, __qtablewidgetitem62);
        tableWidget_2->setObjectName(QString::fromUtf8("tableWidget_2"));

        gridLayout_10->addWidget(tableWidget_2, 0, 0, 1, 4);

        toolButton_7 = new QToolButton(groupBox_9);
        toolButton_7->setObjectName(QString::fromUtf8("toolButton_7"));
        toolButton_7->setIcon(icon1);
        toolButton_7->setIconSize(QSize(40, 40));
        toolButton_7->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_7->setAutoRaise(true);
        toolButton_7->setArrowType(Qt::NoArrow);

        gridLayout_10->addWidget(toolButton_7, 1, 0, 1, 1);

        toolButton_9 = new QToolButton(groupBox_9);
        toolButton_9->setObjectName(QString::fromUtf8("toolButton_9"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8("../../SRC/PICS/proba05.png"), QSize(), QIcon::Normal, QIcon::Off);
        toolButton_9->setIcon(icon4);
        toolButton_9->setIconSize(QSize(40, 40));
        toolButton_9->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_9->setAutoRaise(true);
        toolButton_9->setArrowType(Qt::NoArrow);

        gridLayout_10->addWidget(toolButton_9, 1, 1, 1, 1);


        gridLayout_9->addWidget(groupBox_9, 2, 0, 1, 1);

        tabWidget->addTab(tab_2, QString());
        tab_3 = new QWidget();
        tab_3->setObjectName(QString::fromUtf8("tab_3"));
        gridLayout_13 = new QGridLayout(tab_3);
        gridLayout_13->setObjectName(QString::fromUtf8("gridLayout_13"));
        groupBox_6 = new QGroupBox(tab_3);
        groupBox_6->setObjectName(QString::fromUtf8("groupBox_6"));
        groupBox_6->setFlat(true);
        gridLayout_11 = new QGridLayout(groupBox_6);
        gridLayout_11->setObjectName(QString::fromUtf8("gridLayout_11"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_20 = new QLabel(groupBox_6);
        label_20->setObjectName(QString::fromUtf8("label_20"));
        label_20->setMaximumSize(QSize(40, 40));
        label_20->setPixmap(QPixmap(QString::fromUtf8("../../SRC/PICS/proba_m.png")));
        label_20->setScaledContents(true);

        horizontalLayout_3->addWidget(label_20);

        label_21 = new QLabel(groupBox_6);
        label_21->setObjectName(QString::fromUtf8("label_21"));
        label_21->setFont(font);

        horizontalLayout_3->addWidget(label_21);

        label_22 = new QLabel(groupBox_6);
        label_22->setObjectName(QString::fromUtf8("label_22"));
        label_22->setFont(font);

        horizontalLayout_3->addWidget(label_22);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);

        horizontalLayout_3->setStretch(1, 1);

        gridLayout_11->addLayout(horizontalLayout_3, 0, 0, 1, 1);


        gridLayout_13->addWidget(groupBox_6, 0, 0, 1, 1);

        groupBox_7 = new QGroupBox(tab_3);
        groupBox_7->setObjectName(QString::fromUtf8("groupBox_7"));
        gridLayout_12 = new QGridLayout(groupBox_7);
        gridLayout_12->setObjectName(QString::fromUtf8("gridLayout_12"));
        lineEdit_10 = new QLineEdit(groupBox_7);
        lineEdit_10->setObjectName(QString::fromUtf8("lineEdit_10"));

        gridLayout_12->addWidget(lineEdit_10, 2, 1, 1, 3);

        label_25 = new QLabel(groupBox_7);
        label_25->setObjectName(QString::fromUtf8("label_25"));

        gridLayout_12->addWidget(label_25, 1, 0, 1, 1);

        toolButton_11 = new QToolButton(groupBox_7);
        toolButton_11->setObjectName(QString::fromUtf8("toolButton_11"));
        toolButton_11->setIcon(icon3);
        toolButton_11->setIconSize(QSize(50, 60));
        toolButton_11->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_11->setAutoRaise(true);
        toolButton_11->setArrowType(Qt::NoArrow);

        gridLayout_12->addWidget(toolButton_11, 1, 4, 4, 1);

        label_24 = new QLabel(groupBox_7);
        label_24->setObjectName(QString::fromUtf8("label_24"));

        gridLayout_12->addWidget(label_24, 0, 2, 1, 2);

        lineEdit_12 = new QLineEdit(groupBox_7);
        lineEdit_12->setObjectName(QString::fromUtf8("lineEdit_12"));

        gridLayout_12->addWidget(lineEdit_12, 4, 3, 1, 1);

        lineEdit_11 = new QLineEdit(groupBox_7);
        lineEdit_11->setObjectName(QString::fromUtf8("lineEdit_11"));

        gridLayout_12->addWidget(lineEdit_11, 3, 3, 1, 1);

        label_28 = new QLabel(groupBox_7);
        label_28->setObjectName(QString::fromUtf8("label_28"));

        gridLayout_12->addWidget(label_28, 4, 0, 1, 3);

        label_26 = new QLabel(groupBox_7);
        label_26->setObjectName(QString::fromUtf8("label_26"));

        gridLayout_12->addWidget(label_26, 2, 0, 1, 1);

        lineEdit_9 = new QLineEdit(groupBox_7);
        lineEdit_9->setObjectName(QString::fromUtf8("lineEdit_9"));

        gridLayout_12->addWidget(lineEdit_9, 1, 1, 1, 3);

        label_23 = new QLabel(groupBox_7);
        label_23->setObjectName(QString::fromUtf8("label_23"));

        gridLayout_12->addWidget(label_23, 0, 0, 1, 2);

        label_27 = new QLabel(groupBox_7);
        label_27->setObjectName(QString::fromUtf8("label_27"));

        gridLayout_12->addWidget(label_27, 3, 0, 1, 3);


        gridLayout_13->addWidget(groupBox_7, 1, 0, 1, 1);

        groupBox_10 = new QGroupBox(tab_3);
        groupBox_10->setObjectName(QString::fromUtf8("groupBox_10"));
        groupBox_10->setMinimumSize(QSize(0, 0));
        gridLayout_14 = new QGridLayout(groupBox_10);
        gridLayout_14->setObjectName(QString::fromUtf8("gridLayout_14"));
        tabWidget_2 = new QTabWidget(groupBox_10);
        tabWidget_2->setObjectName(QString::fromUtf8("tabWidget_2"));
        tab_5 = new QWidget();
        tab_5->setObjectName(QString::fromUtf8("tab_5"));
        gridLayout_15 = new QGridLayout(tab_5);
        gridLayout_15->setObjectName(QString::fromUtf8("gridLayout_15"));
        tableWidget_3 = new QTableWidget(tab_5);
        if (tableWidget_3->columnCount() < 11)
            tableWidget_3->setColumnCount(11);
        QTableWidgetItem *__qtablewidgetitem63 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(0, __qtablewidgetitem63);
        QTableWidgetItem *__qtablewidgetitem64 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(1, __qtablewidgetitem64);
        QTableWidgetItem *__qtablewidgetitem65 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(2, __qtablewidgetitem65);
        QTableWidgetItem *__qtablewidgetitem66 = new QTableWidgetItem();
        __qtablewidgetitem66->setTextAlignment(Qt::AlignCenter);
        tableWidget_3->setHorizontalHeaderItem(3, __qtablewidgetitem66);
        QTableWidgetItem *__qtablewidgetitem67 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(4, __qtablewidgetitem67);
        QTableWidgetItem *__qtablewidgetitem68 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(5, __qtablewidgetitem68);
        QTableWidgetItem *__qtablewidgetitem69 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(6, __qtablewidgetitem69);
        QTableWidgetItem *__qtablewidgetitem70 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(7, __qtablewidgetitem70);
        QTableWidgetItem *__qtablewidgetitem71 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(8, __qtablewidgetitem71);
        QTableWidgetItem *__qtablewidgetitem72 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(9, __qtablewidgetitem72);
        QTableWidgetItem *__qtablewidgetitem73 = new QTableWidgetItem();
        tableWidget_3->setHorizontalHeaderItem(10, __qtablewidgetitem73);
        if (tableWidget_3->rowCount() < 3)
            tableWidget_3->setRowCount(3);
        QTableWidgetItem *__qtablewidgetitem74 = new QTableWidgetItem();
        tableWidget_3->setVerticalHeaderItem(0, __qtablewidgetitem74);
        QTableWidgetItem *__qtablewidgetitem75 = new QTableWidgetItem();
        tableWidget_3->setVerticalHeaderItem(1, __qtablewidgetitem75);
        QTableWidgetItem *__qtablewidgetitem76 = new QTableWidgetItem();
        tableWidget_3->setVerticalHeaderItem(2, __qtablewidgetitem76);
        QTableWidgetItem *__qtablewidgetitem77 = new QTableWidgetItem();
        tableWidget_3->setItem(0, 0, __qtablewidgetitem77);
        QTableWidgetItem *__qtablewidgetitem78 = new QTableWidgetItem();
        tableWidget_3->setItem(0, 1, __qtablewidgetitem78);
        QTableWidgetItem *__qtablewidgetitem79 = new QTableWidgetItem();
        tableWidget_3->setItem(0, 4, __qtablewidgetitem79);
        QTableWidgetItem *__qtablewidgetitem80 = new QTableWidgetItem();
        tableWidget_3->setItem(1, 0, __qtablewidgetitem80);
        QTableWidgetItem *__qtablewidgetitem81 = new QTableWidgetItem();
        tableWidget_3->setItem(1, 1, __qtablewidgetitem81);
        QTableWidgetItem *__qtablewidgetitem82 = new QTableWidgetItem();
        tableWidget_3->setItem(1, 4, __qtablewidgetitem82);
        QTableWidgetItem *__qtablewidgetitem83 = new QTableWidgetItem();
        tableWidget_3->setItem(2, 0, __qtablewidgetitem83);
        QTableWidgetItem *__qtablewidgetitem84 = new QTableWidgetItem();
        tableWidget_3->setItem(2, 1, __qtablewidgetitem84);
        QTableWidgetItem *__qtablewidgetitem85 = new QTableWidgetItem();
        tableWidget_3->setItem(2, 4, __qtablewidgetitem85);
        tableWidget_3->setObjectName(QString::fromUtf8("tableWidget_3"));

        gridLayout_15->addWidget(tableWidget_3, 0, 0, 1, 1);

        tabWidget_2->addTab(tab_5, QString());
        tab_6 = new QWidget();
        tab_6->setObjectName(QString::fromUtf8("tab_6"));
        tableWidget_4 = new QTableWidget(tab_6);
        if (tableWidget_4->columnCount() < 5)
            tableWidget_4->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem86 = new QTableWidgetItem();
        tableWidget_4->setHorizontalHeaderItem(0, __qtablewidgetitem86);
        QTableWidgetItem *__qtablewidgetitem87 = new QTableWidgetItem();
        tableWidget_4->setHorizontalHeaderItem(1, __qtablewidgetitem87);
        QTableWidgetItem *__qtablewidgetitem88 = new QTableWidgetItem();
        tableWidget_4->setHorizontalHeaderItem(2, __qtablewidgetitem88);
        QTableWidgetItem *__qtablewidgetitem89 = new QTableWidgetItem();
        tableWidget_4->setHorizontalHeaderItem(3, __qtablewidgetitem89);
        QTableWidgetItem *__qtablewidgetitem90 = new QTableWidgetItem();
        tableWidget_4->setHorizontalHeaderItem(4, __qtablewidgetitem90);
        if (tableWidget_4->rowCount() < 11)
            tableWidget_4->setRowCount(11);
        QTableWidgetItem *__qtablewidgetitem91 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(0, __qtablewidgetitem91);
        QTableWidgetItem *__qtablewidgetitem92 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(1, __qtablewidgetitem92);
        QTableWidgetItem *__qtablewidgetitem93 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(2, __qtablewidgetitem93);
        QTableWidgetItem *__qtablewidgetitem94 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(3, __qtablewidgetitem94);
        QTableWidgetItem *__qtablewidgetitem95 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(4, __qtablewidgetitem95);
        QTableWidgetItem *__qtablewidgetitem96 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(5, __qtablewidgetitem96);
        QTableWidgetItem *__qtablewidgetitem97 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(6, __qtablewidgetitem97);
        QTableWidgetItem *__qtablewidgetitem98 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(7, __qtablewidgetitem98);
        QTableWidgetItem *__qtablewidgetitem99 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(8, __qtablewidgetitem99);
        QTableWidgetItem *__qtablewidgetitem100 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(9, __qtablewidgetitem100);
        QTableWidgetItem *__qtablewidgetitem101 = new QTableWidgetItem();
        tableWidget_4->setVerticalHeaderItem(10, __qtablewidgetitem101);
        QTableWidgetItem *__qtablewidgetitem102 = new QTableWidgetItem();
        tableWidget_4->setItem(0, 0, __qtablewidgetitem102);
        QTableWidgetItem *__qtablewidgetitem103 = new QTableWidgetItem();
        tableWidget_4->setItem(0, 1, __qtablewidgetitem103);
        QTableWidgetItem *__qtablewidgetitem104 = new QTableWidgetItem();
        tableWidget_4->setItem(0, 2, __qtablewidgetitem104);
        QTableWidgetItem *__qtablewidgetitem105 = new QTableWidgetItem();
        tableWidget_4->setItem(0, 3, __qtablewidgetitem105);
        QTableWidgetItem *__qtablewidgetitem106 = new QTableWidgetItem();
        tableWidget_4->setItem(1, 0, __qtablewidgetitem106);
        QTableWidgetItem *__qtablewidgetitem107 = new QTableWidgetItem();
        tableWidget_4->setItem(1, 1, __qtablewidgetitem107);
        QTableWidgetItem *__qtablewidgetitem108 = new QTableWidgetItem();
        tableWidget_4->setItem(1, 2, __qtablewidgetitem108);
        QTableWidgetItem *__qtablewidgetitem109 = new QTableWidgetItem();
        tableWidget_4->setItem(1, 3, __qtablewidgetitem109);
        QTableWidgetItem *__qtablewidgetitem110 = new QTableWidgetItem();
        tableWidget_4->setItem(2, 0, __qtablewidgetitem110);
        QTableWidgetItem *__qtablewidgetitem111 = new QTableWidgetItem();
        tableWidget_4->setItem(2, 1, __qtablewidgetitem111);
        QTableWidgetItem *__qtablewidgetitem112 = new QTableWidgetItem();
        tableWidget_4->setItem(2, 2, __qtablewidgetitem112);
        QTableWidgetItem *__qtablewidgetitem113 = new QTableWidgetItem();
        tableWidget_4->setItem(2, 3, __qtablewidgetitem113);
        QTableWidgetItem *__qtablewidgetitem114 = new QTableWidgetItem();
        tableWidget_4->setItem(3, 0, __qtablewidgetitem114);
        QTableWidgetItem *__qtablewidgetitem115 = new QTableWidgetItem();
        tableWidget_4->setItem(3, 1, __qtablewidgetitem115);
        QTableWidgetItem *__qtablewidgetitem116 = new QTableWidgetItem();
        tableWidget_4->setItem(3, 2, __qtablewidgetitem116);
        QTableWidgetItem *__qtablewidgetitem117 = new QTableWidgetItem();
        tableWidget_4->setItem(3, 3, __qtablewidgetitem117);
        QTableWidgetItem *__qtablewidgetitem118 = new QTableWidgetItem();
        tableWidget_4->setItem(4, 0, __qtablewidgetitem118);
        QTableWidgetItem *__qtablewidgetitem119 = new QTableWidgetItem();
        tableWidget_4->setItem(4, 1, __qtablewidgetitem119);
        QTableWidgetItem *__qtablewidgetitem120 = new QTableWidgetItem();
        tableWidget_4->setItem(4, 2, __qtablewidgetitem120);
        QTableWidgetItem *__qtablewidgetitem121 = new QTableWidgetItem();
        tableWidget_4->setItem(4, 3, __qtablewidgetitem121);
        QTableWidgetItem *__qtablewidgetitem122 = new QTableWidgetItem();
        tableWidget_4->setItem(5, 0, __qtablewidgetitem122);
        QTableWidgetItem *__qtablewidgetitem123 = new QTableWidgetItem();
        tableWidget_4->setItem(5, 1, __qtablewidgetitem123);
        QTableWidgetItem *__qtablewidgetitem124 = new QTableWidgetItem();
        tableWidget_4->setItem(5, 2, __qtablewidgetitem124);
        QTableWidgetItem *__qtablewidgetitem125 = new QTableWidgetItem();
        tableWidget_4->setItem(5, 3, __qtablewidgetitem125);
        tableWidget_4->setObjectName(QString::fromUtf8("tableWidget_4"));
        tableWidget_4->setGeometry(QRect(10, 10, 771, 331));
        tabWidget_2->addTab(tab_6, QString());

        gridLayout_14->addWidget(tabWidget_2, 0, 0, 1, 1);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        toolButton_8 = new QToolButton(groupBox_10);
        toolButton_8->setObjectName(QString::fromUtf8("toolButton_8"));
        toolButton_8->setIcon(icon1);
        toolButton_8->setIconSize(QSize(40, 40));
        toolButton_8->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_8->setAutoRaise(true);
        toolButton_8->setArrowType(Qt::NoArrow);

        horizontalLayout_4->addWidget(toolButton_8);

        toolButton_10 = new QToolButton(groupBox_10);
        toolButton_10->setObjectName(QString::fromUtf8("toolButton_10"));
        toolButton_10->setIcon(icon4);
        toolButton_10->setIconSize(QSize(40, 40));
        toolButton_10->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_10->setAutoRaise(true);
        toolButton_10->setArrowType(Qt::NoArrow);

        horizontalLayout_4->addWidget(toolButton_10);

        toolButton_12 = new QToolButton(groupBox_10);
        toolButton_12->setObjectName(QString::fromUtf8("toolButton_12"));
        toolButton_12->setIcon(icon4);
        toolButton_12->setIconSize(QSize(40, 40));
        toolButton_12->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_12->setAutoRaise(true);
        toolButton_12->setArrowType(Qt::NoArrow);

        horizontalLayout_4->addWidget(toolButton_12);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        gridLayout_14->addLayout(horizontalLayout_4, 1, 0, 1, 1);


        gridLayout_13->addWidget(groupBox_10, 2, 0, 1, 1);

        tabWidget->addTab(tab_3, QString());
        tab_4 = new QWidget();
        tab_4->setObjectName(QString::fromUtf8("tab_4"));
        toolButton_4 = new QToolButton(tab_4);
        toolButton_4->setObjectName(QString::fromUtf8("toolButton_4"));
        toolButton_4->setGeometry(QRect(240, 260, 101, 81));
        toolButton_4->setIcon(icon4);
        toolButton_4->setIconSize(QSize(40, 40));
        toolButton_4->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_4->setAutoRaise(true);
        toolButton_4->setArrowType(Qt::NoArrow);
        toolButton_3 = new QToolButton(tab_4);
        toolButton_3->setObjectName(QString::fromUtf8("toolButton_3"));
        toolButton_3->setGeometry(QRect(120, 250, 101, 81));
        toolButton_3->setIcon(icon4);
        toolButton_3->setIconSize(QSize(40, 40));
        toolButton_3->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        toolButton_3->setAutoRaise(true);
        toolButton_3->setArrowType(Qt::NoArrow);
        tabWidget->addTab(tab_4, QString());

        retranslateUi(Dialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), Dialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), Dialog, SLOT(reject()));

        tabWidget->setCurrentIndex(0);
        tabWidget_2->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Dialog);
    } // setupUi

    void retranslateUi(QDialog *Dialog)
    {
        Dialog->setWindowTitle(QCoreApplication::translate("Dialog", "Dialog", nullptr));
        groupBox_8->setTitle(QCoreApplication::translate("Dialog", "\320\222\320\265\320\264\320\276\320\274\320\276\321\201\321\202\320\270", nullptr));
        toolButton_5->setText(QCoreApplication::translate("Dialog", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214\n"
"\321\201\320\272\320\262\320\260\320\266\320\270\320\275\321\203", nullptr));
        toolButton_2->setText(QCoreApplication::translate("Dialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214\n"
"\321\201\320\272\320\262\320\260\320\266\320\270\320\275\321\203", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableWidget->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("Dialog", "\320\233\320\260\320\261. \342\204\226 \320\277\321\200\320\276\320\261\321\213", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableWidget->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("Dialog", "\342\204\226 \321\201\320\272\320\262. (\321\210\321\203\321\200\321\204\320\260)", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableWidget->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("Dialog", "\320\223\320\273\321\203\320\261\320\270\320\275\320\260 \320\276\321\202\320\261\320\276\321\200\320\260 \320\276\320\261\321\200\320\260\320\267\321\206\320\260, \320\274", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableWidget->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("Dialog", "\320\235\320\260\320\270\320\274\320\265\320\275\320\276\320\262\320\260\320\275\320\270\320\265 \320\263\321\200\321\203\320\275\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableWidget->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("Dialog", "\320\223\321\200\320\260\320\275\321\203\320\273\320\276\320\274\320\265\321\202\321\200\320\270\321\207\320\265\321\201\320\272\320\270\320\271 \321\201\320\276\321\201\321\202\320\260\320\262 (\320\262 %)", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tableWidget->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("Dialog", "rs", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tableWidget->horizontalHeaderItem(6);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("Dialog", "r", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tableWidget->horizontalHeaderItem(7);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("Dialog", "rd", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = tableWidget->horizontalHeaderItem(8);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("Dialog", "n", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = tableWidget->horizontalHeaderItem(9);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("Dialog", "e", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = tableWidget->horizontalHeaderItem(10);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("Dialog", "W", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = tableWidget->horizontalHeaderItem(11);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("Dialog", "G", nullptr));

        const bool __sortingEnabled = tableWidget->isSortingEnabled();
        tableWidget->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem12 = tableWidget->item(0, 0);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("Dialog", "2-1-1", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = tableWidget->item(0, 1);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("Dialog", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260 2-1", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = tableWidget->item(0, 2);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("Dialog", "5", nullptr));
        QTableWidgetItem *___qtablewidgetitem15 = tableWidget->item(0, 5);
        ___qtablewidgetitem15->setText(QCoreApplication::translate("Dialog", "2,1", nullptr));
        QTableWidgetItem *___qtablewidgetitem16 = tableWidget->item(1, 0);
        ___qtablewidgetitem16->setText(QCoreApplication::translate("Dialog", "2-2-1", nullptr));
        QTableWidgetItem *___qtablewidgetitem17 = tableWidget->item(1, 1);
        ___qtablewidgetitem17->setText(QCoreApplication::translate("Dialog", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260 2-2", nullptr));
        QTableWidgetItem *___qtablewidgetitem18 = tableWidget->item(1, 2);
        ___qtablewidgetitem18->setText(QCoreApplication::translate("Dialog", "5", nullptr));
        QTableWidgetItem *___qtablewidgetitem19 = tableWidget->item(1, 5);
        ___qtablewidgetitem19->setText(QCoreApplication::translate("Dialog", "2,5", nullptr));
        QTableWidgetItem *___qtablewidgetitem20 = tableWidget->item(2, 0);
        ___qtablewidgetitem20->setText(QCoreApplication::translate("Dialog", "2-3-1", nullptr));
        QTableWidgetItem *___qtablewidgetitem21 = tableWidget->item(2, 1);
        ___qtablewidgetitem21->setText(QCoreApplication::translate("Dialog", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260 2-3", nullptr));
        QTableWidgetItem *___qtablewidgetitem22 = tableWidget->item(2, 2);
        ___qtablewidgetitem22->setText(QCoreApplication::translate("Dialog", "5", nullptr));
        QTableWidgetItem *___qtablewidgetitem23 = tableWidget->item(2, 5);
        ___qtablewidgetitem23->setText(QCoreApplication::translate("Dialog", "2,1", nullptr));
        QTableWidgetItem *___qtablewidgetitem24 = tableWidget->item(3, 0);
        ___qtablewidgetitem24->setText(QCoreApplication::translate("Dialog", "2-3-2", nullptr));
        QTableWidgetItem *___qtablewidgetitem25 = tableWidget->item(3, 1);
        ___qtablewidgetitem25->setText(QCoreApplication::translate("Dialog", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260 2-3", nullptr));
        QTableWidgetItem *___qtablewidgetitem26 = tableWidget->item(3, 2);
        ___qtablewidgetitem26->setText(QCoreApplication::translate("Dialog", "10", nullptr));
        QTableWidgetItem *___qtablewidgetitem27 = tableWidget->item(3, 5);
        ___qtablewidgetitem27->setText(QCoreApplication::translate("Dialog", "2,2", nullptr));
        QTableWidgetItem *___qtablewidgetitem28 = tableWidget->item(4, 0);
        ___qtablewidgetitem28->setText(QCoreApplication::translate("Dialog", "2-3-3", nullptr));
        QTableWidgetItem *___qtablewidgetitem29 = tableWidget->item(4, 1);
        ___qtablewidgetitem29->setText(QCoreApplication::translate("Dialog", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260 2-3", nullptr));
        QTableWidgetItem *___qtablewidgetitem30 = tableWidget->item(4, 2);
        ___qtablewidgetitem30->setText(QCoreApplication::translate("Dialog", "15", nullptr));
        QTableWidgetItem *___qtablewidgetitem31 = tableWidget->item(4, 5);
        ___qtablewidgetitem31->setText(QCoreApplication::translate("Dialog", "1,879", nullptr));
        tableWidget->setSortingEnabled(__sortingEnabled);

        groupBox_2->setTitle(QCoreApplication::translate("Dialog", "\320\236\320\261\321\211\320\270\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        label_2->setText(QCoreApplication::translate("Dialog", "\320\230\320\264\320\265\320\275\321\202\320\270\321\204\320\270\320\272\320\260\321\202\320\276\321\200", nullptr));
        label_8->setText(QCoreApplication::translate("Dialog", "ID 1411111212", nullptr));
        label_5->setText(QCoreApplication::translate("Dialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        toolButton->setText(QCoreApplication::translate("Dialog", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270-\n"
"\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        label_6->setText(QCoreApplication::translate("Dialog", "\320\220\320\264\321\200\320\265\321\201:", nullptr));
        label_7->setText(QCoreApplication::translate("Dialog", "\320\222\321\201\321\217\320\272\320\270\320\265 \321\200\320\260\320\267\320\275\321\213\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        label_9->setText(QCoreApplication::translate("Dialog", "\320\222\321\201\321\217\320\272\320\270\320\265 \321\200\320\260\320\267\320\275\321\213\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        groupBox_3->setTitle(QString());
        label_4->setText(QString());
        label_3->setText(QCoreApplication::translate("Dialog", "\320\236\320\261\321\212\320\265\320\272\321\202:", nullptr));
        label_10->setText(QCoreApplication::translate("Dialog", "ID 1411111212", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("Dialog", "\320\276\320\261\321\212\320\265\320\272\321\202", nullptr));
        groupBox_5->setTitle(QString());
        label_17->setText(QString());
        label_18->setText(QCoreApplication::translate("Dialog", "\320\241\320\272\320\262\320\260\320\266\320\270\320\275\320\260:", nullptr));
        label_19->setText(QCoreApplication::translate("Dialog", "ID 25456548", nullptr));
        groupBox_4->setTitle(QCoreApplication::translate("Dialog", "\320\236\320\261\321\211\320\270\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        label_11->setText(QCoreApplication::translate("Dialog", "\320\230\320\264\320\265\320\275\321\202\320\270\321\204\320\270\320\272\320\260\321\202\320\276\321\200", nullptr));
        label_12->setText(QCoreApplication::translate("Dialog", "ID 25456548", nullptr));
        label_13->setText(QCoreApplication::translate("Dialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\276\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        toolButton_6->setText(QCoreApplication::translate("Dialog", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270-\n"
"\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        label_14->setText(QCoreApplication::translate("Dialog", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \321\201\320\272\320\262\320\260\320\266\320\270\320\275\321\213", nullptr));
        label_15->setText(QCoreApplication::translate("Dialog", "\320\222\321\201\321\217\320\272\320\270\320\265 \321\200\320\260\320\267\320\275\321\213\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        label_16->setText(QCoreApplication::translate("Dialog", "\320\222\321\201\321\217\320\272\320\270\320\265 \321\200\320\260\320\267\320\275\321\213\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        groupBox_9->setTitle(QCoreApplication::translate("Dialog", "\320\222\320\265\320\264\320\276\320\274\320\276\321\201\321\202\320\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem32 = tableWidget_2->horizontalHeaderItem(0);
        ___qtablewidgetitem32->setText(QCoreApplication::translate("Dialog", "\320\233\320\260\320\261. \342\204\226 \320\277\321\200\320\276\320\261\321\213", nullptr));
        QTableWidgetItem *___qtablewidgetitem33 = tableWidget_2->horizontalHeaderItem(1);
        ___qtablewidgetitem33->setText(QCoreApplication::translate("Dialog", "\320\223\320\273\321\203\320\261\320\270\320\275\320\260 \320\276\321\202\320\261\320\276\321\200\320\260 \320\276\320\261\321\200\320\260\320\267\321\206\320\260, \320\274", nullptr));
        QTableWidgetItem *___qtablewidgetitem34 = tableWidget_2->horizontalHeaderItem(2);
        ___qtablewidgetitem34->setText(QCoreApplication::translate("Dialog", "\320\235\320\260\320\270\320\274\320\265\320\275\320\276\320\262\320\260\320\275\320\270\320\265 \320\263\321\200\321\203\320\275\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem35 = tableWidget_2->horizontalHeaderItem(3);
        ___qtablewidgetitem35->setText(QCoreApplication::translate("Dialog", "\320\223\321\200\320\260\320\275\321\203\320\273\320\276\320\274\320\265\321\202\321\200\320\270\321\207\320\265\321\201\320\272\320\270\320\271 \321\201\320\276\321\201\321\202\320\260\320\262 (\320\262 %)", nullptr));
        QTableWidgetItem *___qtablewidgetitem36 = tableWidget_2->horizontalHeaderItem(4);
        ___qtablewidgetitem36->setText(QCoreApplication::translate("Dialog", "rs", nullptr));
        QTableWidgetItem *___qtablewidgetitem37 = tableWidget_2->horizontalHeaderItem(5);
        ___qtablewidgetitem37->setText(QCoreApplication::translate("Dialog", "r", nullptr));
        QTableWidgetItem *___qtablewidgetitem38 = tableWidget_2->horizontalHeaderItem(6);
        ___qtablewidgetitem38->setText(QCoreApplication::translate("Dialog", "rd", nullptr));
        QTableWidgetItem *___qtablewidgetitem39 = tableWidget_2->horizontalHeaderItem(7);
        ___qtablewidgetitem39->setText(QCoreApplication::translate("Dialog", "n", nullptr));
        QTableWidgetItem *___qtablewidgetitem40 = tableWidget_2->horizontalHeaderItem(8);
        ___qtablewidgetitem40->setText(QCoreApplication::translate("Dialog", "e", nullptr));
        QTableWidgetItem *___qtablewidgetitem41 = tableWidget_2->horizontalHeaderItem(9);
        ___qtablewidgetitem41->setText(QCoreApplication::translate("Dialog", "W", nullptr));
        QTableWidgetItem *___qtablewidgetitem42 = tableWidget_2->horizontalHeaderItem(10);
        ___qtablewidgetitem42->setText(QCoreApplication::translate("Dialog", "G", nullptr));

        const bool __sortingEnabled1 = tableWidget_2->isSortingEnabled();
        tableWidget_2->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem43 = tableWidget_2->item(0, 0);
        ___qtablewidgetitem43->setText(QCoreApplication::translate("Dialog", "2-3-1", nullptr));
        QTableWidgetItem *___qtablewidgetitem44 = tableWidget_2->item(0, 1);
        ___qtablewidgetitem44->setText(QCoreApplication::translate("Dialog", "5", nullptr));
        QTableWidgetItem *___qtablewidgetitem45 = tableWidget_2->item(0, 4);
        ___qtablewidgetitem45->setText(QCoreApplication::translate("Dialog", "2,1", nullptr));
        QTableWidgetItem *___qtablewidgetitem46 = tableWidget_2->item(1, 0);
        ___qtablewidgetitem46->setText(QCoreApplication::translate("Dialog", "2-3-2", nullptr));
        QTableWidgetItem *___qtablewidgetitem47 = tableWidget_2->item(1, 1);
        ___qtablewidgetitem47->setText(QCoreApplication::translate("Dialog", "10", nullptr));
        QTableWidgetItem *___qtablewidgetitem48 = tableWidget_2->item(1, 4);
        ___qtablewidgetitem48->setText(QCoreApplication::translate("Dialog", "2,2", nullptr));
        QTableWidgetItem *___qtablewidgetitem49 = tableWidget_2->item(2, 0);
        ___qtablewidgetitem49->setText(QCoreApplication::translate("Dialog", "2-3-3", nullptr));
        QTableWidgetItem *___qtablewidgetitem50 = tableWidget_2->item(2, 1);
        ___qtablewidgetitem50->setText(QCoreApplication::translate("Dialog", "15", nullptr));
        QTableWidgetItem *___qtablewidgetitem51 = tableWidget_2->item(2, 4);
        ___qtablewidgetitem51->setText(QCoreApplication::translate("Dialog", "1,879", nullptr));
        tableWidget_2->setSortingEnabled(__sortingEnabled1);

        toolButton_7->setText(QCoreApplication::translate("Dialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214\n"
"\320\274\320\276\320\275\320\276\320\273\320\270\321\202", nullptr));
        toolButton_9->setText(QCoreApplication::translate("Dialog", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214\n"
"\320\274\320\276\320\275\320\276\320\273\320\270\321\202", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("Dialog", "\321\201\320\272\320\262\320\260\320\266\320\270\320\275\320\260 (\320\262\321\213\321\200\320\260\320\261\320\276\321\202\320\272\320\260)", nullptr));
        groupBox_6->setTitle(QString());
        label_20->setText(QString());
        label_21->setText(QCoreApplication::translate("Dialog", "\320\234\320\276\320\275\320\276\320\273\320\270\321\202:", nullptr));
        label_22->setText(QCoreApplication::translate("Dialog", "ID 171121", nullptr));
        groupBox_7->setTitle(QCoreApplication::translate("Dialog", "\320\236\320\261\321\211\320\270\320\265 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        label_25->setText(QCoreApplication::translate("Dialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\276\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        toolButton_11->setText(QCoreApplication::translate("Dialog", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270-\n"
"\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        label_24->setText(QCoreApplication::translate("Dialog", "ID 171121", nullptr));
        label_28->setText(QCoreApplication::translate("Dialog", "\320\223\321\200\321\203\320\275\321\202", nullptr));
        label_26->setText(QCoreApplication::translate("Dialog", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \321\201\320\272\320\262\320\260\320\266\320\270\320\275\321\213", nullptr));
        label_23->setText(QCoreApplication::translate("Dialog", "\320\230\320\264\320\265\320\275\321\202\320\270\321\204\320\270\320\272\320\260\321\202\320\276\321\200", nullptr));
        label_27->setText(QCoreApplication::translate("Dialog", "\320\223\320\273\321\203\320\261\320\270\320\275\320\260 \320\276\321\202\320\261\320\276\321\200\320\260", nullptr));
        groupBox_10->setTitle(QCoreApplication::translate("Dialog", "\320\222\320\265\320\264\320\276\320\274\320\276\321\201\321\202\320\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem52 = tableWidget_3->horizontalHeaderItem(0);
        ___qtablewidgetitem52->setText(QCoreApplication::translate("Dialog", "\320\233\320\260\320\261. \342\204\226 \320\277\321\200\320\276\320\261\321\213", nullptr));
        QTableWidgetItem *___qtablewidgetitem53 = tableWidget_3->horizontalHeaderItem(1);
        ___qtablewidgetitem53->setText(QCoreApplication::translate("Dialog", "\320\223\320\273\321\203\320\261\320\270\320\275\320\260 \320\276\321\202\320\261\320\276\321\200\320\260 \320\276\320\261\321\200\320\260\320\267\321\206\320\260, \320\274", nullptr));
        QTableWidgetItem *___qtablewidgetitem54 = tableWidget_3->horizontalHeaderItem(2);
        ___qtablewidgetitem54->setText(QCoreApplication::translate("Dialog", "\320\235\320\260\320\270\320\274\320\265\320\275\320\276\320\262\320\260\320\275\320\270\320\265 \320\263\321\200\321\203\320\275\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem55 = tableWidget_3->horizontalHeaderItem(3);
        ___qtablewidgetitem55->setText(QCoreApplication::translate("Dialog", "\320\223\321\200\320\260\320\275\321\203\320\273\320\276\320\274\320\265\321\202\321\200\320\270\321\207\320\265\321\201\320\272\320\270\320\271 \321\201\320\276\321\201\321\202\320\260\320\262 (\320\262 %)", nullptr));
        QTableWidgetItem *___qtablewidgetitem56 = tableWidget_3->horizontalHeaderItem(4);
        ___qtablewidgetitem56->setText(QCoreApplication::translate("Dialog", "rs", nullptr));
        QTableWidgetItem *___qtablewidgetitem57 = tableWidget_3->horizontalHeaderItem(5);
        ___qtablewidgetitem57->setText(QCoreApplication::translate("Dialog", "r", nullptr));
        QTableWidgetItem *___qtablewidgetitem58 = tableWidget_3->horizontalHeaderItem(6);
        ___qtablewidgetitem58->setText(QCoreApplication::translate("Dialog", "rd", nullptr));
        QTableWidgetItem *___qtablewidgetitem59 = tableWidget_3->horizontalHeaderItem(7);
        ___qtablewidgetitem59->setText(QCoreApplication::translate("Dialog", "n", nullptr));
        QTableWidgetItem *___qtablewidgetitem60 = tableWidget_3->horizontalHeaderItem(8);
        ___qtablewidgetitem60->setText(QCoreApplication::translate("Dialog", "e", nullptr));
        QTableWidgetItem *___qtablewidgetitem61 = tableWidget_3->horizontalHeaderItem(9);
        ___qtablewidgetitem61->setText(QCoreApplication::translate("Dialog", "W", nullptr));
        QTableWidgetItem *___qtablewidgetitem62 = tableWidget_3->horizontalHeaderItem(10);
        ___qtablewidgetitem62->setText(QCoreApplication::translate("Dialog", "G", nullptr));

        const bool __sortingEnabled2 = tableWidget_3->isSortingEnabled();
        tableWidget_3->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem63 = tableWidget_3->item(0, 0);
        ___qtablewidgetitem63->setText(QCoreApplication::translate("Dialog", "2-3-1", nullptr));
        QTableWidgetItem *___qtablewidgetitem64 = tableWidget_3->item(0, 1);
        ___qtablewidgetitem64->setText(QCoreApplication::translate("Dialog", "5", nullptr));
        QTableWidgetItem *___qtablewidgetitem65 = tableWidget_3->item(0, 4);
        ___qtablewidgetitem65->setText(QCoreApplication::translate("Dialog", "2,1", nullptr));
        QTableWidgetItem *___qtablewidgetitem66 = tableWidget_3->item(1, 0);
        ___qtablewidgetitem66->setText(QCoreApplication::translate("Dialog", "2-3-2", nullptr));
        QTableWidgetItem *___qtablewidgetitem67 = tableWidget_3->item(1, 1);
        ___qtablewidgetitem67->setText(QCoreApplication::translate("Dialog", "10", nullptr));
        QTableWidgetItem *___qtablewidgetitem68 = tableWidget_3->item(1, 4);
        ___qtablewidgetitem68->setText(QCoreApplication::translate("Dialog", "2,2", nullptr));
        QTableWidgetItem *___qtablewidgetitem69 = tableWidget_3->item(2, 0);
        ___qtablewidgetitem69->setText(QCoreApplication::translate("Dialog", "2-3-3", nullptr));
        QTableWidgetItem *___qtablewidgetitem70 = tableWidget_3->item(2, 1);
        ___qtablewidgetitem70->setText(QCoreApplication::translate("Dialog", "15", nullptr));
        QTableWidgetItem *___qtablewidgetitem71 = tableWidget_3->item(2, 4);
        ___qtablewidgetitem71->setText(QCoreApplication::translate("Dialog", "1,879", nullptr));
        tableWidget_3->setSortingEnabled(__sortingEnabled2);

        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_5), QCoreApplication::translate("Dialog", "Tab 1", nullptr));
        QTableWidgetItem *___qtablewidgetitem72 = tableWidget_4->horizontalHeaderItem(0);
        ___qtablewidgetitem72->setText(QCoreApplication::translate("Dialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem73 = tableWidget_4->horizontalHeaderItem(1);
        ___qtablewidgetitem73->setText(QCoreApplication::translate("Dialog", "\320\236\320\261\320\276\320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265", nullptr));
        QTableWidgetItem *___qtablewidgetitem74 = tableWidget_4->horizontalHeaderItem(2);
        ___qtablewidgetitem74->setText(QCoreApplication::translate("Dialog", "\320\222\320\265\320\273\320\270\321\207\320\270\320\275\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem75 = tableWidget_4->horizontalHeaderItem(3);
        ___qtablewidgetitem75->setText(QCoreApplication::translate("Dialog", "\320\225\320\264. \320\270\320\267\320\274.", nullptr));
        QTableWidgetItem *___qtablewidgetitem76 = tableWidget_4->horizontalHeaderItem(4);
        ___qtablewidgetitem76->setText(QCoreApplication::translate("Dialog", "\320\230\321\201\321\202\320\276\321\207\320\275\320\270\320\272 \320\264\320\260\320\275\320\275\321\213\321\205", nullptr));

        const bool __sortingEnabled3 = tableWidget_4->isSortingEnabled();
        tableWidget_4->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem77 = tableWidget_4->item(0, 0);
        ___qtablewidgetitem77->setText(QCoreApplication::translate("Dialog", "\320\237\320\273\320\276\321\202\320\275\320\276\321\201\321\202\321\214 \321\207\320\260\321\201\321\202\320\270\321\206 \320\263\321\200\321\203\320\275\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem78 = tableWidget_4->item(0, 1);
        ___qtablewidgetitem78->setText(QCoreApplication::translate("Dialog", "ro1", nullptr));
        QTableWidgetItem *___qtablewidgetitem79 = tableWidget_4->item(0, 2);
        ___qtablewidgetitem79->setText(QCoreApplication::translate("Dialog", "2,54", nullptr));
        QTableWidgetItem *___qtablewidgetitem80 = tableWidget_4->item(0, 3);
        ___qtablewidgetitem80->setText(QCoreApplication::translate("Dialog", "\320\263/\321\201\320\2743", nullptr));
        QTableWidgetItem *___qtablewidgetitem81 = tableWidget_4->item(1, 0);
        ___qtablewidgetitem81->setText(QCoreApplication::translate("Dialog", "\320\237\320\273\320\276\321\202\320\275\320\276\321\201\321\202\321\214 \320\263\321\200\321\203\320\275\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem82 = tableWidget_4->item(1, 1);
        ___qtablewidgetitem82->setText(QCoreApplication::translate("Dialog", "ro2", nullptr));
        QTableWidgetItem *___qtablewidgetitem83 = tableWidget_4->item(1, 2);
        ___qtablewidgetitem83->setText(QCoreApplication::translate("Dialog", "2,22", nullptr));
        QTableWidgetItem *___qtablewidgetitem84 = tableWidget_4->item(1, 3);
        ___qtablewidgetitem84->setText(QCoreApplication::translate("Dialog", "\320\263/\321\201\320\2743", nullptr));
        QTableWidgetItem *___qtablewidgetitem85 = tableWidget_4->item(2, 0);
        ___qtablewidgetitem85->setText(QCoreApplication::translate("Dialog", "\320\237\320\273\320\276\321\202\320\275\320\276\321\201\321\202\321\214 \321\201\321\203\321\205\320\276\320\263\320\276 \320\263\321\200\321\203\320\275\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem86 = tableWidget_4->item(2, 1);
        ___qtablewidgetitem86->setText(QCoreApplication::translate("Dialog", "ro3", nullptr));
        QTableWidgetItem *___qtablewidgetitem87 = tableWidget_4->item(2, 2);
        ___qtablewidgetitem87->setText(QCoreApplication::translate("Dialog", "1,981", nullptr));
        QTableWidgetItem *___qtablewidgetitem88 = tableWidget_4->item(2, 3);
        ___qtablewidgetitem88->setText(QCoreApplication::translate("Dialog", "\320\263/\321\201\320\2743", nullptr));
        QTableWidgetItem *___qtablewidgetitem89 = tableWidget_4->item(3, 0);
        ___qtablewidgetitem89->setText(QCoreApplication::translate("Dialog", "\320\237\320\276\321\200\320\270\321\201\321\202\320\276\321\201\321\202\321\214 ", nullptr));
        QTableWidgetItem *___qtablewidgetitem90 = tableWidget_4->item(3, 1);
        ___qtablewidgetitem90->setText(QCoreApplication::translate("Dialog", "por", nullptr));
        QTableWidgetItem *___qtablewidgetitem91 = tableWidget_4->item(3, 2);
        ___qtablewidgetitem91->setText(QCoreApplication::translate("Dialog", "11,25", nullptr));
        QTableWidgetItem *___qtablewidgetitem92 = tableWidget_4->item(3, 3);
        ___qtablewidgetitem92->setText(QCoreApplication::translate("Dialog", "%", nullptr));
        QTableWidgetItem *___qtablewidgetitem93 = tableWidget_4->item(4, 0);
        ___qtablewidgetitem93->setText(QCoreApplication::translate("Dialog", "\320\232\320\276\321\215\321\204. \320\277\320\276\321\200\320\270\321\201\321\202\320\276\321\201\321\202\320\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem94 = tableWidget_4->item(4, 1);
        ___qtablewidgetitem94->setText(QCoreApplication::translate("Dialog", "k por", nullptr));
        QTableWidgetItem *___qtablewidgetitem95 = tableWidget_4->item(4, 2);
        ___qtablewidgetitem95->setText(QCoreApplication::translate("Dialog", "0,15", nullptr));
        QTableWidgetItem *___qtablewidgetitem96 = tableWidget_4->item(4, 3);
        ___qtablewidgetitem96->setText(QCoreApplication::translate("Dialog", "-", nullptr));
        QTableWidgetItem *___qtablewidgetitem97 = tableWidget_4->item(5, 0);
        ___qtablewidgetitem97->setText(QCoreApplication::translate("Dialog", "\320\222\320\273\320\260\320\266\320\275\320\276\321\201\321\202\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem98 = tableWidget_4->item(5, 1);
        ___qtablewidgetitem98->setText(QCoreApplication::translate("Dialog", "wl", nullptr));
        QTableWidgetItem *___qtablewidgetitem99 = tableWidget_4->item(5, 2);
        ___qtablewidgetitem99->setText(QCoreApplication::translate("Dialog", "15,24", nullptr));
        QTableWidgetItem *___qtablewidgetitem100 = tableWidget_4->item(5, 3);
        ___qtablewidgetitem100->setText(QCoreApplication::translate("Dialog", "%", nullptr));
        tableWidget_4->setSortingEnabled(__sortingEnabled3);

        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_6), QCoreApplication::translate("Dialog", "Tab 2", nullptr));
        toolButton_8->setText(QCoreApplication::translate("Dialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214\n"
"\320\276\320\261\321\200\320\260\320\267\320\265\321\206", nullptr));
        toolButton_10->setText(QCoreApplication::translate("Dialog", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214\n"
"\320\274\320\276\320\275\320\276\320\273\320\270\321\202", nullptr));
        toolButton_12->setText(QCoreApplication::translate("Dialog", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214 \320\264\320\260\320\275\320\275\321\213\320\265\n"
"\321\215\320\272\321\201\320\277\320\265\321\200\320\270\320\274\320\265\320\275\321\202\320\260", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_3), QCoreApplication::translate("Dialog", "\320\274\320\276\320\275\320\276\320\273\320\270\321\202 (\320\277\321\200\320\276\320\261\320\260, \320\272\320\265\321\200\320\275)", nullptr));
        toolButton_4->setText(QCoreApplication::translate("Dialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214\n"
"", nullptr));
        toolButton_3->setText(QCoreApplication::translate("Dialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214\n"
"\320\274\320\276\320\275\320\276\320\273\320\270\321\202", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_4), QCoreApplication::translate("Dialog", "tmp", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Dialog: public Ui_Dialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TEMPDIALOG_H
