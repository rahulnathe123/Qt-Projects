// ChatServer.cpp
void ChatServer::incomingConnection(qintptr socketDescriptor) {
    QTcpSocket *clientSocket = new QTcpSocket(this);
    clientSocket->setSocketDescriptor(socketDescriptor);
    connect(clientSocket, &QTcpSocket::readyRead, this, &ChatServer::onReadyRead);
    connect(clientSocket, &QTcpSocket::disconnected, this, &ChatServer::onDisconnected);
    clients << clientSocket;
}

void ChatServer::onReadyRead() {
    QTcpSocket *senderSocket = qobject_cast<QTcpSocket *>(sender());
    QByteArray message = senderSocket->readAll();
    for (QTcpSocket *client : clients) {
        if (client != senderSocket) // broadcast to others
            client->write(message);
    }
}

void ChatServer::onDisconnected() {
    QTcpSocket *client = qobject_cast<QTcpSocket *>(sender());
    clients.removeAll(client);
    client->deleteLater();
}
