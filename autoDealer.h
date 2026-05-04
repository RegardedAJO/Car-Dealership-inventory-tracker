//CS 215U 19Z1 19Z2 Spring 2026 online
//Final project
//Alexander Johnson

#ifndef AUTO_DEALER_H
#define AUTO_DEALER_H

#include <string>
#include "car.h"

class AutoDealer {
    
    private:

        Car inventoryArray[500];
        int carCount;

    public:

        AutoDealer();

        void ReadCarsFile();

        void InputCarInfo();

        void SearchCar();

        void DisplayCars();

        void WriteCarsFile();


};



#endif

