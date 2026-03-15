#include<QApplication>
#include<QSlider>
#include<QSpinBox>
#include<QHBoxLayout>

int main(int argc , char* argv[])
{
    QApplication app(argc , argv);
    QWidget* window = new QWidget;
    window->setWindowTitle("ENTER YOUR AGE");
    QSlider* slider = new QSlider;
    slider->setRange(0,130);
    QSpinBox* spinBox = new QSpinBox;
    spinBox->setRange(0,130);
    QHBoxLayout* HBox = new QHBoxLayout;
    HBox->addWidget(spinBox);
    HBox->addWidget(slider);
    QObject::connect(slider,SIGNAL(valueChanged(int)),spinBox,SLOT(setValue(int)));
    QObject::connect(spinBox,SIGNAL(valueChanged(int)),slider,SLOT(setValue(int)));
    spinBox->setValue(35);
    window->setLayout(HBox);
    window->show();
    return app.exec();
}
