#include "barcodereaderserial.h"

BarcodeReaderSerial::BarcodeReaderSerial()
{

}

void BarcodeReaderSerial::readData(QByteArray &data)
{
    data.clear();
    if (serialPort && serialPort->isOpen()) {
        data = serialPort->readAll();
        while(serialPort->waitForReadyRead(timeout)){
            data.append(serialPort->readAll());
        }
//        if (logger&&data.length()>0) {
//            logger->writeLog("R:"+data.toHex());
//        }
    }
}

void BarcodeReaderSerial::sendData(QByteArray &data)
{
    if(serialPort && serialPort->isOpen()){
        serialPort->write(data);
        serialPort->waitForBytesWritten(100);
//        if (logger) {
//            logger->writeLog("W:"+data.toHex());
//        }
        qDebug()<<"Write Data QrReader: "+data.toHex();
    }
}
