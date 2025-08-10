#include<iostream>
#include<fstream>
using namespace std;

// prototype
void effect();
int numValidation(int, int);
void validPlateNo(char* , int);
void validContact(int* , int);
void validName(char* , int);
bool equality(char* , char* , int);
void loadData(char* , char* , char* , int , int);
void readVehicleData(char* , char* , char* , char*, int*, int*, int*, ifstream&);
void menu();
void display(char* , int, int);
int getChoice();
void registerVehicleEntry(char* , char* , char* , int , int);
void assignParkingSlot(int*, int* , int* , int , char* , char* , char* , int , int);
void vehicleExit(char*, char* , char* , int , int);
void reportFine();
void searchVehicleByPlate();
void displayParkingMap(char* , char* , char* , int, int);
void updateMap(int* , char* , char* , char* , int , int);
void saveMap(char*, char*, char*, int, int);
float generateBill(int*, int*, char*, char*);


int main()
{
	const int ROWS = 10;
	const int COLUMNS = 5;
	
	char floorGround[ROWS][COLUMNS];	// first floor 
	char floorFirst[ROWS][COLUMNS];		// second floor
	char floorSecond[ROWS][COLUMNS];	// third floor
	
	// initilazing arrays with 'E' character
	for(int r=0 ; r<ROWS ; r++)
	{
		for(int c=0 ; c<COLUMNS ; c++)
		{
			floorGround[r][c] = 'E';
			floorFirst[r][c] = 'E';
			floorSecond[r][c] = 'E';
		}	
	}
	
	// loading parking map
	loadData(&floorGround[0][0], &floorFirst[0][0], &floorSecond[0][0], ROWS , COLUMNS);
	
	int choice = 0;
	
	// looping program till choice exit program
	do{	
	
		menu();						// displaying menu
		choice = getChoice();		// getting choice from user based on menu
		
		cin.ignore();				// ignores one character from buffer
		system("cls");
		
		// performing task according to selection
		switch(choice)
		{
			// new vehicle entry
			case 1:
				registerVehicleEntry(&floorGround[0][0], &floorFirst[0][0], &floorSecond[0][0], ROWS, COLUMNS);
				effect();
				break;
				
			// vehicle exit	
			case 2:
				vehicleExit(&floorGround[0][0], &floorFirst[0][0], &floorSecond[0][0], ROWS, COLUMNS);
				effect();
				break;
				
			// report fine	
			case 3:
				reportFine();
				effect();
				break;
			
			// slot viewing	
			case 4:
				displayParkingMap(&floorGround[0][0], &floorFirst[0][0], &floorSecond[0][0], ROWS, COLUMNS);
				effect();
				break;
			
			// searching by plate no	
			case 5:
				searchVehicleByPlate();
				effect();
				break;
			
			// terminate program
			default:
				cout<<endl <<"Program Terminated!" <<endl;
		}
	}while(choice!=6);
	
	system("pause");
	return 0;	
}

// page changing effect
void effect()
{
	system("pause");
	system("cls");
}

// numeric choice validation code
int numValidation(int upperLimit, int LowerLimit)
{
	int choice = 0;
	while(! (cin >> choice && choice>=LowerLimit && choice<=upperLimit) )
	{
		cout<<"invalid input!" <<endl
			<<"Enter again: ";
		cin.clear();							// clearing error flag 
		cin.ignore();							// removing input from buffer	
	}
	return choice;
}

// plate no validation
void validPlateNo(char* plate, int size) 
{
//	cin.ignore();
    while (true) 
	{
        cin.getline(plate , 8);
		
		int i=0;
		for( ; *(plate+i) ; i++)
			if(*(plate+i) == '\0')
				break;
		if(i != size-1)
		{
			cout<<"invalid formate" <<endl 
				<<"Enter again: ";
			cin.clear();
        	cin.ignore(1000 , '\n');
			continue;
		}
		
        // Check prefix LHR
        if (*(plate+0) != 'L' || *(plate+1) != 'H' || *(plate+2) != 'R')
		{
            cout << "Invalid prefix or formate ( LHR**** ) "<<endl
				<<"Enter again: ";
            continue;
        }

        // Check next 4 are digits
        bool allDigits = true;
        for (int i = 3; i <= 6; ++i)
		{
            if (*(plate+i) < '0' || *(plate+i) > '9') 
			{
                allDigits = false;
                break;
            }
        }
        if (!allDigits)
		{
            cout << "Invalid digits!" <<endl 
				<<"Enter again: ";
            continue;
        }

		// terminates loop if plate No is valid
        break;
    }
}

