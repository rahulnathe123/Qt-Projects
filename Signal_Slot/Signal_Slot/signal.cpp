#include<iostream>
#include "signal.h"

Signal::Signal(QObject* parent):QObject()
{

}

void Signal::trigger(int dataOne , int dataTwo)
{
    std::cout<<std::endl<<"----Entered Signal :: trigger()----"<<std::endl;
    std::cout<<std::endl<<"Signal::triggerFunction():: Emitting signal f() Using dataOne and dataTwo as data ---"<<std::endl;
    std::cout<<std::endl<<"Signal::triggerFunction() : dataOne : "<<dataOne<<" \t dataTwo : "<<dataTwo<<std::endl;
    emit f(dataOne , dataTwo);
    std::cout<<std::endl<<"Signal :: triggerFunction(): At this Point the slot already executed ----"<<std::endl;
    std::cout<<std::endl<<"----Leaving Signal::trigger()---- "<<std::endl;
}
