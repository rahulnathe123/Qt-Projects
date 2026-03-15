#ifndef CHATCLIENT_H
#define CHATCLIENT_H

// ChatClient.h
class ChatClient : public QWidget {
    Q_OBJECT
public:
    ChatClient(QWidget *parent = nullptr);
private slots:
    void onConnected();
    void onReadyRead();
    void sendMessage();
private:
    QTcpSocket *socket;
    QTextEdit *chatWindow;
    QLineEdit *messageInput;
    QPushButton *sendButton;
};

#endif // CHATCLIENT_H
