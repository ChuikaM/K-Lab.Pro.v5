#include "mainwindow.h"
#include <QApplication>
#include <QtCore>
#include <QFile>
#include <stdio.h>
#include <QCommandLineParser>
#include <QMessageBox>

#define LOCAL_DEBUG_FLAG 0


int main (int argc, char *argv[])
{
    QApplication a (argc, argv);

    if (LOCAL_DEBUG_FLAG)
    {
        QString title = QString::fromUtf8 ("argv -- 1 -- ");
        QString text  = "";
        for (int i=0; i<argc; i++) text = text + QString (argv[i]) + QString ("\n");

        QMessageBox :: information (0, title, text);
    }

#ifdef __DELETED_FRAGMENT__
    char filename [1000] {""};
#endif /*__DELETED_FRAGMENT__*/
    bool noopen  = false;
    bool msword  = false;
    bool msexcel = false;

#ifdef __DELETED_FRAGMENT__
/*
    if (argc > 1) strcpy (filename, argv[1]);
    else          strcpy (filename, ""     );
*/
    if (argc > 1)
    {
        for (int i=1; i<argc; i++)
        {
            QString arg = argv [i];
            if (arg == "-noopen" ) noopen  = true;
            if (arg == "-msword" ) msword  = true;
            if (arg == "-msexcel") msexcel = true;
            if (arg.at(0) != '-' ) strcpy (filename, argv[i]);
qDebug () << "***** ReportTemplateEdit: argv [" << i << "] is " << argv[i];
        }
    }

qDebug () << "***** ReportTemplateEdit: FileName is " << filename;
#endif /*__DELETED_FRAGMENT__*/

    /* example of working with QCommandLineParser was taken in https://doc.qt.io/QT-5/qcommandlineparser.html */

//  QCoreApplication app (argc, argv);
//  QCoreApplication :: setApplicationName ("my-copy-program");
//  QCoreApplication :: setApplicationVersion ("1.0");

    QCommandLineParser parser;
    parser.setApplicationDescription ("Report's template editor");
    parser.addHelpOption    ();
    parser.addVersionOption ();
    parser.addPositionalArgument ("source"     , QCoreApplication::translate ("main", "Source file to copy."  ));
//  parser.addPositionalArgument ("destination", QCoreApplication::translate ("main", "Destination directory."));

    // A boolean option with a single name (-noopen)
    QCommandLineOption option_no_open ("noopen" , QCoreApplication::translate("main", "Disable File Open menu"));
    parser.addOption (option_no_open);
    QCommandLineOption option_msword  ("msword" , QCoreApplication::translate("main", "File format MS Word"));
    parser.addOption (option_msword );
    QCommandLineOption option_msexcel ("msexcel", QCoreApplication::translate("main", "File format MS Excel"));
    parser.addOption (option_msexcel);

#ifdef __DELETED_FRAGMENT__
    // A boolean option with multiple names (-f, --force)
    QCommandLineOption forceOption(QStringList() << "f" << "force",
            QCoreApplication::translate("main", "Overwrite existing files."));
    parser.addOption(forceOption);

    // An option with a value
    QCommandLineOption targetDirectoryOption(QStringList() << "t" << "target-directory",
            QCoreApplication::translate("main", "Copy all source files into <directory>."),
            QCoreApplication::translate("main", "directory"));
    parser.addOption(targetDirectoryOption);
#endif /*__DELETED_FRAGMENT__*/

    // Process the actual command line arguments given by the user
    parser.process (a);

    if (LOCAL_DEBUG_FLAG)
    {
        QString title = QString::fromUtf8 ("argv -- 2 -- ");
        QString text  = "";
        for (int i=0; i<argc; i++) text = text + QString (argv[i]) + QString ("\n");

        QMessageBox :: information (0, title, text);
    }

    const QStringList args = parser.positionalArguments();

    noopen  = parser.isSet (option_no_open);
    msword  = parser.isSet (option_msword );
    msexcel = parser.isSet (option_msexcel);

    // source is args.at(0), destination is args.at(1)
    QString qfilename = "";
    if (args.count() > 0) qfilename = args.at (0);



    QFile file(":/styles/styles/green.qss");
//  QFile file(":/styles/styles/old.qss");
    file.open(QFile::ReadOnly);

    QString styleSheet = QString::fromLatin1(file.readAll());
    a.setStyleSheet(styleSheet);
    file.close();

    MainWindow w;

    if (noopen) w.SetFileSelectingDisabled ();

    if (0);
    else if (msword ) w.SetFormatType (MainWindow::formatMSWord );
    else if (msexcel) w.SetFormatType (MainWindow::formatMSExcel);

//  if (strlen (filename) > 0)
    if (qfilename.size() > 0)
    {
        bool open_result = false;
//      QString qfilename_quoted = QString("\"") + qfilename + QString("\"");
        QString qfilename_quoted = qfilename;
        if (qfilename_quoted.at(0) != '\"') qfilename_quoted = QString("\"") + qfilename_quoted;
        int n = qfilename_quoted.size () - 1;
        if (qfilename_quoted.at(n) != '\"') qfilename_quoted = qfilename_quoted + QString ("\"");

//      w.SetTemplateFileName (QString("\"") + QString (filename) + QString("\""));
        if (LOCAL_DEBUG_FLAG) qDebug () << "SetTemplateFileName argument is: " << qfilename;
        w.SetTemplateFileName (qfilename);

        open_result = w.OpenTemplateFile ();
        if (!open_result)
        {
            QString title = QString::fromUtf8 ("Ошибка!");
//          QString text  = QString::fromUtf8 ("Не удалось открыть файл ") + qfilename_quoted;
            QString text  = QString::fromUtf8 ("Не удалось открыть файл ") + qfilename       ;

qDebug () << QDir::currentPath ();

            QMessageBox :: critical (0, title, text);
            return -1;
        }
    }
    w.show();

    return a.exec();
}
