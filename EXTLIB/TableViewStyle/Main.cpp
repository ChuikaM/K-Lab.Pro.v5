//================================================================================
// Main.cpp
//================================================================================

#include <QApplication>
#include <QStyleOptionViewItemV4>
#include <QCommonStyle>
#include <QLinearGradient>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QRect>
#include <QPen>
#include <QDialog>
#include <QVBoxLayout>
#include <QTableView>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QTreeView>
#include <QStyleFactory>

#include "Style.h"


//================================================================================
// main()
//================================================================================
int main(int argc, char *argv[]) {
  QApplication a(argc, argv);

  QDialog *window = new QDialog(NULL);

  window->setAttribute(Qt::WA_DeleteOnClose);
  window->resize(550, 400);

  QVBoxLayout *lw = new QVBoxLayout(window);

  QTableView *tbv = new QTableView(window);

  tbv->setStyle(new Style);

  tbv->setAlternatingRowColors(true);
  //tbv->setSelectionMode(QAbstractItemView::SingleSelection);
  //tbv->setSelectionBehavior(QAbstractItemView::SelectRows);

  tbv->horizontalHeader()->setFixedHeight(24);
  tbv->verticalHeader()->setDefaultSectionSize(22);

  tbv->setStyleSheet("QTableView {background-color: #FFFFF0; alternate-background-color: #FFE0B0}");

  lw->addWidget(tbv);

  QTreeView *trv = new QTreeView(window);

  trv->setAlternatingRowColors(true);
  //trv->setSelectionMode(QAbstractItemView::SingleSelection);
  //trv->setSelectionBehavior(QAbstractItemView::SelectRows);
  trv->setStyleSheet("QTreeView {background-color: #FFFFF0; alternate-background-color: #FFE0B0}");

  lw->addWidget(trv);

  QStandardItemModel *model = new QStandardItemModel(6, 3, window);

  model->setData(model->index(0,0), QVariant("Дикий век"));
  model->setData(model->index(1,0), QVariant("Грубые нравы"));
  model->setData(model->index(2,0), QVariant("Романтизма нет"));
  model->setData(model->index(3,0), QVariant("А вы ноктюрн"));
  model->setData(model->index(4,0), QVariant("сыграть смогли бы"));
  model->setData(model->index(5,0), QVariant("из флейты водосточных труб?"));
  model->setData(model->index(0,1), QVariant(1111.111));
  model->setData(model->index(1,1), QVariant(2222.222));
  model->setData(model->index(2,1), QVariant(3333.333));
  model->setData(model->index(3,1), QVariant(4444.444));
  model->setData(model->index(4,1), QVariant(5555.555));
  model->setData(model->index(5,1), QVariant(1234.567));
  model->setData(model->index(0,2), QVariant("11.11.2011"));
  model->setData(model->index(1,2), QVariant("01.01.2014"));
  model->setData(model->index(1,2), QVariant("07.02.2014"));
  model->setData(model->index(2,2), QVariant("03.03.2014"));
  model->setData(model->index(3,2), QVariant("04.04.2014"));
  model->setData(model->index(4,2), QVariant("05.05.2014"));
  model->setData(model->index(5,2), QVariant("31.12.2014"));

  model->setData(model->index(1,0), QColor(255, 0, 0), Qt::BackgroundColorRole);
  model->setData(model->index(1,1), QColor(0, 255, 0), Qt::BackgroundColorRole);

  model->setData(model->index(2,0), QColor(64, 255, 255), Qt::BackgroundColorRole);
  model->setData(model->index(2,1), QColor(255, 0, 255), Qt::BackgroundColorRole);

  tbv->setModel(model);
  trv->setModel(model);

  tbv->setColumnWidth(0, 300);
  tbv->setColumnWidth(1, 100);
  tbv->setColumnWidth(2, 100);

  trv->setColumnWidth(0, 300);
  trv->setColumnWidth(1, 100);
  trv->setColumnWidth(2, 100);

  window->show();

  return a.exec();
}  // main()
