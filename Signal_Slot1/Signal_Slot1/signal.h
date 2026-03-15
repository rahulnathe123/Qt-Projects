#ifndef SIGNAL_H
#define SIGNAL_H

#include<QObject>

class Signal : public QObject
{
    Q_OBJECT
public:
    Signal();
    void trigger(int dataOne , int dataTwo);
signals:
    void f(int , int );
};


#endif // SIGNAL_H
