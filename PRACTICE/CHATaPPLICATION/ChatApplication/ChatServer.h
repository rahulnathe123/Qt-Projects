#ifndef CHATSERVER_H
#define CHATSERVER_H

class ChatServer : public QTcpServer {
    Q_OBJECT
public:
    ChatServer(QObject *parent = nullptr);
protected:
    void incomingConnection(qintptr socketDescriptor) override;
private slots:
    void onReadyRead();
    void onDisconnected();
private:
    QList<QTcpSocket*> clients;
};

#endif // CHATSERVER_H
