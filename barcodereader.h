#ifndef BARCODEREADER_H
#define BARCODEREADER_H

#include <QObject>
#include <QSerialPort>
#include "Templates/portsetting.h"
#include "baseserialmanager.h"
#include "barcodereaderserial.h"

class BarcodeReader : public QObject
{
    Q_OBJECT
public:
    static BarcodeReader &getInstance();
    void readData();
    void sendData(QByteArray data);
    void chooseRFIDorQR(QByteArray data);

private:
    int barcodeReaderStatus=Qt::Unchecked;

signals:
    void finished();
    void BarcodeId(QString id);

public slots:
    void threadProcess();

};

#endif // BARCODEREADER_H
