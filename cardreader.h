#ifndef CARDREADER_H
#define CARDREADER_H

#include <QObject>
#include <QSettings>
#include <QDebug>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>
#include <winscard.h>
#include <unistd.h>
#include <openssl/evp.h>
#include <openssl/aes.h>

class CardReader : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface","com.IDService.IdReaderInterface")

public:
    explicit CardReader(QObject *parent = nullptr);
    void readCard(); // Kart UID'sini okur
    void loadAuthenticationKey(QByteArray uuid);
    void authenticateWithCard();
    QString readEncryptedData();
    QByteArray decryptData(const QByteArray &encryptedData);
    QString processDecryptedData(const QByteArray &decryptedData);
    void checkCardId(QString cardId);

signals:
    void signalSendUid(QString cardId);
    void signalCardInfo(QString name, bool result);

public slots:
    void readingStatus(bool status);
    void incomingBarcodeId(QString id);
    void onCheckCardIdFinished(QNetworkReply *reply);

private:
    SCARDCONTEXT hContext;
    SCARDHANDLE hCard;
    DWORD dwActiveProtocol;
    LONG lResult;
    QString uid;
    QString lastUid;
    int isCardReaderCrypted=Qt::Unchecked;
    bool readingState=false;
    QNetworkAccessManager *networkManager;

    QString getCardUID(); // Kart UID'sini cihazdan okuma fonksiyonu
    QString readUID(SCARDHANDLE hCard);
    QByteArray getCardInformation();
};

#endif // CARDREADER_H
