//CS 215U 19Z1 19Z2 Spring 2026 online
//Final project
//Alexander Johnson


#include "autoDealer.h"
#include <string>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>

//AutoDealer constructor() function. Accepts no arguments, returns nothing. Sets the carCount variable to 0 (zero) which represents how many cars 
//are in the inventoryArray. 
AutoDealer::AutoDealer(){
    
    carCount = 0;

}

//The ReadCarsFile() function accepts no arguments, returns nothing. Opens the inventory text file, reads the file line by line for each car and
//its characteristics. Parses each line and assigns the characteristics to a Car object and stores the Car object in an array. If the file does not
//open successfully outputs the failure to the screen returns control to main. Once complete, closes the file.
void AutoDealer::ReadCarsFile(){

    ifstream inFS;          //create input file stream

    inFS.open("inventory.txt");     // open file

    if (!inFS.is_open()){       //if file did open succssefully output to screen and return to main
        cout << "Could not open 'inventory.txt'" << endl;
        return;
    }

    string textLine;        

    while (getline(inFS, textLine)){        //while loop gets each line in the text file and continues to read until the last line
        
        Car newCar;                 //create a Car object that will hold the characteristis of the car from the text line
        carCount = carCount + 1;    //increment the carCount variable

        size_t separatorIndex = textLine.find("|");                 //parse the textLine for each characteristic which are separated in the 
        newCar.make_and_model = textLine.substr(0,separatorIndex);  //text file by the '|' symbol

        textLine = textLine.substr(separatorIndex + 1);         //parse for Car object year
        separatorIndex = textLine.find("|");
        newCar.year = textLine.substr(0,separatorIndex);

        textLine = textLine.substr(separatorIndex + 1);         //parse for Car object color
        separatorIndex = textLine.find("|");
        newCar.color = textLine.substr(0,separatorIndex);

        textLine = textLine.substr(separatorIndex + 1);         //parse for Car object classType
        separatorIndex = textLine.find("|");
        newCar.classType = textLine.substr(0,separatorIndex);

        textLine = textLine.substr(separatorIndex + 1);         //parse for Car object fuel
        separatorIndex = textLine.find("|");
        newCar.fuel = textLine.substr(0,separatorIndex);

        newCar.price = textLine.substr(separatorIndex + 1);     //remaining substring  is the price

        inventoryArray[carCount-1] = newCar;            //assign the Car object to the first unoccupied index in the array
    }

    inFS.close();           //close the file
}

