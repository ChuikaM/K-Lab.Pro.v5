#include "softwareregistration.h"

#include "crypter.h"
#include "registrationdialog.h"
#include <QMessageBox>

// constructor
TSoftwareRegistration :: TSoftwareRegistration ()
{
    Registered = false;
    ExtraParamsString = "";
    CheckForRegistration ();
}
// destructor
TSoftwareRegistration :: ~TSoftwareRegistration ()
{
}


// Test for software registration
bool TSoftwareRegistration :: Check ()
{
    bool result = true ;
    if (IsNotRegistered ())
    {
        if (!GetRegistration ()) result = false;
    }
    return result;
}

// Clear registration rights if it needed
void TSoftwareRegistration :: Clear ()
{
    ClearRegistration ();
}

/*------------------------------------------------------------------*/
/**
 * @brief TSoftwareRegistration::GetRegistration - вызов окна ввода
 *        регистрационных
 *        данных и применение введённого кода активации
 * @return
 */
bool TSoftwareRegistration :: GetRegistration ()
{
    bool bOk;
    int  iOk;
    QString msg;
    QString activation_code = "";
    QString hdd_serial_code = "";
    QString calc_act_code   = "";
    QString comp_code = "";

    Q_UNUSED (bOk)
    Q_UNUSED (msg)

    // считываем привязку к аппаратной платформе: HDD ID
    hdd_serial_code = GetHardwareID ();

    // получение кода rjvgm.nthfпутём шифрования HDD ID ключевым словом 1
//  Crypter::SetkEncryptorString (REGISTRATION_KEY_1);
//  comp_code = Crypter::cryptString (hdd_serial_code);
    comp_code = stringEncrypt (hdd_serial_code, REGISTRATION_KEY_1);

    // запрос на ввод регистрационного кода
    RegistrationDialog *pDlg = new RegistrationDialog (0);
    pDlg->SetCompCode (comp_code);
    iOk = pDlg->exec ();
    if (iOk != QDialog::Accepted)
    {
        // пользователь нажал Cancel
        return false;
    }
    else
    {
        // пользователь нажал Ok

        // считывание введённого пользователем кода активации
        activation_code = pDlg->GetActivationCode ();

        // очищаем строку дополнительных параметров, считываемых из кода активации
        ExtraParamsString = "";

        // выбираем из введённого кода активации строку дополнительных параметров,
        // если она там присутствует
        int extra_symbol_idx = activation_code.lastIndexOf ((QChar) '#');
        if (extra_symbol_idx != -1)
        {
            // если признак наличия доп. параметров найден, то копируем
            // подстроку в ExtraParamsString
            int right_symbols_count = activation_code.count () - extra_symbol_idx;
            ExtraParamsString = activation_code.right (right_symbols_count);
            // а из исходной строки кода активации удаляем всё, что относится
            // к подстроке доп. параметров
            activation_code = activation_code.left (extra_symbol_idx);
        }

        // получение расчётного кода путём шифрования HDD ID ключевым словом 2
        calc_act_code = stringEncrypt (hdd_serial_code, REGISTRATION_KEY_2);

        // сравнение расчётного кода активации и считанного из реестра
        if (calc_act_code == activation_code)
        {
            Registered = true ;

            QMessageBox msgBox;
            msgBox.setText ("Программа успешно активирована!");
            msgBox.setIcon (QMessageBox::Information);
            msgBox.exec ();
        }
        else
        {
            Registered = false;

            QMessageBox msgBox;
            msgBox.setText ("Введён неверный код активации!");
            msgBox.setIcon (QMessageBox::Critical);
            msgBox.exec ();
        }
    }

    // сохранение кода активации в реестре, если он оказался верным
    if (Registered)
    {
        QSettings settings (QDir(qApp->applicationDirPath()).filePath("options.ini"));
        settings.setValue ("LegalKey", activation_code);
    }

    return Registered;


#ifdef __DELETED_FRAGMENT__

    // запрос на ввод регистрационного кода
    msg = "Код Вашего компьютера:\n\n" +
          comp_code + "\n\n"
          "Сообщите его производителю ПСН для получения кода Активации\n\n" +
          "Введите код активации:";

    QString str = QInputDialog::getText
    (
        0,
        "Регистрация",
        msg,
        QLineEdit::Normal,
        "xxxx-xxxx-xxxx-xxxx-xxxx",
        &bOk
    );

    if (!bOk)
    {
        // пользователь нажал Cancel
        return false;
    }
    else if (str == REGISTRATION_STRING)
    {
        // регистрация пройдена успешно
        QMessageBox msgBox;
        msgBox.setText ("Регистрация пройдена успешно!");
        msgBox.exec ();

        // сохранение признака успешной регистрации
        QSettings settings (QDir(qApp->applicationDirPath()).filePath("options.ini"));
        settings.setValue ("LegalKey", (int)1);

        Registered = true;

        // возвращаем ответ "программа зарегистрирована"
        return true;
    }
    else
    {
        // регистрация не пройдена
        // регистрация пройдена успешно
        QMessageBox msgBox;
        msgBox.setText ("Введён неверный регистрационный код!");
        msgBox.exec ();

        return false;
    }
#endif /*__DELETED_FRAGMENT__*/

}
/*------------------------------------------------------------------*/
/**
 * @brief TSoftwareRegistration::CheckForRegistration - проверка,
 *        является ли
 *        данная копия программы зарегистрированной
 * @return true если зарегистрирована, иначе false
 */
