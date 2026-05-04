//CS 215U 19Z1 19Z2 Spring 2026 online
//Final project
//Alexander Johnson

#include "autoDealer.h"
#include <iostream>

using namespace std;

int main() {

    AutoDealer inventory;       //create the AutoDealer object

    inventory.ReadCarsFile();      //read the current cars in the file into the inventory array

    inventory.DisplayCars();        //display all current cars to the screen

    int userChoice; 

    do{                     //do...while loop displays the menu of choices to the user, while the user does not wish to exit.
        cout << endl;
        cout << "1. Enter data\n2. Display info\n3. Search for a car\n4. Exit" << endl;

        cin >> userChoice;

        while (userChoice != 1 && userChoice != 2 && userChoice != 3 && userChoice != 4){       //check to make sure user made a valid choice
                cout << "Invalid choice. Choose from the appropriate options." << endl;

                cin >> userChoice;
        }

        switch(userChoice) {        
            case 1:                             //user chooses to input a new car to the inventory, calls InputCarInfo() function
                inventory.InputCarInfo();
                break;
            case 2:                             //user chooses to display the current cars, calls DisplayCars() function
                inventory.DisplayCars();
                break;
            case 3:                             //user chooses to search for a specific car, calls the SearchCar() function
                inventory.SearchCar();
                break;
            case 4:                             //user chooses to exit program, calls the WriteCarsFile() function, outputs closure of program to screen
                cout << "Exiting program, saving changes to file." << endl;
                inventory.WriteCarsFile();
                break;
        }

    } while (userChoice != 4);      //while user does not choose '4' to exit, continue the program



    return 0;
}