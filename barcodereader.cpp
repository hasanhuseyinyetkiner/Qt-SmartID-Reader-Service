#include "barcodereader.h"

BarcodeReader &BarcodeReader::getInstance()
{
    static BarcodeReader instance;
    return instance;
}

void BarcodeReader::readData()
{
    QByteArray rxData = QByteArray();
    serialArray[0]->readData(rxData);
    if (rxData.length() > 0) {
        qDebug() << "Old Data: " << rxData.toHex();
        chooseRFIDorQR(rxData);
    }
}

void BarcodeReader::sendData(QByteArray data)
{
    serialArray[0]->sendData(data);
}

void BarcodeReader::chooseRFIDorQR(QByteArray data)
{
    if (data.toHex().mid(data.toHex().count()-1,data.toHex().count()).toInt() == 9) {

    }
    else if (data.toHex().mid(data.toHex().count()-1,data.toHex().count()) == "d") {
        QByteArray newData = data.remove(data.count()-1,1);
        qDebug() << "New Data: " << newData;
        emit BarcodeId(newData);
    }
    data.clear();
}

void BarcodeReader::threadProcess()
{
    QSettings cardSettings("Setting","CardReaderSettings");
    barcodeReaderStatus = cardSettings.value("BarcodeReaderStatus").toInt();
    qDebug() << barcodeReaderStatus;
    if (barcodeReaderStatus==Qt::Checked) {
        PortSetting *portVariables = nullptr;
        portVariables = new PortSetting();
        portVariables->portNo=1;
        portVariables->portName="GenericReader";
        portVariables->deviceHardwareNo="000000";
        portVariables->portName="/dev/ttyUSB0";
        portVariables->baudRate=QSerialPort::Baud9600;
        portVariables->flowControl=QSerialPort::NoFlowControl;
        portVariables->parity=QSerialPort::NoParity;
        portVariables->stopBit=QSerialPort::OneStop;
        portVariables->dataBit=QSerialPort::Data8;

        serialArray[0] = new BarcodeReaderSerial();
        serialArray[0]->serialInit(portVariables,30);
        serialArray[0]->openSerialPort(QIODevice::ReadWrite);
        delete portVariables;

        while (1) {
            readData();
            QThread::msleep(150);
        }
    }
    else {
        emit finished();
    }
}