bool TSoftwareRegistration :: CheckForRegistration ()
{
    QString activation_code = "";
    QString hdd_serial_code = "";
//  int i = 0;
    QString calc_act_code   = "";
//  QStringList cmd_result_lines;

    // читаем реестр на предмет наличия введённого кода активации
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("LegalKey"))
    {
        activation_code = settings.value("LegalKey").toString();
    }
    else
    {
        Registered = false;
        return Registered;
    }

    // считываем привязку к аппаратной платформе: HDD ID
    hdd_serial_code = GetHardwareID ();
//  qDebug () << "SourceString is: " << hdd_serial_code;

    // получение расчётного кода путём шифрования HDD ID ключевым словом 2
//  Crypter::SetkEncryptorString (REGISTRATION_KEY_2);
//  calc_act_code = Crypter::cryptString (hdd_serial_code);
    calc_act_code = stringEncrypt (hdd_serial_code, REGISTRATION_KEY_2);
//  qDebug () << "crypted is: " << calc_act_code;
    QString tmp_s = stringDecrypt (calc_act_code  , REGISTRATION_KEY_2);
//  qDebug () << "decrypted is: " << tmp_s;

    // сравнение расчётного кода активации и считанного из реестра
    if (calc_act_code == activation_code)
    {
        Registered = true ;
    }
    else
    {
        Registered = false;
    }
    return Registered;
}

bool TSoftwareRegistration :: ClearRegistration ()
{
//  qDebug () << "ClearRegistration";

    Registered = false;

    // находим реестр, содержащий код активации
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("LegalKey"))
    {
//      qDebug () << "settings.contains LegalKey";

        QString void_value = "Not registered";
//      settings.value("LegalKey").setValue (void_value);
        settings.setValue("LegalKey", void_value);
        settings.sync ();
    }
    else
    {
        return false;
    }

    return true;
}

/*------------------------------------------------------------------*/
/* Новый вариант считывания ID HDD, реализован в diskid32.cpp */
long getHardDriveComputerID ();


/**
 * @brief MainWindow::GetHardwareID - считывание строки привязки к
 *        аппаратной платформе
 * @return Возвращает строку, привязанную к данному компьютеру
 */
QString TSoftwareRegistration :: GetHardwareID ()
{
    QString hdd_serial_code = "";
    QString cmd_result_text = "";
    int i;

    Q_UNUSED (i)

    // считываем привязку к аппаратной платформе: HDD ID

/* !!!ATT!!! Первоначальный вариант (не срабатывает на Windows XP)
             Новый вариант считывания ID HDD реализован в diskid32.cpp

    QString Cmd = tr("wmic diskdrive get SerialNumber /VALUE");
    QProcess *Process= new QProcess(this);
    Process->start (Cmd);
//  if(!Process->waitForFinished())  ui->btnTest->setText("Error");
    Process->waitForFinished ();
    QByteArray BA = Process->readAll();
    QTextStream TextStream (&BA);
    TextStream.setCodec ("IBM-866");
    cmd_result_text = TextStream.readAll();
    qDebug () << cmd_result_text;
    QTextStream in (&cmd_result_text, QIODevice::ReadOnly | QIODevice::Text);
    while(!in.atEnd())
    {
        QString s  = in.readLine();
        QString s0 = "SerialNumber=";
//      cmd_result_lines << s;
//      qDebug () << cmd_result_lines.at(i);
        i++;

        if (s.contains (s0))
        {
            s.remove (0, s0.size());
            hdd_serial_code = s;
            break;
        }
    }
    qDebug () << "SourceString is: " << hdd_serial_code;
*/

    hdd_serial_code = QString :: number (getHardDriveComputerID());

    return hdd_serial_code;
}
