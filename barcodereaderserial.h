#ifndef BARCODEREADERSERIAL_H
#define BARCODEREADERSERIAL_H

#include "baseserialmanager.h"

class BarcodeReaderSerial : public BaseSerialManager
{
public:
    BarcodeReaderSerial();

    void readData(QByteArray &data) override;
    void sendData(QByteArray &data) override;
};

#endif // BARCODEREADERSERIAL_H
