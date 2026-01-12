#ifndef PORTSETTING_H
#define PORTSETTING_H

#include <QObject>
#include <QtSerialPort/QtSerialPort>

class PortSetting
{
public:
    PortSetting();

    qint8 deviceID;
    QString deviceName;
    QString deviceHardwareNo;
    QString deviceVerNo;
    QString portName;

    int portNo;
    int baudRate;
    int dataBit;
    int flowControl;
    int parity;
    int stopBit;

    QSerialPort::DataBits getDataBit();
    QSerialPort::FlowControl getFlowControl();
    QSerialPort::Parity getParity();
    QSerialPort::StopBits getStopBit();


signals:

public slots:
};

#endif // PORTSETTING_H
