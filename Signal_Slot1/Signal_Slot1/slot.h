#ifndef SLOT_H
#define SLOT_H

#include<QObject>

class CSlot : public QObject
{
    Q_OBJECT
public:
    CSlot();
public slots:
    void HandlerFunction(int n1 , int n2);
};


#endif // SLOT_H
