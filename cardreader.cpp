#include "cardreader.h"

CardReader::CardReader(QObject *parent)
    : QObject{parent}
{
    QSettings cardSettings("Setting","CardReaderSettings");
    isCardReaderCrypted = cardSettings.value("CardReaderCrypted").toInt();
    qDebug() << isCardReaderCrypted;

    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished, this, &CardReader::onCheckCardIdFinished);
    
    readingState = true; // Testing için aktif edildi
}

void CardReader::checkCardId(QString cardId)
{
    QUrl url("https://api.yourdomain.com/check_card_id");
    QUrlQuery query;
    query.addQueryItem("pi_card_id", cardId);
    url.setQuery(query);

    QNetworkRequest request(url);
    // SSL sertifika hatalarını yoksaymak gerekebilir (test amaçlı)
    QSslConfiguration conf = request.sslConfiguration();
    conf.setPeerVerifyMode(QSslSocket::VerifyNone);
    request.setSslConfiguration(conf);

    qDebug() << "Requesting URL:" << url.toString();
    networkManager->get(request);
}

void CardReader::onCheckCardIdFinished(QNetworkReply *reply)
{
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray response = reply->readAll();
        QString responseStr = QString::fromUtf8(response);
        qDebug() << "Response received:" << responseStr;

        // Parse Result=FALSE&Name=& format
        QUrlQuery query(responseStr);
        QString resultStr = query.queryItemValue("Result");
        QString name = query.queryItemValue("Name");

        bool result = (resultStr.toUpper() == "TRUE" || resultStr.toUpper() == "OK");
        
        QString firstName, lastName;
        if (result && !name.isEmpty()) {
            int lastSpace = name.lastIndexOf(' ');
            if (lastSpace != -1) {
                firstName = name.left(lastSpace);
                lastName = name.mid(lastSpace + 1);
            } else {
                firstName = name;
            }
        }

        qDebug() << "Parsed Result:" << result << "Name:" << name;
        if (result) {
            qDebug() << "First Name:" << firstName << "Last Name:" << lastName;
        }
        emit signalCardInfo(name, result);
    } else {
        qDebug() << "Network error:" << reply->errorString();
    }
    reply->deleteLater();
}

void CardReader::readCard()
{
    QString currentUid = getCardUID(); // UID'yi okur
    if (currentUid != lastUid) {
        lastUid = currentUid;
        if (readingState) {
            if (!currentUid.isEmpty()) {
                qDebug() << "New Card Detected, UID:" << currentUid;
                emit signalSendUid(currentUid);
                checkCardId(currentUid);
            }
        }
    }
}

void CardReader::loadAuthenticationKey(QByteArray uuid)
{
    BYTE keyData[6];
    keyData[0] = static_cast<BYTE>(uuid[3] ^ 0x05);
    keyData[1] = static_cast<BYTE>(uuid[2] ^ 0x27);
    keyData[2] = static_cast<BYTE>(uuid[0] ^ 0x13);
    keyData[3] = static_cast<BYTE>(uuid[0] ^ 0x30);
    keyData[4] = static_cast<BYTE>(uuid[1] ^ 0x02);
    keyData[5] = static_cast<BYTE>(uuid[2] ^ 0x09);

    BYTE loadKeyCommand[] = {
        0xFF, 0x82, 0x00, 0x00, 0x06,
        keyData[0], keyData[1], keyData[2], keyData[3], keyData[4], keyData[5]
    };

    SCARD_IO_REQUEST pioSendPci = { dwActiveProtocol, sizeof(SCARD_IO_REQUEST) };
    BYTE recvBuffer[258];
    DWORD recvLength = sizeof(recvBuffer);

    lResult = SCardTransmit(hCard, &pioSendPci, loadKeyCommand, sizeof(loadKeyCommand), NULL, recvBuffer, &recvLength);
    if (lResult != SCARD_S_SUCCESS) {
        qDebug() << "Load key error: " << pcsc_stringify_error(lResult);
    }
    else {
        qDebug() << "Key loaded into reader!";
    }
}

void CardReader::authenticateWithCard()
{
    BYTE authCommand[] = {
        0xFF, 0x86, 0x00, 0x00, 0x05, // APDU başlığı
        0x01,       // Number of times to perform authentication (always 1)
        0x00,       // First byte of the authentication data (reader internal)
        0x01,       // Block number (örneğin, blok 1)
        0x60,       // Key Type: 0x60 = Key A, 0x61 = Key B
        0x00        // Key number (stored in the reader)
    };

    SCARD_IO_REQUEST pioSendPci = { dwActiveProtocol, sizeof(SCARD_IO_REQUEST) };
    BYTE recvBuffer[258];
    DWORD recvLength = sizeof(recvBuffer);

    lResult = SCardTransmit(hCard, &pioSendPci, authCommand, sizeof(authCommand), NULL, recvBuffer, &recvLength);
    if (lResult != SCARD_S_SUCCESS) {
        qDebug() << "Authentication error: " << pcsc_stringify_error(lResult);
    }
    else {
        qDebug() << "Authentication successful!";
    }
}

