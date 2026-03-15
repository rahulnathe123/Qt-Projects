#include<QApplication>
#include<QPushButton>
#include<QObject>


int main(int argc , char* argv[])
{
    QApplication app(argc , argv);
    QPushButton* pButton = new QPushButton;
    QObject::connect(pButton , SIGNAL(clicked()),&app , SLOT(quit()) );
    pButton->show();
    return app.exec();
}
