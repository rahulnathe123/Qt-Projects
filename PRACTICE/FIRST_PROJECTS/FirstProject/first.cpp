#include<QApplication>
#include<QLabel>
#include<QHBoxLayout>
int main(int argc ,char* argv[])
{
    QApplication app(argc , argv);
    QLabel* label = new QLabel("<h2>Hello""<font color=red>  Qt!</font></h2>");
    label->setWindowTitle("QT Project");
    label->show();
    return app.exec();
}
