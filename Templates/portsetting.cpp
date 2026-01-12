#include "portsetting.h"

PortSetting::PortSetting()
{

}

QSerialPort::DataBits PortSetting::getDataBit()
{
    switch (this->dataBit) {
    case 5:
        return QSerialPort::Data5;
    case 6:
        return QSerialPort::Data6;
    case 7:
        return QSerialPort::Data7;
    case 8:
        return QSerialPort::Data8;
    default:
        return QSerialPort::UnknownDataBits;
    }
}

QSerialPort::FlowControl PortSetting::getFlowControl()
{
    switch (this->flowControl) {
    case 0:
        return QSerialPort::NoFlowControl;
    case 1:
        return QSerialPort::HardwareControl;
    case 2:
        return QSerialPort::SoftwareControl;
    default:
        return QSerialPort::UnknownFlowControl;
    }
}

QSerialPort::Parity PortSetting::getParity()
{
    switch (this->parity) {
    case 0:
        return QSerialPort::NoParity;
    case 2:
        return QSerialPort::EvenParity;
    case 3:
        return QSerialPort::OddParity;
    case 4:
        return QSerialPort::SpaceParity;
    case 5:
        return QSerialPort::MarkParity;
    default:
        return QSerialPort::UnknownParity;
    }
}

QSerialPort::StopBits PortSetting::getStopBit()
{
    switch (this->stopBit) {
    case 0:
        return QSerialPort::OneStop;
    case 1:
        return QSerialPort::TwoStop;
    case 2:
        return QSerialPort::OneAndHalfStop;
    default:
        return QSerialPort::UnknownStopBits;
    }
}
