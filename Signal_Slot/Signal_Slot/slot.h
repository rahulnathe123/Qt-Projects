#ifndef SLOT_H
#define SLOT_H

#include<QObject>

class CSlot : public QObject
{
    Q_OBJECT
    public:
        CSlot(QObject* parent = 0);
    public slots:
        void HandlerFunction(int n1 , int n2);
};

#endif // SLOT_H