QString CardReader::readEncryptedData()
{
    BYTE blockNumber = 0x01;
    BYTE readCommand[] = {
        0xFF, 0xB0, 0x00, blockNumber, 0x10
    };

    SCARD_IO_REQUEST pioSendPci = { dwActiveProtocol, sizeof(SCARD_IO_REQUEST) };
    BYTE recvBuffer[258];
    DWORD recvLength = sizeof(recvBuffer);

    lResult = SCardTransmit(hCard, &pioSendPci, readCommand, sizeof(readCommand), NULL, recvBuffer, &recvLength);
    if (lResult != SCARD_S_SUCCESS) {
        qDebug() << "Read error: " << pcsc_stringify_error(lResult);
    }
    else {
        qDebug() << "Data read successfully!";
    }

    QByteArray encryptedData;
    if (recvLength > 2) {
        encryptedData.append((char*)recvBuffer, recvLength - 2);
    }

    QByteArray decryptedData = decryptData(encryptedData);
    if (!decryptedData.isEmpty()) {
        uid = processDecryptedData(decryptedData);
    }
    return uid;
}

QByteArray CardReader::decryptData(const QByteArray &encryptedData)
{
    QByteArray decryptedData;

    // Replace with your actual AES key and IV
    unsigned char key[16] = { 0x00, 0x00, 0x00, 0x00,
                             0x00, 0x00, 0x00, 0x00,
                             0x00, 0x00, 0x00, 0x00,
                             0x00, 0x00, 0x00, 0x00 };
    unsigned char iv[16] = { 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00 };

    // EVP_CIPHER_CTX oluşturup başlatıyoruz
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        qDebug() << "EVP_CIPHER_CTX_new failed";
    }

    // AES-128-CBC modunda deşifrelemeyi başlatıyoruz
    if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_128_cbc(), NULL, key, iv)) {
        qDebug() << "EVP_DecryptInit_ex failed";
        EVP_CIPHER_CTX_free(ctx);
    }

    // Padding'i devre dışı bırakıyoruz (veri uzunluğuna bağlı olarak)
    EVP_CIPHER_CTX_set_padding(ctx, 0);

    int len;
    unsigned char outbuf[1024];
    int outlen = 0;

    // Deşifre edilecek veriyi sağlıyoruz
    if (1 != EVP_DecryptUpdate(ctx, outbuf, &len, (const unsigned char*)encryptedData.constData(), encryptedData.size())) {
        qDebug() << "EVP_DecryptUpdate failed";
        EVP_CIPHER_CTX_free(ctx);
    }
    outlen = len;

    // Deşifrelemeyi tamamlıyoruz
    if (1 != EVP_DecryptFinal_ex(ctx, outbuf + len, &len)) {
        qDebug() << "EVP_DecryptFinal_ex failed";
        EVP_CIPHER_CTX_free(ctx);
    }
    outlen += len;

    // Kaynakları temizliyoruz
    EVP_CIPHER_CTX_free(ctx);

    decryptedData.append((char*)outbuf, outlen);

    return decryptedData;
}

QString CardReader::processDecryptedData(const QByteArray &decryptedData)
{
    if (decryptedData.size() < 16) {
        qDebug() << "Decrypted data is insufficient";
    }

    int timestamp = 0;
    QByteArray result;

    int value = static_cast<unsigned char>(decryptedData[4] + 16);

    QByteArray firstByte;
    if (value == 0) {
        firstByte.append(static_cast<char>(0));
    }
    else {
        QByteArray bytes;
        int tempValue = value;
        while (tempValue > 0) {
            bytes.prepend(static_cast<char>(tempValue & 0xFF));
            tempValue >>= 8;
        }
        firstByte.append(bytes);
    }

    result.append(firstByte);
    result.append(decryptedData.mid(5, 1));

    timestamp += std::stoi(QString::number(decryptedData[6] & 0xFF,16).toStdString()) * 86400;
    timestamp += std::stoi(QString::number(decryptedData[7] & 0xFF,16).toStdString()) * 32140800;
    timestamp += std::stoi(QString::number(decryptedData[8] & 0xFF,16).toStdString()) * 2678400;
    timestamp += std::stoi(QString::number(decryptedData[9] & 0xFF,16).toStdString()) * 3600;
    timestamp += std::stoi(QString::number(decryptedData[10] & 0xFF,16).toStdString()) * 1;
    timestamp += std::stoi(QString::number(decryptedData[11] & 0xFF,16).toStdString()) * 60;

    QByteArray timeStampArray;
    timeStampArray.append(static_cast<char>((timestamp >> 24) & 0xFF));
    timeStampArray.append(static_cast<char>((timestamp >> 16) & 0xFF));
    timeStampArray.append(static_cast<char>((timestamp >> 8) & 0xFF));
    timeStampArray.append(static_cast<char>(timestamp & 0xFF));

    result.append(timeStampArray);

    result.append(decryptedData[14]);
    result.append(decryptedData[15]);

    return result.toHex();
}

