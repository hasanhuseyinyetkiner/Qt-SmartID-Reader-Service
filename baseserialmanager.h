#ifndef BASESERIALMANAGER_H
#define BASESERIALMANAGER_H

#include "Templates/portsetting.h"
//#include "Logger/logger.h"
#include <QSerialPort>
#include <QPointer>

#define BAUD_RATE 9600  /* custom baud rate */

class BaseSerialManager
{
public:
    BaseSerialManager();
    virtual ~BaseSerialManager();
    virtual void sendData(QByteArray &data);
    virtual void readData(QByteArray &data);
    void serialInit(PortSetting *setting, int timeout=100);
    bool openSerialPort(QIODevice::OpenMode mode);
    bool isOpenSerialPort();
    void closeSerialPort();
    void setLogger(QString name, QString path);
protected:
    QPointer<QSerialPort> serialPort;
//    QPointer<Logger> logger;
    int timeout;
};

extern BaseSerialManager *serialArray[11];

#endif // BASESERIALMANAGER_H
