#include<QApplication>
#include<QHBoxLayout>
#include<QSlider>
#include<QSpinBox>

int main(int argc , char* argv[])
{
    QApplication app(argc , argv);

    QWidget* window = new QWidget;
    window->setWindowTitle("Enter Your Age");

    QSlider* slider = new QSlider;
    slider->setRange(0,130);

    QSpinBox* spinBox = new QSpinBox;
    spinBox->setRange(0,130);

    QObject::connect(slider , SIGNAL(valueChanged(int)),spinBox,SLOT(setValue(int)));
    QObject::connect(spinBox , SIGNAL(valueChanged(int)),slider , SLOT(setValue(int)));

    spinBox->setValue(35);

    QHBoxLayout* HZ = new QHBoxLayout;
    HZ->addWidget(spinBox);
    HZ->addWidget(slider);
    window->setLayout(HZ);
    window->show();

    return app.exec();
}
