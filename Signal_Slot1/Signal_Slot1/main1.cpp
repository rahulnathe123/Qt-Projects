#include<iostream>
#include "signal.h"
#include "slot.h"

int main(void)
{
    Signal signalObjectEmitOne;
    CSlot slotObject;

    slotObject.HandlerFunction(100 , 200);
    slotObject.HandlerFunction(-1 , -2);
    std::cout<<std::endl<<"main() :Emmiting Signal Before connecting to any slot "<<std::endl;
    signalObjectEmitOne.trigger(100 ,200);
    QObject(
        &signalObjectEmitOne,
        SIGNAL(f(int ,int)),
        &slotObject,
        SLOT(HandlerFunction(int,int))
        );
    std::cout<<std::endl<<"Emmiting signal after connection slot"<<std::endl;
    signalObjectEmitOne.trigger(100,200);
    return 0;
}
