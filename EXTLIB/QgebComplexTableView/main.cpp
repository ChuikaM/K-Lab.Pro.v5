/*
Copyright (c) 2010, Геннадий Берман (http://genberm.narod.ru)
All rights reserved.

Данное программное обеспечение предоставляется на условиях "AS IS".
Разрешается свободное использование, распространение и модификация программы,
с целью ее дальнейшего использования, при условии соблюдения вышеупомянутого
авторского права.

Никакие гарантии не обеспечиваются. Никакой ответственности за прямые,
косвенные или любые другие убытки, возникшие из-за использования данного
программного обеспечения, автор не несет.
*/
#include <QtWidgets>
#include <QApplication>
#include "mainwindow.h"
#include <QTextCodec>
#include <QDesktopWidget>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QTextCodec *codec = QTextCodec::codecForName("utf-8");
#ifndef HAVE_QT5
    QTextCodec::setCodecForTr(codec);
    QTextCodec::setCodecForCStrings(codec);
#endif /*HAVE_QT5*/
    QTextCodec::setCodecForLocale(codec);
    MainWindow w;
    w.resize(1000, 800);
    QDesktopWidget desktopWidget;
    QRect r = desktopWidget.screenGeometry();
    w.setGeometry((r.width()-w.width())/2,(r.height()-w.height())/2,w.width(),w.height());
    w.show();
    return a.exec();
}
