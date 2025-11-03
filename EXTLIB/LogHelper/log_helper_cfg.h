/**
 *  Файл настройки программного лога log_helper
 *  Это НЕ интерфейсный файл, его НЕ требуется
 *  включать в пользовательские файлы, где
 *  вызывается log_helper
 **/

#define PRGLOG_FOLDER        "ProgramLog"
#define FILENAME_PREFIX      "log"
#define FILENAME_DATE_FORMAT "yyyy_MM_dd"
//#define FILENAME_TIME_FORMAT "hh:mm:ss.zzz"
#define FILENAME_TIME_FORMAT "hh:mm:ss"
#define FILENAME_EXTENSION   "txt"

#define DELETE_OLD_LOG_AFTER_INTERVAL_DAYS    0
#define DELETE_OLD_LOG_AFTER_INTERVAL_HOURS   2
#define MIN_NUMBER_OF_NON_REMOVABLE_OLD_FILES 5


#define MAX_RECORDS_IN_ONE_FILE 10

