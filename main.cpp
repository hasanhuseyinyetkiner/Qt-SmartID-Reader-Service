#include <QCoreApplication>
#include <QTimer>
#include <QThread>
#include <QObject>
#include "cardreader.h"
#include "cardreaderadaptor.h"
//#include "barcodereader.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    CardReader *reader = new CardReader();
    
    // Test HTTP request (commented out after initial test)
    // reader->checkCardId("777464E");

    QTimer timer;
    QObject::connect(&timer,&QTimer::timeout,[&reader](){
        reader->readCard();
    });
    timer.start(500);

/*
    QThread *barcodeReaderThread = new QThread();
    BarcodeReader &barcodeReaderObj = BarcodeReader::getInstance();
    barcodeReaderObj.moveToThread(barcodeReaderThread);
    QObject::connect(barcodeReaderThread,&QThread::started,&barcodeReaderObj,&BarcodeReader::threadProcess);
    QObject::connect(&barcodeReaderObj,&BarcodeReader::finished,barcodeReaderThread,&QThread::quit);
    QObject::connect(barcodeReaderThread,&QThread::finished,barcodeReaderThread,&QThread::deleteLater);
    QObject::connect(&barcodeReaderObj,&BarcodeReader::BarcodeId,reader,&CardReader::incomingBarcodeId);
    barcodeReaderThread->start(QThread::Priority::NormalPriority);
*/

    new IdReaderInterfaceAdaptor(reader);
    QDBusConnection connection = QDBusConnection::sessionBus();
    connection.registerObject("/IdReceiverServicePath",reader);
    connection.registerService("com.IDService.IdReceiverService");

    return a.exec();
}
