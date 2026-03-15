#include<iostream>
#include "slot.h"

CSlot::CSlot(QObject* parent):QObject()
{

}

void CSlot::HandlerFunction(int n1 , int n2)
{
    std::cout<<std::endl<<"----Entered Slot::handlerFunction()----"<<std::endl;
    std::cout<<std::endl<<"Value of n1 : "<<n1<<std::endl<<"Value of n2 :"<<n2<<std::endl;
    std::cout<<std::endl<<"----Leaving Slot::handlerFunction()----"<<std::endl;
}
