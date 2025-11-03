/********************************************************************************
** Form generated from reading UI file 'dlg_onerecobjects.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLG_ONERECOBJECTS_H
#define UI_DLG_ONERECOBJECTS_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>

QT_BEGIN_NAMESPACE

class Ui_DBOneRecDialogObjects
{
public:
    QGridLayout *gridLayout_2;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnOk;
    QPushButton *btnCancel;
    QGridLayout *gridLayout_3;
    QLabel *lblTitleDescription;
    QSpacerItem *verticalSpacer;
    QLineEdit *edtName;
    QLineEdit *edtDescription;
    QLabel *lblID;
    QLabel *lblTitleID;
    QLabel *lblTitleName;
    QLabel *lblMainTitle;
    QLabel *label;

    void setupUi(QDialog *DBOneRecDialogObjects)
    {
        if (DBOneRecDialogObjects->objectName().isEmpty())
            DBOneRecDialogObjects->setObjectName(QString::fromUtf8("DBOneRecDialogObjects"));
        DBOneRecDialogObjects->resize(393, 206);
        gridLayout_2 = new QGridLayout(DBOneRecDialogObjects);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnOk = new QPushButton(DBOneRecDialogObjects);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/PICS/Ok.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnOk->setIcon(icon);

        horizontalLayout->addWidget(btnOk);

        btnCancel = new QPushButton(DBOneRecDialogObjects);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/PICS/Cancel.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnCancel->setIcon(icon1);

        horizontalLayout->addWidget(btnCancel);


        gridLayout->addLayout(horizontalLayout, 8, 1, 1, 1);

        gridLayout_3 = new QGridLayout();
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        lblTitleDescription = new QLabel(DBOneRecDialogObjects);
        lblTitleDescription->setObjectName(QString::fromUtf8("lblTitleDescription"));

        gridLayout_3->addWidget(lblTitleDescription, 0, 0, 1, 1);


        gridLayout->addLayout(gridLayout_3, 5, 0, 1, 1);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer, 7, 0, 1, 1);

        edtName = new QLineEdit(DBOneRecDialogObjects);
        edtName->setObjectName(QString::fromUtf8("edtName"));

        gridLayout->addWidget(edtName, 4, 1, 1, 1);

        edtDescription = new QLineEdit(DBOneRecDialogObjects);
        edtDescription->setObjectName(QString::fromUtf8("edtDescription"));

        gridLayout->addWidget(edtDescription, 5, 1, 1, 1);

        lblID = new QLabel(DBOneRecDialogObjects);
        lblID->setObjectName(QString::fromUtf8("lblID"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(lblID->sizePolicy().hasHeightForWidth());
        lblID->setSizePolicy(sizePolicy);

        gridLayout->addWidget(lblID, 3, 1, 1, 1);

        lblTitleID = new QLabel(DBOneRecDialogObjects);
        lblTitleID->setObjectName(QString::fromUtf8("lblTitleID"));
        sizePolicy.setHeightForWidth(lblTitleID->sizePolicy().hasHeightForWidth());
        lblTitleID->setSizePolicy(sizePolicy);

        gridLayout->addWidget(lblTitleID, 3, 0, 1, 1);

        lblTitleName = new QLabel(DBOneRecDialogObjects);
        lblTitleName->setObjectName(QString::fromUtf8("lblTitleName"));

        gridLayout->addWidget(lblTitleName, 4, 0, 1, 1);

        lblMainTitle = new QLabel(DBOneRecDialogObjects);
        lblMainTitle->setObjectName(QString::fromUtf8("lblMainTitle"));
        sizePolicy.setHeightForWidth(lblMainTitle->sizePolicy().hasHeightForWidth());
        lblMainTitle->setSizePolicy(sizePolicy);
        QFont font;
        font.setBold(true);
        font.setWeight(75);
        lblMainTitle->setFont(font);
        lblMainTitle->setLayoutDirection(Qt::LeftToRight);
        lblMainTitle->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(lblMainTitle, 0, 1, 1, 1);

        label = new QLabel(DBOneRecDialogObjects);
        label->setObjectName(QString::fromUtf8("label"));
        label->setPixmap(QPixmap(QString::fromUtf8(":/PICS/objects_2b.png")));
        label->setScaledContents(true);

        gridLayout->addWidget(label, 0, 0, 1, 1);


        gridLayout_2->addLayout(gridLayout, 0, 0, 1, 1);


        retranslateUi(DBOneRecDialogObjects);
        QObject::connect(btnOk, SIGNAL(clicked()), DBOneRecDialogObjects, SLOT(accept()));
        QObject::connect(btnCancel, SIGNAL(clicked()), DBOneRecDialogObjects, SLOT(reject()));

        QMetaObject::connectSlotsByName(DBOneRecDialogObjects);
    } // setupUi

    void retranslateUi(QDialog *DBOneRecDialogObjects)
    {
        DBOneRecDialogObjects->setWindowTitle(QCoreApplication::translate("DBOneRecDialogObjects", "Dialog", nullptr));
        btnOk->setText(QCoreApplication::translate("DBOneRecDialogObjects", "Ok", nullptr));
        btnCancel->setText(QCoreApplication::translate("DBOneRecDialogObjects", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
        lblTitleDescription->setText(QCoreApplication::translate("DBOneRecDialogObjects", "\320\237\320\276\321\217\321\201\320\275\320\265\320\275\320\270\321\217", nullptr));
        lblID->setText(QCoreApplication::translate("DBOneRecDialogObjects", "TextLabel", nullptr));
        lblTitleID->setText(QCoreApplication::translate("DBOneRecDialogObjects", "ID", nullptr));
        lblTitleName->setText(QCoreApplication::translate("DBOneRecDialogObjects", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\276\320\261\321\212\320\265\320\272\321\202\320\260", nullptr));
        lblMainTitle->setText(QCoreApplication::translate("DBOneRecDialogObjects", "TextLabel", nullptr));
        label->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class DBOneRecDialogObjects: public Ui_DBOneRecDialogObjects {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLG_ONERECOBJECTS_H
