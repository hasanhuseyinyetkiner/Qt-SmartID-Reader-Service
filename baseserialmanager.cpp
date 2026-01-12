#include "baseserialmanager.h"

BaseSerialManager *serialArray[11];

BaseSerialManager::BaseSerialManager()
{
}

BaseSerialManager::~BaseSerialManager()
{
    if(serialPort) delete serialPort;
//    if(logger) delete logger;
}

void BaseSerialManager::serialInit(PortSetting *setting, int timeout)
{
    this->timeout = timeout;
    serialPort = new QSerialPort();
    qDebug()<<"SERIAL PORT NAME : "<<setting->portName;
    qDebug()<<"SERIAL PORT BAUD : "<<QString::number(setting->baudRate);
    serialPort->setPortName(setting->portName);
    serialPort->setBaudRate(setting->baudRate);
    serialPort->setFlowControl(setting->getFlowControl());
    serialPort->setParity(setting->getParity());
    serialPort->setStopBits(setting->getStopBit());
    serialPort->setDataBits(setting->getDataBit());
}

bool BaseSerialManager::openSerialPort(QIODevice::OpenMode mode)
{
    return (serialPort) ? serialPort->open(mode):false;
}

bool BaseSerialManager::isOpenSerialPort()
{
    return (serialPort) ? serialPort->isOpen():false;
}

void BaseSerialManager::closeSerialPort()
{
    if(serialPort) serialPort->close();
}

void BaseSerialManager::setLogger(QString name, QString path)
{
//    logger = new Logger(name,path);
}

void BaseSerialManager::sendData(QByteArray &data)
{
    if(serialPort && serialPort->isOpen()){
        serialPort->write(data);
//        if (logger && !data.isEmpty()) {
//            logger->writeLog("W:",data.toHex());
//        }
    }
}

void BaseSerialManager::readData(QByteArray &data)
{
    data.clear();
    if(serialPort && serialPort->isOpen()){
        data = serialPort->readAll();
        while(serialPort->waitForReadyRead(timeout)){
            data.append(serialPort->readAll());
        }
//        if (logger && !data.isEmpty()) {
//            logger->writeLog("R:",data.toHex());
//        }
    }
}