void CardReader::readingStatus(bool status)
{
    readingState=status;
    qDebug() << "Reading Status:" << status;
}

void CardReader::incomingBarcodeId(QString id)
{
    if (readingState) {
        if (!id.isEmpty()) {
            emit signalSendUid(id);
            id.clear();
        }
    }
}

QString CardReader::getCardUID()
{
    // Smart card bağlantısı için bağlam oluştur
    lResult = SCardEstablishContext(SCARD_SCOPE_USER, nullptr, nullptr, &hContext);
    if (lResult != SCARD_S_SUCCESS) {
        qCritical() << "SCardEstablishContext failed:" << lResult;
        return QString("");
    }

    // Bağlantı kurulabilir okuyucuların listesi alınır
    char readerNames[256];
    DWORD readersLen = sizeof(readerNames);
    lResult = SCardListReaders(hContext, nullptr, readerNames, &readersLen);
    if (lResult != SCARD_S_SUCCESS) {
        qCritical() << "SCardListReaders failed:" << lResult;
        SCardReleaseContext(hContext);
        return QString("");
    }

    // İlk okuyucuyu seç
    QString readerName = QString::fromUtf8(readerNames);

    // Akıllı karta bağlan
    lResult = SCardConnect(hContext, readerName.toStdString().c_str(), SCARD_SHARE_SHARED, SCARD_PROTOCOL_T0 | SCARD_PROTOCOL_T1, &hCard, &dwActiveProtocol);
    if (lResult != SCARD_S_SUCCESS) {
        qCritical() << "SCardConnect failed:" << lResult;
        SCardReleaseContext(hContext);
        return QString("");
    }

    if (isCardReaderCrypted==Qt::Checked) {
        loadAuthenticationKey(getCardInformation());
        authenticateWithCard();
        uid = readEncryptedData();
    }
    else if (isCardReaderCrypted==Qt::Unchecked) {
        uid = readUID(hCard);
    }

    // Bağlantıyı temizle
    SCardDisconnect(hCard, SCARD_LEAVE_CARD);
    SCardReleaseContext(hContext);

    return uid;
}

QString CardReader::readUID(SCARDHANDLE hCard)
{
    // UID almak için APDU komutu (ISO 14443A standardı için)
    BYTE sendBuffer[] = { 0xFF, 0xCA, 0x00, 0x00, 0x00 }; // Get Data komutu
    BYTE recvBuffer[256];
    DWORD recvLength = sizeof(recvBuffer);
    LONG lResult = SCardTransmit(hCard, SCARD_PCI_T1, sendBuffer, sizeof(sendBuffer), nullptr, recvBuffer, &recvLength);
    if (lResult == SCARD_S_SUCCESS) {
        QString uid = QByteArray(reinterpret_cast<char*>(recvBuffer),recvLength - 2).toHex().toUpper();
        return uid;
    }
    else {
        qCritical() << "SCardTransmit failed:" << lResult;
        return QString("");
    }
}

QByteArray CardReader::getCardInformation()
{
    BYTE ATR[MAX_ATR_SIZE] = "";
    DWORD ATRLength = sizeof(ATR);
    char readerName[MAX_READERNAME] = "";
    DWORD readerLength = sizeof(readerName);
    DWORD readerState;
    DWORD readerProtocol;
    SCARD_IO_REQUEST pioSendPci;
    BYTE recvBuffer[258];
    DWORD recvLength;

    lResult = SCardStatus(hCard, readerName, &readerLength, &readerState, &readerProtocol, ATR, &ATRLength);
    if (lResult != SCARD_S_SUCCESS) {
        qDebug() << "Get card information error: " << pcsc_stringify_error(lResult);
    }

    pioSendPci.dwProtocol = SCARD_PROTOCOL_T1;
    pioSendPci.cbPciLength = sizeof(SCARD_IO_REQUEST);

    BYTE selectCommand[] = {0xFF, 0xCA, 0x00, 0x00, 0x00};
    recvLength = sizeof(recvBuffer);

    lResult = SCardTransmit(hCard, &pioSendPci, selectCommand, sizeof(selectCommand), NULL, recvBuffer, &recvLength);
    if (lResult != SCARD_S_SUCCESS) {
        qDebug() << "Transmit error: " << pcsc_stringify_error(lResult);
    }
    if (recvLength < 2 || recvBuffer[recvLength - 2] != 0x90 || recvBuffer[recvLength - 1] != 0x00) {
        qDebug() << "SELECT command failed";
    }
    QByteArray result;
    if (recvLength > 2) {
        result.append(reinterpret_cast<char*>(recvBuffer), recvLength - 2);
    }
    return result;
}
