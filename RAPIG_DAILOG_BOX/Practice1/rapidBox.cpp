#include<QApplication>
#include<QWindow>
#include<QLabel>
#include<QLineEdit>
#include<QPushButton>
#include<QHBoxLayout>
#include<QVBoxLayout>

int main(int argc,char* argv[])
{
    QApplication app(argc , argv);
    QWidget* window = new QWidget;
    window->setWindowTitle("Rapid Box");
    QLabel* label = new QLabel("Cell Location : ");
    QLineEdit* line = new QLineEdit;

    QPushButton* okButton = new QPushButton("OK");
    okButton->setDefault(true);
    okButton->setEnabled(false);

    QPushButton* cancelButton = new QPushButton("Cancel");
    cancelButton->setEnabled(true);

    QHBoxLayout* HZ = new QHBoxLayout;
    HZ->addWidget(label);
    HZ->addWidget(line);

    QHBoxLayout* HZ1 = new QHBoxLayout;
    HZ1->addWidget(okButton);
    HZ1->addWidget(cancelButton);

    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addLayout(HZ);
    mainLayout->addLayout(HZ1);
    window->setLayout(mainLayout);
    window->show();
    return app.exec();
}
