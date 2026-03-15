// ChatClient.cpp
ChatClient::ChatClient(QWidget *parent) {
    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected, this, &ChatClient::onConnected);
    connect(socket, &QTcpSocket::readyRead, this, &ChatClient::onReadyRead);

    // UI Setup
    chatWindow = new QTextEdit(this);
    messageInput = new QLineEdit(this);
    sendButton = new QPushButton("Send", this);
    connect(sendButton, &QPushButton::clicked, this, &ChatClient::sendMessage);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(chatWindow);
    layout->addWidget(messageInput);
    layout->addWidget(sendButton);
    setLayout(layout);

    socket->connectToHost("127.0.0.1", 1234);  // server IP and port
}

void ChatClient::sendMessage() {
    QString msg = messageInput->text();
    socket->write(msg.toUtf8());
    messageInput->clear();
}

void ChatClient::onReadyRead() {
    QByteArray data = socket->readAll();
    chatWindow->append("Friend: " + QString::fromUtf8(data));
}
