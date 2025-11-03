#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include "database.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void on_actionExit_triggered();
    void on_actionAbout_triggered();
    void on_actionOpen_triggered();
    void on_actionClose_triggered();
    void on_actionAbout_DataBase_triggered();
    void on_actionTest_triggered();

    void on_actionBy_step_Verbose_mode_triggered();

    void on_actionDeleteAllData_triggered();

private:
    Ui::MainWindow *ui;

    // Messages in the status bar
    QLabel *pStatusLabelPermanent;
    QLabel *pStatusLabel1;
    QLabel *pStatusLabel2;

    QString DBNameForTest;

    TDataBase DBForTest;

    void ShowStatus ();

    bool Test01 ();    // Тестированиен методов для получения списков ID записей в основных таблицах базы данных
    bool Test02 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) объекта
    bool Test03 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) скважины
    bool Test04 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) пробы
    bool Test05 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) образца
    bool Test06 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) описателей данных эксперимента PRS3
    bool Test07 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) описателей данных эксперимента CMPRS
    bool Test08 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) описателей данных эксперимента SHEAR
    bool Test08A ();   // Тестирование функций транзакций (добавления, правки, чтения и удаления) описателей данных эксперимента SLUMP

    bool Test09 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) обработок трёхосного сжатия fi, c, e
    bool Test10 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) обработок трёхосного сжатия fi, c
    bool Test11 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) обработок трёхосного сжатия        e
    bool Test12 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) обработок трёхосного сжатия cu
    bool Test13 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) обработок компрессионного сжатия
    bool Test14 ();    // Тестирование функций транзакций (добавления, правки, чтения и удаления) обработок одноплоскостного среза

    bool Test15 ();    // Тестирование функций удаления обработок, относящихся к заданной пробе. Трёхосное сжатие fi, c, e
    bool Test16 ();    // Тестирование функций удаления обработок, относящихся к заданной пробе. Трёхосное сжатие fi, c
    bool Test17 ();    // Тестирование функций удаления обработок, относящихся к заданной пробе. Трёхосное сжатие        e
    bool Test18 ();    // Тестирование функций удаления обработок, относящихся к заданной пробе. Трёхосное сжатие cu
    bool Test19 ();    // Тестирование функций удаления обработок, относящихся к заданной пробе. Компреccионное сжатие
    bool Test20 ();    // Тестирование функций удаления обработок, относящихся к заданной пробе. Одноплоскостной срез

    bool Test21 ();    // Тестирование функций редактирования и удаления имен отчётов. Трёхосное сжатие fi, c, e
    bool Test22 ();    // Тестирование функций редактирования и удаления имен отчётов. Трёхосное сжатие fi, c
    bool Test23 ();    // Тестирование функций редактирования и удаления имен отчётов. Трёхосное сжатие        e
    bool Test24 ();    // Тестирование функций редактирования и удаления имен отчётов. Трёхосное сжатие cu
    bool Test25 ();    // Тестирование функций редактирования и удаления имен отчётов. Компреccионное сжатие
    bool Test26 ();    // Тестирование функций редактирования и удаления имен отчётов. Одноплоскостной срез

    bool Test27 ();    // Тестирование функций ForcedDelDataSinceObrazec и DeleteAllProcessingHavingObrazec

    bool Test28 ();    // Тестирование функций GetProcessByProba_XXX

    bool Test29 ();    // Тестирование функций OnbrazecHasExperimentData_XXX
    bool Test30 ();    // Тестирование функций ObrazecUsedInPrcess_XXX

    bool Test31 ();    // Тестирование функций GetIdxForNew_XXX
    bool Test32 ();    // Тестирование функций GetChildsIDList_XXX

    bool TestXX ();    // Шаблон функции тестирования xxxxxxxxxxxxxxxxxxx. yyyyyyyyyyyyyyyyyyyyyyyyy

    QString TestName;
    QString TestDescription;
    int     SubStepNo  ;
    QString SubStepName;
    int     ErrorCodeExpected;
    QString ErrorTextExpected;

    void ShowMessageForSubStep (QString Msg);
//  void LastOperationErrorMessageShow                        (TDataBase &argDataBase) {ShowMessageForSubStep (argDataBase.GetLastErrText());}
    void LastOperationErrorMessageShow                        (TDataBase &argDataBase);
    bool TestForWrongAttemptResults (bool LastOperationResult, TDataBase &argDataBase);

    bool IsByStepVerboseMode ();

    bool IsEqualAndMayBeNaN (double &A, double &B);

    bool IsTwoProcessEqual (TDBTableProcess_Prs3  process_original, TDBTableProcess_Prs3  process_readed);
    bool IsTwoProcessEqual (TDBTableProcess_Cmprs process_original, TDBTableProcess_Cmprs process_readed);
    bool IsTwoProcessEqual (TDBTableProcess_Shear process_original, TDBTableProcess_Shear process_readed);
    bool IsTwoProcessEqual (TDBTableProcess_FrozenCmprs process_original, TDBTableProcess_FrozenCmprs process_readed);
    bool IsTwoProcessEqual (TDBTableProcess_Universal process_original, TDBTableProcess_Universal process_readed);

    void PrintTwoProcess (TDBTableProcess_Prs3  process_original, TDBTableProcess_Prs3  process_readed);
    void PrintTwoProcess (TDBTableProcess_Cmprs process_original, TDBTableProcess_Cmprs process_readed);
    void PrintTwoProcess (TDBTableProcess_Shear process_original, TDBTableProcess_Shear process_readed);
    void PrintTwoProcess (TDBTableProcess_FrozenCmprs process_original, TDBTableProcess_FrozenCmprs process_readed);
    void PrintTwoProcess (TDBTableProcess_Universal process_original, TDBTableProcess_Universal process_readed);

    void PrintOneProcess (TDBTableProcess_Prs3  process_original);
    void PrintOneProcess (TDBTableProcess_Cmprs process_original);
    void PrintOneProcess (TDBTableProcess_Shear process_original);
    void PrintOneProcess (TDBTableProcess_FrozenCmprs process_original);
    void PrintOneProcess (TDBTableProcess_Universal process_original);

    bool SelectRandomObject    (int &aObjectID   );
    bool SelectRandomSkvazhina (int &aSkvazhinaID);
    bool SelectRandomProba     (int &aProbaID    );
    bool SelectRandomObrazec   (int &aObrazecID  );

    /*------------------------------------------------------------------*/
    static void ShowMsg (QString txt);
    static void ShowWrn (QString txt);
    static void ShowErr (QString txt);

};

#endif // MAINWINDOW_H