// name validation
void validName(char* name , int size)
{
	while(true)
	{
		cin.getline(name , size);
		bool allLetters = true;
        for (int i = 0; *(name+i) != '\0' ; ++i)
		{
            char c = *(name+i);
            if (! ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ') )
			{
                allLetters = false;
                break;
            }
        }

        if (!allLetters)
		{
            cout << "Invalid character detected. Use letters only" <<endl
			<<"Enter again: ";
            continue;
        }

    	// terminates loop if name is valid
        break;
	}
}

// loading data of parking map in array
void loadData(char* ground, char* first, char* second, int rows , int columns)
{
	ifstream file("parking_map.txt");
	
	if(file.is_open())
	{
		// for ground array
		for(int r=0 ; r<rows ; r++)
		{
			for(int c=0 ; c<columns ; c++)
			{
				char character;
				file>>character;
				ground[r * columns + c] = character;
			}
		}
		
		// for first array
		for(int r=0 ; r<rows ; r++)
		{
			for(int c=0 ; c<columns ; c++)
			{
				char character;
				file>>character;
				first[r * columns + c] = character;
			}
		}
		
		// for second array
		for(int r=0 ; r<rows ; r++)
		{
			for(int c=0 ; c<columns ; c++)
			{
				char character;
				file>>character;
				second[r * columns + c] = character;
			}
		}
	}
	
	file.close();
}

// read vehicle data
void readVehicleData(char* plateNo, char* vehicleType, char* ownerName, char* contactNo, int* time, int* entryDate, int* position, ifstream& vehiclesFile)
{
	vehiclesFile.getline(plateNo, 8);
	vehiclesFile.getline(vehicleType, 10);
	vehiclesFile.getline(ownerName, 20);
	vehiclesFile.getline(contactNo , 12);
		
	vehiclesFile>>*(time+0);
	vehiclesFile.ignore();
	vehiclesFile>>*(time+1);

	vehiclesFile>>*(entryDate+0);
	vehiclesFile.ignore();
	vehiclesFile>>*(entryDate+1);
	vehiclesFile.ignore();
	vehiclesFile>>*(entryDate+2);
	vehiclesFile>>*(position+0) >> *(position+1) >> *(position+2);
	vehiclesFile.ignore();
}


// checking given array is equal or not
bool equality(char* arrayA , char* arrayB, int size)
{
	bool check = false;
	for(int i=0 ; i<size ; i++)
	{
		if(*(arrayA+i) == *(arrayB+i))
			check = true;
		else
		{
			check = false;
			break;
		}	
	}
	return check;
}

// display 2d array
void display(char* array, int rows, int columns)
{
	for(int r = 0 ; r < rows ; r++)
	{
		for(int c = 0 ; c < columns ; c++)
		{
			cout <<" " << array[r * columns + c] <<" ";
		}
		cout << endl;
	}
}

// displaying menu
void menu()
{	
	// heading
	cout<<"********** MENU **********" <<endl <<endl;
	// menu content
	cout<<"1) New entry" <<endl
		<<"2) Vehicle exit" <<endl
		<<"3) Fine reporting" <<endl
		<<"4) Slot viewing" <<endl
		<<"5) Searching" <<endl
		<<"6) Exit program"<<endl <<endl;
}

// getting choice from user based on menu
int getChoice()
{
	cout<<"Enter your choice: ";
	int choice = numValidation(6 , 1);

	return choice;
}

// regestering new vehicle entry
void registerVehicleEntry(char* ground, char* first, char* second, int ROWS, int COLUMNS)
{
	char plateNo[8];		// size discription : 3 alphabets, 4 digits and 1 extra space for null operator
	int vehicleType = 0;	// vehicle type van, bike, car	
	char ownerName[20];
	char contactNo[12];		// size discription : 11 for digits and 1 extra for null operator
	int time[2];			// index 0 : hours , index 1 : minutes
	int entryDate[3];		// DDMMYYYY index 0 : date, index 1: month,  index 2: year
	int position[3];		// at index 0: row , index 1: column and index 2: floor
	
	// heading
	cout<<"********** VEHICLE ENTRY **********" <<endl <<endl;
	
	// getting data of vehicle and driver
	cout<<"Enter vehicle plate No: ";
	validPlateNo(plateNo , 8);
	
	cout<<"Enter vehicle Type\n1)Car 2)Bike 3)Van : ";
	vehicleType = numValidation(3 , 1);
	cin.ignore();
	
	cout<<"Enter owner name: ";
	validName(ownerName , 20);
	
	cout<<"Contact No: ";
	cin.getline(contactNo, 12);
	
	cout<<"Enter vehicle entry time (24h-formate):" <<endl;
	cout<<"hours: ";
	time[0] = numValidation(23 , 0);
	cout<<"minutes: ";
	time[1] = numValidation(59 , 0);
	
	cout<<"Enter vehicle entry date: " <<endl;
	cout<<"date: ";
	entryDate[0] = numValidation(31 , 1);
	cout<<"month: ";
	entryDate[1] = numValidation(12 , 1);
	cout<<"year: ";
	entryDate[2] = numValidation(2099 , 1900);
	
	// aloting spot
	assignParkingSlot(&position[0], &position[1], &position[2], vehicleType, ground, first, second, ROWS, COLUMNS);
	
	cout<<"Slot assigned: " <<endl
		<<"Floor: " <<position[2] <<endl
		<<"Row: " <<position[0] <<endl
		<<"Columns: " <<position[1] <<endl;
	
	// daving data in file
	fstream vehicle("vehicle.txt" , ios::app);
	
	vehicle<<plateNo <<endl;
	if(vehicleType == 1)
		vehicle<<"Car" <<endl;
	else if(vehicleType == 2)
		vehicle<<"Bike" <<endl;
	else
		vehicle<<"Van" <<endl;	
	vehicle<<ownerName<<endl;
		for(int i=0 ; i<11 ; i++)
			vehicle<<contactNo[i];
	vehicle<<endl
		<<time[0] <<":" <<time[1] <<endl
		<<entryDate[0] <<"/" <<entryDate[1] <<"/" <<entryDate[2] <<endl
		<<position[0] <<" " <<position[1] <<" " <<position[2] <<endl;
		
	vehicle.close();
}

// alloting spot to car
void assignParkingSlot(int* posRow, int* posColumn, int* floor, int vehicleType, char* ground, char* first, char* second, int ROWS, int COLUMNS)
{
	bool updated = false;
	
	for(int r=0 ; r<ROWS ; r++)								// iteration for row
	{
		for(int c=0 ; c<COLUMNS ; c++)						// iteration for column
		{
			if( ground[r * COLUMNS + c] == 'E' )			// checking free space on ground floor
			{
				if(vehicleType == 1)						// assigning car to free space
					ground[r * COLUMNS + c] = 'C';
				else if(vehicleType == 2 )		// assigning bike to free space 
					ground[r * COLUMNS + c] = 'B';
				else										// assigning van to free space
					ground[r * COLUMNS + c] = 'V';	
				
				*posRow	= r;								//	saving position of vehicle
				*posColumn = c;
				*floor = 0;
				updated = true;
				break;										
			}
			
			else if( first[r * COLUMNS + c] == 'E' )		// checking free space on first floor
			{
				if(vehicleType == 1)						// assigning car to free space
					first[r * COLUMNS + c] = 'C';
				else if( vehicleType == 2 )		// assigning bike to free space 
					first[r * COLUMNS + c] = 'B';
				else										// assigning van to free space
					first[r * COLUMNS + c] = 'V';
					
				*posRow	= r;								// saving position of vehicle
				*posColumn = c;	
				*floor = 1;
				updated = true;
				break;
			}
			
			else if( second[r * COLUMNS + c] == 'E' )
			{
				if(vehicleType == 1)						// assigning car to free space
					second[r * COLUMNS + c] = 'C';
				else if( vehicleType == 2 )		// assigning bike to free space 
					second[r * COLUMNS + c] = 'B';
				else										// assigning van to free space
					second[r * COLUMNS + c] = 'V';
					
				*posRow	= r;								// saving position of vehicle
				*posColumn = c;
				*floor = 2;
				updated = true;
				break;
			}	
		}
		if(updated)
		{
			saveMap(ground, first, second, ROWS, COLUMNS);
			break;
		}
		else
			cout<<"Parking full no slot is free for parking";
	}
}

// saving map data in file
void saveMap(char* ground, char* first, char* second, int ROWS, int COLUMNS)
{
	ofstream file("parking_map.txt");
			
	for(int r=0 ; r<ROWS ; r++)								// iteration for row
	{
		for(int c=0 ; c<COLUMNS ; c++)						// iteration for column
		{
			file<<ground[r * COLUMNS + c] <<" ";
		}
	}
	file<<endl;
	for(int r=0 ; r<ROWS ; r++)								// iteration for row
	{
		for(int c=0 ; c<COLUMNS ; c++)						// iteration for column
		{
			file<<first[r * COLUMNS + c] <<" ";
		}
	}
	file<<endl;
	for(int r=0 ; r<ROWS ; r++)								// iteration for row
	{
		for(int c=0 ; c<COLUMNS ; c++)						// iteration for column
		{
			file<<second[r * COLUMNS + c] <<" ";
		}
	}
			
	file.close();
}

// getting  vehicle exit info
void vehicleExit(char* ground, char* first, char* second, int rows, int columns)
{
	bool found = false;
	// stores collected data from file
	char plateNo[8];		// size discription : 3 alphabets, 4 digits and 1 extra space for null operator
	char vehicleType[10];	// vehicle type van, bike, car	
	char ownerName[20];
	char contactNo[12];		// size discription : 11 for digits and 1 extra for null operator
	int time[2];			// index 0 : hours , index 1 : minutes
	int entryDate[3];		// DDMMYYYY index 0 : date, index 1: month,  index 2: year
	int position[3];		// position of vehicle
	
	char inputPlateNo[8];		// size discription : 3 alphabets, 4 digits and 1 extra space for null operator
	int inputTime[2];			// index 0 : hours , index 1 : minutes
	float bill = 0;
	
	// heading
	cout<<"********** VEHICLE EXIT **********" <<endl <<endl;
	
	cout<<"Enter vehicle plate No: ";
	validPlateNo(inputPlateNo , 8);
	
	cout<<"Enter vehicle entry time (24h-formate):" <<endl;
	cout<<"hours: ";
	inputTime[0] = numValidation(23 , 0);
	cout<<"minutes: ";
	inputTime[1] = numValidation(59 , 0);
	
	
	ifstream vehiclesFile("vehicle.txt");
	
	while( !vehiclesFile.eof() )
	{
		// reading data from file	
		readVehicleData(plateNo, vehicleType, ownerName, contactNo, time, entryDate, position , vehiclesFile);
		
		// checking equality
		if(equality(plateNo, inputPlateNo, 8))
		{
			found = true;
		
			updateMap(position, ground, first, second, rows, columns);
			saveMap(ground, first, second, rows, columns);
			bill = generateBill(time, inputTime ,vehicleType, plateNo);
			
			cout<<"PLate No: " <<plateNo <<endl
				<<"Owner name: " <<ownerName <<endl
				<<"Entry Time: "<<time[0] <<":" <<time[1] <<endl
				<<"Exit Time: " <<inputTime[0] <<":" <<inputTime[1] <<endl
				<<"Position Row: " <<position[0] <<" Column: " <<position[1] <<" Floor: " <<position[2] <<endl 
				<<"Total Bill: " <<bill <<"RS" <<endl <<endl;
				
			// storing bill
			ofstream billFile("bills.txt");
			billFile<<"PLate No: " <<plateNo <<endl
				<<"Owner name: " <<ownerName <<endl
				<<"Entry Time: "<<time[0] <<":" <<time[1] <<endl
				<<"Exit Time: " <<inputTime[0] <<":" <<inputTime[1] <<endl
				<<"Position Row: " <<position[0] <<" Column: " <<position[1] <<" Floor: " <<position[2] <<endl 
				<<"Total Bill: " <<bill <<"RS" <<endl <<endl;	
			billFile.close();
			break;	
		}
	}
	if(!found)
		cout<<endl <<endl <<"Not found in records!" <<endl <<endl;
	vehiclesFile.close();
}

// makes slot empty for other vehicle
void updateMap(int* position, char* ground, char* first, char* second, int rows, int columns)
{
	if(*(position+2) == 0)
		ground[*(position+0) * columns + *(position+1)] = 'E';
	else if(*(position+2) == 1)
		first[*(position+0) * columns + *(position+1)] = 'E';
	else
		second[*(position+0) * columns + *(position+1)] = 'E';
}

// generating bill
float generateBill(int* time, int* inputTime, char* vehicleType, char* plateNo)
{
	char finePlateNo[8];
	int fineAmount = 0;
	
	// rates per hour
	const int CAR_RATE = 100;
	const int BIKE_RATE = 50;
	const int VAN_RATE = 150;
	
	int totalTimeParked[2];
	totalTimeParked[0] = *(inputTime+0) - *(time+0);	// finding hours parked
	totalTimeParked[1] = *(inputTime+1) - *(time+1);	// finding minutes parked
	
	// calculating bill
	float bill = 0;
	if(vehicleType == "Car")
	{
		cout<<"Hourly Rate charged: " <<CAR_RATE<<endl;
		bill = (totalTimeParked[0]*CAR_RATE) + (totalTimeParked[1]*((float)CAR_RATE/60));
	}	
	else if(vehicleType == "Bike")
	{
		cout<<"Hourly Rate charged: " <<BIKE_RATE<<endl;
		bill = (totalTimeParked[0]*BIKE_RATE) + (totalTimeParked[1]*((float)BIKE_RATE/60));
	}
	else
	{
		cout<<"Hourly Rate charged: " <<VAN_RATE<<endl;
		bill = (totalTimeParked[0]*VAN_RATE) + (totalTimeParked[1]*((float)VAN_RATE/60));
	}
		
	// checking for fine
	ifstream fine("fines.txt");
	
	if(fine.is_open())
	{
		while( !fine.eof() )
		{
			// read data
			fine.getline(finePlateNo , 8);
			fine.ignore(100 , '\n');
			fine>>fineAmount;
			fine.ignore();
			
			if(equality(plateNo, finePlateNo, 8))
			{
				bill += fineAmount;
				cout<<"Fine added: " <<fineAmount <<endl;
				break;
			}
				
		}
	}
	
	fine.close();	
		
	cout<<endl <<"Total time parked: " <<totalTimeParked[0] <<"h and " <<totalTimeParked[1] <<"min" <<endl;
		
	return bill;
}

// reporting fine
void reportFine()
{
	bool found = false;
	// stores collected data from file
	char plateNo[8];		// size discription : 3 alphabets, 4 digits and 1 extra space for null operator
	char vehicleType[10];	// vehicle type van, bike, car	
	char ownerName[20];
	char contactNo[12];		// size discription : 11 for digits and 1 extra for null operator
	int time[2];			// index 0 : hours , index 1 : minutes
	int entryDate[3];		// DDMMYYYY index 0 : date, index 1: month,  index 2: year
	int position[3];		// position of vehicle
	
	const int FINEAMOUNT = 5000;	// given fine amount
	char inputPlateNo[8];				// size discription : 3 alphabets, 4 digits and 1 extra space for null operator	
	int offenceType = 0;
	
	// heading
	cout<<"********** REPORT FINE **********" <<endl <<endl;
	
	// getting data
	cout<<"Enter vehicle plate No: ";
	validPlateNo(inputPlateNo , 8);
	
	cout<<"Offence type:" << endl
		<<"1. Without registeration parking" << endl
		<<"2. Wrong parking" << endl
		<<"Enter offence type: ";
	offenceType = numValidation(2 , 1);
	
	ifstream vehiclesFile("vehicle.txt");
	
	while( !vehiclesFile.eof() )
	{
		// reading data from file	
		readVehicleData(plateNo, vehicleType, ownerName, contactNo, time, entryDate, position , vehiclesFile);
		
		// checking equality
		if(equality(plateNo, inputPlateNo, 8))
		{
			found = true;
			//storing data in file
			fstream fines("fines.txt" , ios::app);
			
			fines<<plateNo << endl;
			if(offenceType == 1)
				fines<<"Without registeration parking" <<endl;
			else	
				fines<<"Wrong parking" <<endl;
			fines<<FINEAMOUNT<<endl;
			
			cout<<"Fine added!" <<endl;
				
			fines.close();
			
			break;	
		}
	}
	if(!found)
		cout<<endl <<endl <<"Not found in records!" <<endl <<endl;
	vehiclesFile.close();
		
}

// searching vehicle by plate
void searchVehicleByPlate()
{
	bool found = false;
	// stores collected data from file
	char plateNo[8];		// size discription : 3 alphabets, 4 digits and 1 extra space for null operator
	char vehicleType[10];	// vehicle type van, bike, car	
	char ownerName[20];
	char contactNo[12];		// size discription : 11 for digits and 1 extra for null operator
	int time[2];			// index 0 : hours , index 1 : minutes
	int entryDate[3];		// DDMMYYYY index 0 : date, index 1: month,  index 2: year
	int position[3];		// position of vehicle
	
	// stores entered plate no to search vehicle
	char searchingPlateNo[8];				// size discription : 3 alphabets, 4 digits and 1 extra space for null operator	
	
	// heading
	cout<<"********** SEARCH VEHICLE BY PLATE **********" <<endl <<endl;
	
	cout<<"Enter vehicle plate No to search: ";
	validPlateNo(searchingPlateNo , 8);
	
	ifstream vehiclesFile("vehicle.txt");
	
	while( !vehiclesFile.eof() )
	{
		// reading data from file	
		readVehicleData(plateNo, vehicleType, ownerName, contactNo, time, entryDate, position , vehiclesFile);
		
		// printing on console
		if(equality(plateNo, searchingPlateNo, 8))
		{
			found = true;
			cout<<"PLate No: " <<plateNo <<endl
				<<"Vehicle Type: " <<vehicleType <<endl
				<<"Owner name: " <<ownerName <<endl
				<<"Contact No: ";
			for(int i=0 ; i<12 ; i++)	
				cout<<contactNo[i];
			cout<<endl
				<<"Time: "<<time[0] <<":" <<time[1] <<endl
				<<"Entry date: " <<entryDate[0] <<"/" <<entryDate[1] <<"/" <<entryDate[2] <<endl 
				<<"Position Row: " <<position[0] <<" Column: " <<position[1] <<" Floor: " <<position[2] <<endl <<endl;
			break;	
		}
	}
	if(!found)
		cout<<endl <<endl <<"Not found in records!" <<endl <<endl;
	vehiclesFile.close();
}

// displaying parking map
void displayParkingMap(char* floorGround, char* floorFirst, char* floorSecond, int rows, int columns)
{
	cout<<"********** SLOT VIEWING **********" <<endl <<endl;

	cout<<"1) GROUND FLOOR" <<endl <<endl;
	display(floorGround , rows , columns);
	cout<<endl <<endl;

	cout<<"2) FIRST FLOOR" <<endl <<endl;
	display(floorFirst , rows , columns);
	cout<<endl <<endl;

	cout<<"3) SECOND FLOOR" <<endl <<endl;
	display(floorSecond , rows , columns);
	cout<<endl <<endl;
}
