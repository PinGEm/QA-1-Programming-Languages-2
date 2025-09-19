#include <iostream>
#include <conio.h>
#include <limits>
#include "algorithm.h"

// shortcutting some std terms
using std::cout;
using std::cin;
using std::string;

// declaring the values of p and q
string IS_P = "you have an umbrella"; 
string NOT_P = "you don't have an umbrella";

string IS_Q = "it is raining";
string NOT_Q = "it didn't pour";

// declaring functions
void displayOptions();
void clearGarbageInput();
void changeStatement();
void drawConclusion();

// main application loop
int main()
{
	// Initialize all values of P & Q.
	bool values[] = {true, false};
	
	cout << "********************************************************************************************\n";
	cout << "                   BASIC PROBLEM-SOLVING ALGORITHM APPLICATION BOOTING UP                   \n";
	cout << "********************************************************************************************\n";
	
	bool running = true;
	char userInput;
	
	cout << "\n";
	
	// Main Application Loop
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
			case '3': // Change Statements
				changeStatement();
				break;
			case '4': // Draw a Conclusion
				drawConclusion();
				break;
			case '5': // Exit Program
				running = false;
				break;
			default:
				break;
		}
		
		cout << '\n';
	}while(running);
	
	cout << "********************************************************************************************\n";
	cout << "                   BASIC PROBLEM-SOLVING ALGORITHM APPLICATION ENDING                       \n";
	cout << "********************************************************************************************\n";
	
	getch();
	return 0;
}

void clearGarbageInput()
{
	// Clear error logs and proceed with the program as normal
	std::cin.clear(); 
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void displayOptions()
{
	cout << "Type '1' to Display Truth Table\n";
	cout << "Type '2' to View Logical Statements\n";
	cout << "Type '3' to Change Statements\n";
	cout << "Type '4' to Draw a Conclusion\n";
	cout << "Type '5' to Exit Program\n";
	cout << "User Input: ";
}

void changeStatement()
{
	// Change values of p and q
	cout << "What is p: ";
	getline(cin, IS_P);
	cout << "What is opposite of p: ";
	getline(cin, NOT_P);
	
	cout << "What is q: ";
	getline(cin, IS_Q);
	cout << "What is opposite of q: ";
	getline(cin, NOT_Q);
}

void drawConclusion()
{
	// Ask user on what things should be true, and what kind of logic they want to apply
	cout << "-------\n";
	cout << "P: " << IS_P << '\n';
	cout << "Q: " << IS_Q << '\n';
	
	string endMessage;
	char userInput;
	
	cout << "Is 'P' true? (Type 'T' if true): ";
	cin >> userInput;
	bool p = (userInput == 'T' || userInput == 't');
	clearGarbageInput();
	
	cout << "Is 'Q' true? (Type 'T' if true): ";
	cin >> userInput;
	bool q = (userInput == 'T' || userInput == 't');
	clearGarbageInput();
	
	bool isStatementValid = false;
	cout << "Type '1' to check Implication\n";
	cout << "Type '2' to check BiConditionals\n";
	cout << "Type '3' to check Differences\n";
	cout << "Type '4' to check AND\n";
	cout << "Type '5' to check OR\n";
	
	do
	{
		cin >> userInput;
		clearGarbageInput();
		
		switch(userInput)
		{
			case '1': // Imply
				isStatementValid = implyOp(p,q);
				endMessage = (p ? IS_P : NOT_P) + ", therefore " + (q ? IS_Q : NOT_Q);
				break;
			case '2': // BiConditionals
				isStatementValid = biConditionOp(p,q);
				endMessage = (p ? IS_P : NOT_P) + " is true IF AND ONLY IF " + (q ? IS_Q : NOT_Q);
				break;
			case '3': // Exclusive Or
				isStatementValid = exclus_OrOp(p,q);
				endMessage = string("Either ") + (p ? IS_P : NOT_P) + ", or " + (q ? IS_Q : NOT_Q) + ", but not both";
				break;
			case '4': // And
				isStatementValid = andOp(p,q);
				endMessage = (p ? IS_P : NOT_P) + " AND " + (q ? IS_Q : NOT_Q);
				break;
			case '5': // Or
				isStatementValid = orOp(p,q);
				endMessage = (p ? IS_P : NOT_P) + " OR " + (q ? IS_Q : NOT_Q);
				break;
			default:
				cout << "Type a proper number!";
				break;
		}
	}while (userInput < '1' || userInput > '5');
	
	cout << "The expression: " << endMessage << '\n';
	cout << "This statement is " << (isStatementValid ? "TRUE\n" : "FALSE\n");
	cout << "-------\n";
}