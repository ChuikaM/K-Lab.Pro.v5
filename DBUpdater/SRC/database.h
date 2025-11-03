#ifndef DATABASE_H
#define DATABASE_H

#include <QtCore>
#include <QObject>
#include <QSqlDatabase>

class TDataBase : public QObject
{
    Q_OBJECT

  public:

    /*------------------------------------------------------------------*/
    /// @name конструкторы и деструктор
    /// @{

    explicit TDataBase (QObject *parent = 0, QString argDBConnectionName = "LigaDBProbaSelect");
   ~TDataBase ();

    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы работы с соединением с базою данных
    /// @{

    /// @brief SetFileName - Задание имени файла базы данных
    /// @param s - имя файла базы данных
    void    SetFileName (QString s);
    /// @brief GetFileName - Считывание имени файла базы данных
    /// @return имя файла базы данных
    QString GetFileName ();
    /// @brief ConnectDB - Соединение с базою данных c использованием ранее
    ///                    введённого имени файла (см. SetDBFileName).
    /// @return true если подключение произошло, false в противоположном случае
    bool Connect     ();
    /// @brief ConnectWithDialog - Соединение с базою данных. Будет
    ///                    открыт диалог выбора имени файла базы данных.
    ///                    Если ранее уже была открыта другая база дан-
    ///                    ных, то будет сделан запрос, нужно ли её за-
    ///                    крыть и открыть новую, либо же оставить всё
    ///                    как есть.
    /// @return true если произошло подключение к новой базе данных.
    ///              если подключение не состоялось или было выбрано
    ///              решение оставить уже существовавшее соединение,
    ///              то будет возвращено false
    bool ConnectWithDialog ();
    /// @brief Disconnect - Отcоединение от базы данных
    void Disconnect  ();
    /// @brief IsConnected - Проверка наличия соединения с базою данных
    /// @return true если в данный момент есть подключение к базе данных, false в противоположном случае
    bool IsConnected ();
    /// @brief GetDB - Получение элемента, позволяющего использовать базу данных
    QSqlDatabase GetDB ();
    /// @brief CreateDB - создание новой пустой базы данных c использованием ранее
    ///                    введённого имени файла (см. SetDBFileName).
    /// @return true если создание произошло, false в противоположном случае
    bool CreateDB ();
    /// \brief SavePathToFileArchieve - сохранение в БД пути к месту хранения файлового архива
    /// \param Path - абсолютный путь к файловому архиву
    /// \return true в случае успешного сохранения пути в БД
    bool SavePathToFileArchieve (QString  Path);
    /// \brief ReadPathToFileArchieve - считывание из БД пути к месту хранения файлового архива
    /// \param Path - абсолютный путь к файловому архиву
    /// \return true в случае успешного считывания пути из БД
    bool ReadPathToFileArchieve (QString &Path);
    /// \brief SavePathToReports - сохранение в БД пути к месту
    ///        хранения отчётов
    /// \param Path - абсолютный путь к хранилищу отчётов
    /// \return true в случае успешного сохранения пути в БД
    bool SavePathToReports (QString  Path);
    /// \brief ReadPathToReports - считывание из БД пути к месту
    ///        хранения отчётов
    /// \param Path - абсолютный путь к хранилищу отчётов
    /// \return true в случае успешного считывания пути из БД
    bool ReadPathToReports (QString &Path);

    /// @}

signals:

    void SignalDBOpened (); ///< Сигнал о том, что произошло открытие базы данных
    void SignalDBClosed (); ///< Сигнал о том, что произошло закрытие базы данных

public slots:

private:
    /* Элементы для работы с базою данных */
    QString DBConnectionName; ///< уникальное имя соединения с БД, позволяющее открывать
                              ///  одновременно несколько баз данных
                              ///  !!!ATT!!! не является именем файла БД

    void         DBconstructor (); ///< функция для использования в конструкторе -
                                   ///< инициализация всех элементов для работы с базою данных
    void         DBdestructor  (); ///< функция для использования в деструкторе  -
                                   ///< деинициализация всех элементов для работы с базою данных

    QString      DBFileName   ;    ///< имя файла базы данных
    QSqlDatabase DB           ;    ///< объект, обеспечивающий доступ к базе данных
    bool         DBIsConnected;    ///< признак наличия соединения с базою данных

    int     LastErrCode;
    QString ErrText (int ErrCode);

};

#endif // DATABASE_H