//InputCarInfo() function accepts no arguments, returns nothing. Prompts user to enter the characteristics of each additional Car object to be added
//to the file. Gets user input for each car characteristic and assigns it to the appropriate variable. Adds the new Car object to the array.
void AutoDealer::InputCarInfo(){

    string input;

    do{ 

        if (carCount == 500){           //if the carCount variable is 500, the array is full. outputs the message to the screen returns to  main
            cout << "Cannot add any more cars to the inventory. Inventory is full." << endl;    //to avoid writing out of bounds
            return;
        }

        Car newCar;                 //create a new Car object
        carCount = carCount + 1;     //increment the count
        int yearAsInt;              //create non string variables for the car year and price for the purposes of error handling
        double priceAsDbl;

        cout << "Enter the Make and model in the format 'Make (space) Model' case sensitive:" << endl;      //prompt user for make and model

        getline(cin >> ws, newCar.make_and_model);

        cout << "Enter the model year in numeric form, for example: '2008':" << endl;           //prompt user for year

        while (!(cin >> yearAsInt) || yearAsInt < 1908) {       //check to make sure user input is a valid year, 1908 was the first massed produced car
            cout << "Invalid year. Enter the model year in numeric form, for example: '2008':" << endl;     //reprompt if not

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        newCar.year = to_string(yearAsInt);         //convert the model year to string and store in Car object variable

        cout << "Enter the color, in the format 'Red' or 'Navyblue' case sensitive, one word:" << endl;     //prompt user for color

        string colorText;

        getline(cin >> ws, colorText);

        while (colorText.find(" ") != string::npos || colorText.find("\t") != string::npos){       //check to make sure it is a valid color  
                                                                                                //reprompt if not
            cout << "Invalid color. Enter the color, in the format 'Red' or 'Navyblue' case sensitive, one word:" << endl;
            getline(cin >> ws, colorText);
        }

        newCar.color = colorText;       //assign the color to Car object color variable

        cout << "Enter the vehicle class/type, (Sedan, Truck, Van, SUV, Minivan), one word, case sensitive:" << endl;       //prompt for vehicle class

        cin >> newCar.classType;

        //while loop checks if the user entered one of the valid vehicle class types, reprompts if not
        while (newCar.classType != "Sedan" && newCar.classType != "Truck" && newCar.classType != "Van" && newCar.classType != "SUV" && newCar.classType != "Minivan"){
            
            cout << "Invalid choice. Enter the vehicle class/type, (Sedan, Truck, Van, SUV, Minivan), one word, case sensitive:" << endl;

            cin >> newCar.classType;
        }

        cout << "Enter the fuel type (Gasoline, Diesel, Electric or Hybrid) one word, case sensitive:" << endl;     //prompt for fuel/drivetrain type

        cin >> newCar.fuel;

        //check if user entered a valid fuel/drivetrain type, reprompt if not
        while (newCar.fuel != "Gasoline" && newCar.fuel != "Diesel" && newCar.fuel != "Electric" && newCar.fuel != "Hybrid"){  

            cout << "Invalid fuel type. Enter the fuel type (Gasoline, Diesel, Electric or Hybrid) one word, case sensitive:" << endl;

            cin >> newCar.fuel;
        }

        cout << "Enter the price with two decimal places, no commas:" << endl;      //prompt for price

        while (!(cin >> priceAsDbl) || priceAsDbl <= 0.0) {     //check if user entered valid price, reprompt if not
            cout << "Invalid price. Enter the price with two decimal places, no commas:" << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        newCar.price = to_string(priceAsDbl);       //convert price to a string and store in Car object



        inventoryArray[carCount - 1] = newCar;      //add the new car to the array

        cout << "Enter another car? (y/n)" << endl;     //prompt user to continue/add another car

        cin >> input;


    } while(input == "y");      //re-enter loop and add another car only if user enter 'y'

    return;
}

//SearchCar() function takes no arguments, returns nothing. Gets user input for make and model, color and vehicle class and searches through the 
//array of Car objects for a match. If a match is found ouputs to screen car found, if not car not found.
void AutoDealer::SearchCar(){

    string searchMakeAndModel;      //declare search variables
    string searchColor;
    string searchClass;

    cout << "Enter the make and model to be searched (case sensitive), for example 'Ford Taurus':" << endl;     //prompt user for make and model

    getline(cin >> ws, searchMakeAndModel);

    cout << "Enter the color to be searched (case sensitive), for example 'Red':" << endl;      //prompt user for color

    string colorText;

    getline(cin >> ws, colorText);

    while (colorText.find(" ") != string::npos || colorText.find("\t") != string::npos){        //check if color is valid

        cout << "Invalid color. Enter the color, in the format 'Red' or 'Navyblue' case sensitive, one word:" << endl;
        getline(cin >> ws, colorText);
    }

    searchColor = colorText;        //assign the valid user entered color to the color search variable

    cout << "Enter the vehicle class to be searched" << endl;       //prompt for vehicle class type

    cin >> searchClass;

    //check if user input for vehicle class type is valid
    while (searchClass != "Sedan" && searchClass != "Truck" && searchClass != "Van" && searchClass != "SUV" && searchClass != "Minivan"){
        
        cout << "Invalid choice. Enter the vehicle class/type, (Sedan, Truck, Van, SUV, Minivan), one word, case sensitive:" << endl;

        cin >> searchClass;
    }

    bool carFound = false;

    //iterate through the array and search the Car objects in the array for a match from the user input, if match is found, exit the loop
    //assign the carFound variable to true. Output car found
    for (int i = 0; i < carCount; i++){     
        if (inventoryArray[i].make_and_model == searchMakeAndModel && inventoryArray[i].color == searchColor && inventoryArray[i].classType == searchClass){
            cout << "Car found." << endl;
            carFound = true;
            break;
        }
    }

    if (carFound == false){     //if carFound variable is still false, output car not found
        cout << "Car not found." << endl;
    }
}

//DisplayCars() function takes no arguments, returns nothing. Iterates through the array of Car objects and outputs the characteristics to the 
//screen
void AutoDealer::DisplayCars(){
    cout << setw(80) << right << "LEXINGTON, KY AUTO DEALER CAR INVENTORY" << endl;
    cout << setw(40) << left << "MAKE AND MODEL" << setw(10) << left << "YEAR" << setw(10) << left << "COLOR" << setw(20) << left << "CLASS" 
    << setw(20) << left << "FUEL TYPE" << setw(10) << left << "PRICE" << endl;

    
    for (int i = 0; i < carCount; i++){

        double priceAsDbl = stod(inventoryArray[i].price);      //convert the price to a double so that it can be formatted during output


        cout << setw(40) << left << inventoryArray[i].make_and_model << setw(10) << left << inventoryArray[i].year 
        << setw(10) << left << inventoryArray[i].color << setw(20) << left << inventoryArray[i].classType << setw(20) << left <<
         inventoryArray[i].fuel << setw(10) << left << fixed << setprecision(2) << priceAsDbl << endl;
    }
}

//WriteCarsFile() function takes no arguments, returns nothing.  Opens the inventory text file. Iterates through the array of Car objects
//and writes all of the characteristics of each car as one line to the file. Next car is on a new line. If file could not be opened, output
//the failure to the screen, return to main. Once all data is written to file, close the file.
void AutoDealer::WriteCarsFile(){

    ofstream opFS;      //open output file stream

    opFS.open("inventory.txt");     //open the file

    if (!opFS.is_open()){       //if file failed to open, output the failure to screen and return to main
        cout << "Could not open 'inventory.txt'" << endl;
        return;
    }


    for (int i = 0; i < carCount; i++){         //iterate through the array of Car objects and write the car characteristics to the file
        string textLine = "";                   // with '|' used as a seperator

        if (textLine == ""){
            textLine = textLine + inventoryArray[i].make_and_model + "|";
            textLine = textLine + inventoryArray[i].year + "|";
            textLine = textLine + inventoryArray[i].color + "|";
            textLine = textLine + inventoryArray[i].classType + "|";
            textLine = textLine + inventoryArray[i].fuel + "|";
            textLine = textLine + inventoryArray[i].price + "\n";
        
            opFS << textLine;
        }

        
    }

    opFS.close();       //close the file

}