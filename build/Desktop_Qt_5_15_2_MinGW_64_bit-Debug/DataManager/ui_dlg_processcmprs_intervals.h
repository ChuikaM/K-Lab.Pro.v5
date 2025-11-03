/********************************************************************************
** Form generated from reading UI file 'dlg_processcmprs_intervals.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_PROCESSCMPRS_INTERVALS_H
#define UI_DLG_PROCESSCMPRS_INTERVALS_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_DialogProcessCmprsIntervals
{
public:
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_2;
    QTableWidget *tblObjects;
    QVBoxLayout *verticalLayout;
    QPushButton *btnEdit;
    QPushButton *btnAdd;
    QPushButton *btnDel;
    QSpacerItem *verticalSpacer;
    QPushButton *btnSaveToFile;
    QPushButton *btnLoadFromFile;
    QPushButton *btnDiscardChanges;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnOk;
    QPushButton *btnCancel;

    void setupUi(QDialog *DialogProcessCmprsIntervals)
    {
        if (DialogProcessCmprsIntervals->objectName().isEmpty())
            DialogProcessCmprsIntervals->setObjectName(QString::fromUtf8("DialogProcessCmprsIntervals"));
        DialogProcessCmprsIntervals->resize(545, 368);
        gridLayout = new QGridLayout(DialogProcessCmprsIntervals);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label = new QLabel(DialogProcessCmprsIntervals);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_3->addWidget(label);


        verticalLayout_3->addLayout(horizontalLayout_3);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        tblObjects = new QTableWidget(DialogProcessCmprsIntervals);
        if (tblObjects->columnCount() < 3)
            tblObjects->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tblObjects->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tblObjects->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tblObjects->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        if (tblObjects->rowCount() < 4)
            tblObjects->setRowCount(4);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tblObjects->setVerticalHeaderItem(0, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tblObjects->setVerticalHeaderItem(1, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tblObjects->setVerticalHeaderItem(2, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tblObjects->setVerticalHeaderItem(3, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tblObjects->setItem(0, 0, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        tblObjects->setItem(0, 1, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        tblObjects->setItem(0, 2, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        tblObjects->setItem(1, 0, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        tblObjects->setItem(1, 1, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        tblObjects->setItem(1, 2, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        tblObjects->setItem(2, 0, __qtablewidgetitem13);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        tblObjects->setItem(2, 1, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        tblObjects->setItem(2, 2, __qtablewidgetitem15);
        QTableWidgetItem *__qtablewidgetitem16 = new QTableWidgetItem();
        tblObjects->setItem(3, 0, __qtablewidgetitem16);
        QTableWidgetItem *__qtablewidgetitem17 = new QTableWidgetItem();
        tblObjects->setItem(3, 1, __qtablewidgetitem17);
        QTableWidgetItem *__qtablewidgetitem18 = new QTableWidgetItem();
        tblObjects->setItem(3, 2, __qtablewidgetitem18);
        tblObjects->setObjectName(QString::fromUtf8("tblObjects"));
        tblObjects->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tblObjects->setAlternatingRowColors(true);
        tblObjects->setSelectionMode(QAbstractItemView::SingleSelection);
        tblObjects->setSelectionBehavior(QAbstractItemView::SelectRows);
        tblObjects->horizontalHeader()->setCascadingSectionResizes(true);
        tblObjects->horizontalHeader()->setHighlightSections(true);

        horizontalLayout_2->addWidget(tblObjects);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        btnEdit = new QPushButton(DialogProcessCmprsIntervals);
        btnEdit->setObjectName(QString::fromUtf8("btnEdit"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/Edit.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnEdit->setIcon(icon);
        btnEdit->setIconSize(QSize(20, 20));

        verticalLayout->addWidget(btnEdit);

        btnAdd = new QPushButton(DialogProcessCmprsIntervals);
        btnAdd->setObjectName(QString::fromUtf8("btnAdd"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Add.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnAdd->setIcon(icon1);
        btnAdd->setIconSize(QSize(20, 20));

        verticalLayout->addWidget(btnAdd);

        btnDel = new QPushButton(DialogProcessCmprsIntervals);
        btnDel->setObjectName(QString::fromUtf8("btnDel"));
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btnDel->sizePolicy().hasHeightForWidth());
        btnDel->setSizePolicy(sizePolicy);
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/PICS/Del.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDel->setIcon(icon2);
        btnDel->setIconSize(QSize(20, 20));

        verticalLayout->addWidget(btnDel);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        btnSaveToFile = new QPushButton(DialogProcessCmprsIntervals);
        btnSaveToFile->setObjectName(QString::fromUtf8("btnSaveToFile"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/PICS/FILE_Save_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnSaveToFile->setIcon(icon3);

        verticalLayout->addWidget(btnSaveToFile);

        btnLoadFromFile = new QPushButton(DialogProcessCmprsIntervals);
        btnLoadFromFile->setObjectName(QString::fromUtf8("btnLoadFromFile"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/PICS/FILE_Open_m.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnLoadFromFile->setIcon(icon4);

        verticalLayout->addWidget(btnLoadFromFile);

        btnDiscardChanges = new QPushButton(DialogProcessCmprsIntervals);
        btnDiscardChanges->setObjectName(QString::fromUtf8("btnDiscardChanges"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/PICS/graph_prepare_05.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnDiscardChanges->setIcon(icon5);

        verticalLayout->addWidget(btnDiscardChanges);


        horizontalLayout_2->addLayout(verticalLayout);


        verticalLayout_2->addLayout(horizontalLayout_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnOk = new QPushButton(DialogProcessCmprsIntervals);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/PICS/Ok.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnOk->setIcon(icon6);

        horizontalLayout->addWidget(btnOk);

        btnCancel = new QPushButton(DialogProcessCmprsIntervals);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/PICS/Cancel.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCancel->setIcon(icon7);

        horizontalLayout->addWidget(btnCancel);


        verticalLayout_2->addLayout(horizontalLayout);


        verticalLayout_3->addLayout(verticalLayout_2);


        gridLayout->addLayout(verticalLayout_3, 0, 0, 1, 1);


        retranslateUi(DialogProcessCmprsIntervals);

        QMetaObject::connectSlotsByName(DialogProcessCmprsIntervals);
    } // setupUi

    void retranslateUi(QDialog *DialogProcessCmprsIntervals)
    {
        DialogProcessCmprsIntervals->setWindowTitle(QCoreApplication::translate("DialogProcessCmprsIntervals", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265 \321\200\320\260\321\201\321\207\321\221\321\202\320\275\321\213\321\205 \320\270\320\275\321\202\320\265\321\200\320\262\320\260\320\273\320\276\320\262 \320\275\320\260\320\277\321\200\321\217\320\266\320\265\320\275\320\270\321\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tblObjects->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "No", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tblObjects->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "P i-1 (\320\272\320\237\320\260)", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tblObjects->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "P i (\320\272\320\237\320\260)", nullptr));

        const bool __sortingEnabled = tblObjects->isSortingEnabled();
        tblObjects->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem3 = tblObjects->item(0, 0);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "1", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tblObjects->item(0, 1);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "0", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tblObjects->item(0, 2);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "100", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tblObjects->item(1, 0);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "2", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tblObjects->item(1, 1);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "100", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = tblObjects->item(1, 2);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "200", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = tblObjects->item(2, 0);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "3", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = tblObjects->item(2, 1);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "200", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = tblObjects->item(2, 2);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "400", nullptr));
        QTableWidgetItem *___qtablewidgetitem12 = tblObjects->item(3, 0);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "4", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = tblObjects->item(3, 1);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "400", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = tblObjects->item(3, 2);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "800", nullptr));
        tblObjects->setSortingEnabled(__sortingEnabled);

        btnEdit->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "\320\240\320\265\320\264\320\260\320\272\321\202.", nullptr));
        btnAdd->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        btnDel->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        btnSaveToFile->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214 \320\262 \321\204\320\260\320\271\320\273", nullptr));
        btnLoadFromFile->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "\320\227\320\260\320\263\321\200\321\203\320\267\320\270\321\202\321\214 \320\270\320\267 \321\204\320\260\320\271\320\273\320\260", nullptr));
        btnDiscardChanges->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "\320\222\320\265\321\200\320\275\321\203\321\202\321\214 \320\262 \321\201\320\276\320\276\321\202\320\262.\n"
" c \320\262\321\213\320\263\321\200\321\203\320\267\320\272\320\276\320\271", nullptr));
        btnOk->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "Ok", nullptr));
        btnCancel->setText(QCoreApplication::translate("DialogProcessCmprsIntervals", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DialogProcessCmprsIntervals: public Ui_DialogProcessCmprsIntervals {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_PROCESSCMPRS_INTERVALS_H
