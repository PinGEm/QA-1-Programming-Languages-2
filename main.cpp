#include <iostream>
#include <conio.h>
#include <limits>
#include "algorithm.h"

// Initialize Values of P & Q - FINISHED
// Handle the logical statements based off the algorithm
// Generate Conclusion

using std::cout;
using std::cin;
using std::string;

//string IS_P = "it rains"; // you have an umbrella
string IS_P = "you have an umbrella"; // you have an umbrella
string NOT_P = "you don't have an umbrella"; // you do not have an umbrella
//string NOT_P = "it's not raining"; // you do not have an umbrella

//string IS_Q = "it pours"; // it is raining
string IS_Q = "it is raining"; // it is raining
string NOT_Q = "it didn't pour"; // it is not raining
//string NOT_Q = "it didn't pour"; // it is not raining

void displayOptions();
void clearGarbageInput();

int main()
{
	// Initialize all values of P & Q.
	bool values[] = {true, false};
	
	displayTable(values, false);
	
	bool running = true;
	char userInput;
	
	cout << "\n";
	
	do
	{
		displayOptions();
		cin >> userInput;
		clearGarbageInput();
		cout << '\n';
		switch(userInput)
		{
			case '1': // Display Truth Table
				displayTable(values, false);
				break;
			case '2': // Display Logic Table
				displayTable(values, true, &IS_P, &NOT_P, &IS_Q, &NOT_Q);
				break;
			case '3': // View Individual Logic
				break;
			case '4': // Exit Program
				running = false;
				break;
			default:
				break;
		}
		
		cout << '\n';
	}while(running);
	
	getch();
	return 0;
}

void clearGarbageInput()
{
	std::cin.clear(); 
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void displayOptions()
{
	cout << "Type '1' to Display Truth Table\n";
	cout << "Type '2' to View Logical Statements\n";
	cout << "Type '3' to View Individual Conclusion\n";
	cout << "Type '4' to Exit Program\n";
	cout << "User Input: ";
}