#ifndef CRYPTER_H
#define CRYPTER_H

#include <QObject>
#include <QDebug>

#define REGISTRATION_KEY_1 "MOSTDORGEOTREST"
#define REGISTRATION_KEY_2 "TRESTGEODORMOST"


/*------------------------------------------------------------------*/
/* взято с https://github.com/kazak1377/QStringCrypter              */
/*------------------------------------------------------------------*/

//static const QString kEncryptorString = QString("encryption key"); //here is key to crypt/decrypt QString;
  static       QString kEncryptorString = QString("encryption key"); //here is key to crypt/decrypt QString;


/*------------------------------------------------------------------*/
/* взято с https://github.com/kazak1377/QStringCrypter              */
/*------------------------------------------------------------------*/

class Crypter : public QObject
{
    Q_OBJECT

public:

    static QString cryptString(QString toCrypt)
    {
        QString resultString = "";
        for ( int i = 0; i < toCrypt.length(); i++)
        {
            resultString.append(QString(QChar(toCrypt[i]).unicode()^QChar(kEncryptorString[keyIndex(i)]).unicode()));
        }
        return resultString;
    }
    static QString decryptString(QString toDecrypt)
    {
        QString resultString = "";
        for ( int i = 0; i < toDecrypt.length(); i++)
        {
            resultString.append(QString(QChar(toDecrypt[i]).unicode()^QChar(kEncryptorString[keyIndex(i)]).unicode()));
        }
        return resultString;
    }

    static void SetkEncryptorString (QString s) {kEncryptorString = s;}

private:

    Crypter(QObject *parent = 0);
    static int keyIndex(int index)
    { 
        int len = kEncryptorString.length();
        int multiple = index / len;
        if ( index >=  len ) {
            return index - (len * multiple);
        }
        return index;
    }

};


/*------------------------------------------------------------------*/
/* взято с http://www.prog.org.ru/topic_12154_0.html                */
/*------------------------------------------------------------------*/

QString stringEncrypt(QString strInput, QString strPassword);
 
 
/*------------------------------------------------------------------*/
/* взято с http://www.prog.org.ru/topic_12154_0.html                */
/*------------------------------------------------------------------*/

// Декодирование строки
QString stringDecrypt(QString strInput, QString strPassword);


#endif // CRYPTER_H
