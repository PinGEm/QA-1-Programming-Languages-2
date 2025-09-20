#include <iostream>
#include "algorithm.h"

using std::cout;
using std::string;

// Find the index of the character '|' to know the width of the row
int findEnd(int charIndex, string* text)
{
	for(long long unsigned int i = charIndex; i < text->length(); i++)
	{
		char c = (*text)[i];
		if(c == '|')
		{
			return i; // return the index at which '|' exists at
		}
	}
	
	return -1; // indicate that an error happened
}

// Find the index of the next character (FOR THE TRUTH TABLE LOOK-UP ONLY)
int findNextChar(int charIndex, string* text)
{
	for(long long unsigned int i = charIndex; i < text->length(); i++)
	{
		char c = (*text)[i];
		if( ( (int)c >= '0' && (int)c <= '9') || c == 'a' || c == 'b')
		{
			return i; // Return the index at which the letter or number exists at
		}
	}
	
	return -1; // indicate that an error happened
}

void displayTable(bool values[], bool showLogicStatements, string* is_P, string* not_P, string* is_Q, string* not_Q)
{
	if(!showLogicStatements)
	{
		// Showing the Basic Truth Table
		cout << "|-----|-----|-------|-------|-------|---------|---------|-------|---------|-----------|-----------|------------|\n";
		cout << "|  P  |  Q  |  P^Q  |  PvQ  |  ~P   |  P->Q   |  P(+)Q  |  ~Q   |  P<->Q  |  ~(P^Q)   |   ~(PvQ)  |  ~Q -> ~P  |\n";
		cout << "|-----|-----|-------|-------|-------|---------|---------|-------|---------|-----------|-----------|------------|\n";
		
		for(int i = 0; i < 2; i++)
		{
			bool p = values[i];
			for(int j = 0; j < 2; j++)
			{
				bool q = values[j];
				generateTableValues(p,q); // call the basic truth table overloaded function
			}
		}	
	}
	else
	{
		if(is_P == nullptr || not_P == nullptr || is_Q == nullptr || not_Q == nullptr)
		{
			return; // immediately return if these values are not given
		}
		
		// Showing the Logic Statement Table
		cout << "|-----------------|-----------------|-------------------|-------------------|-------------------|---------------------|\n";
		cout << "|P:               |Q:               |P^Q:               |PvQ:               |~P:                |P->Q:                |\n";
		cout << "|-----------------|-----------------|-------------------|-------------------|-------------------|---------------------|\n";
		
		for(int i = 0; i < 2; i++)
		{
			bool p = values[i];
			for(int j = 0; j < 2; j++)
			{
				bool q = values[j];
				generateTableValues(p,q,1, is_P, not_P, is_Q, not_Q); // call the logical statement table overloaded function : TABLE 1
			}
		}
		
		cout << "\n|-----------------|-----------------|---------------------|-------------------|---------------------|\n";
		cout << "|P:               |Q:               |P(+)Q:               |~Q:                |P<->Q:               |\n";
		cout << "|-----------------|-----------------|---------------------|-------------------|---------------------|\n";
		
		
		for(int i = 0; i < 2; i++)
		{
			bool p = values[i];
			for(int j = 0; j < 2; j++)
			{
				bool q = values[j];
				generateTableValues(p,q,2, is_P, not_P, is_Q, not_Q); // call the logical statement table overloaded function : TABLE 2
			}
		}
		
		cout << "\n|-----------------|-----------------|-----------------------|------------------------|------------------------|\n";
		cout << "|P:               |Q:               |~(P^Q):                |~(PvQ):                 |~Q -> ~P:               |\n";
		cout << "|-----------------|-----------------|-----------------------|------------------------|------------------------|\n";
		
		
		for(int i = 0; i < 2; i++)
		{
			bool p = values[i];
			for(int j = 0; j < 2; j++)
			{
				bool q = values[j];
				generateTableValues(p,q,3, is_P, not_P, is_Q, not_Q); // call the logical statement table overloaded function : TABLE 3
			}
		}
	}
}

// <----------------------------------------------------------> BASIC TRUTH TABLE <---------------------------------------------------------->
void generateTableValues(bool p, bool q)
{
	string tableLayout = "|  0  |  1  |   2   |   3   |   4   |    5    |    6    |   7   |    8    |     9     |     a     |     b      |\n";
	unsigned int charIndex = 0;
	
	for(int i = 0; i <= 11; i++)
	{
		charIndex = findNextChar((long long)charIndex, &tableLayout);
		
		// For each iteration, change the value
		if(i == 0) {tableLayout[charIndex] = (p ? 'T' : 'F');} // value of P 
		if(i == 1) {tableLayout[charIndex] = (q ? 'T' : 'F');} // value of Q 
		if(i == 2) {tableLayout[charIndex] = (andOp(p,q) ? 'T' : 'F');} // AND of 'P' and 'Q'
		if(i == 3) {tableLayout[charIndex] = (orOp(p,q) ? 'T' : 'F');} // OR of 'P' and 'Q' 
		if(i == 4) {tableLayout[charIndex] = (negateOp(p) ? 'T' : 'F');} // negation of 'P' 
		if(i == 5) {tableLayout[charIndex] = (implyOp(p,q) ? 'T' : 'F');} // imply that when P happens, Q happens
		if(i == 6) {tableLayout[charIndex] = (exclus_OrOp(p,q) ? 'T' : 'F');} // find DIFFERENCE between 'P' and 'Q'
		if(i == 7) {tableLayout[charIndex] = (negateOp(q) ? 'T' : 'F');} // negation of 'Q'
		if(i == 8) {tableLayout[charIndex] = (biConditionOp(p,q) ? 'T' : 'F');} // find SIMILARITY between 'P' and 'Q'
		if(i == 9) {tableLayout[charIndex] = (negateOp(andOp(p,q)) ? 'T' : 'F');} // Negate AND of 'P' and 'Q'
		if(i == 10) {tableLayout[charIndex] = (negateOp(orOp(p,q)) ? 'T' : 'F');} // Negate OR of 'P' and 'Q'
		if(i == 11) {tableLayout[charIndex] = (implyOp(negateOp(q), negateOp(p)) ? 'T' : 'F');} // Contrapositive of 'P' and 'Q' 
	}
	
	cout << tableLayout;
	
	cout << "|-----|-----|-------|-------|-------|---------|---------|-------|---------|-----------|-----------|------------|\n";
}

// <---------------------------------------------------> LOGICAL STATEMENT TRUTH TABLE <---------------------------------------------------------->
void generateTableValues(bool p, bool q, int section,string* is_P, string* not_P, string* is_Q, string* not_Q)
{
	unsigned int charIndex = 0;
	unsigned int maxSpace = 0;
	unsigned int allowedLength = 0;
	string layOut;
	string exampLayout_1 = "|0                |1                |2                  |3                  |4                  |5                    |\n";
	string exampLayout_2 = "|0                |1                |2                    |3                  |4                    |\n";
	string exampLayout_3 = "|0                |1                |2                      |3                       |4                       |\n";
	
	int totalLines = 0;
	string message;
	string* extraSpace = nullptr;
	
	// Handles the Content Inside the Table
	switch(section)
	{
		case 1: // FIRST TABLE
			layOut = exampLayout_1;
			for(int i = 0; i <= 5; i++)
			{
				charIndex = findNextChar((long long)charIndex, &layOut);
				maxSpace = findEnd((long long)charIndex, &layOut);
				allowedLength = maxSpace - charIndex;
				
				if(i == 0) { message = p ? *is_P : *not_P; } // Show All Values of P
				
				if(i == 1) { message = q ? *is_Q : *not_Q; } // Show All Values of Q
				
				if(i == 2) // Show All Values of P and Q
				{
					message = p ? *is_P : *not_P;
					message += " and ";
					message += q ? *is_Q : *not_Q;
				}
				
				if(i == 3) // Show All Values of P or Q
				{
					message = p ? *is_P : *not_P;
					message += " or ";
					message += q ? *is_Q : *not_Q;
				}
				
				if(i == 4) { message = negateOp(p) ? *is_P : *not_P; } // Show All Values of Negated P
				
				if(i == 5) // Show the implication of P -> Q
				{
					message = p ? *is_P : *not_P;
					message += " therefore ";
					message += q ? *is_Q : *not_Q;
				}
				
				// Determine how much lines the message takes up.
				lineWrapper(message, &layOut, exampLayout_1, extraSpace, charIndex, allowedLength, &totalLines, totalLines - 1);
				charIndex = maxSpace; // Update the charIndex to go to the next row.
			}
			break;
		case 2: // SECOND TABLE
			layOut = exampLayout_2;
			for(int i = 0; i <= 4; i++)
			{
				charIndex = findNextChar((long long)charIndex, &layOut);
				maxSpace = findEnd((long long)charIndex, &layOut);
				allowedLength = maxSpace - charIndex;
				
				if(i == 0) { message = p ? *is_P : *not_P; } // Show All Values of P
				
				if(i == 1) { message = q ? *is_Q : *not_Q; } // Show All Values of Q
				
				if(i == 2) // Show All Values of P or Q if one of them are different
				{
					message = "either ";
					message += p ? *is_P : *not_P;
					message += " or ";
					message += q ? *is_Q : *not_Q;
				}
				
				if(i == 3) { message = negateOp(q) ? *is_Q : *not_Q; } // Show All Values of Negated Q
				
				if(i == 4) // Show All Values of P IF AND ONLY IF Q 
				{
					message = p ? *is_P : *not_P;
					message += " if and only if ";
					message += q ? *is_Q : *not_Q;
				}
				
				// Determine how much lines the message takes up.
				lineWrapper(message, &layOut, exampLayout_2, extraSpace, charIndex, allowedLength, &totalLines, totalLines - 1);
				charIndex = maxSpace; // Update the charIndex to go to the next row.
			}
			break;
		case 3: // THIRD TABLE
			layOut = exampLayout_3;
			for(int i = 0; i <= 4; i++)
			{
				charIndex = findNextChar((long long)charIndex, &layOut);
				maxSpace = findEnd((long long)charIndex, &layOut);
				allowedLength = maxSpace - charIndex;
				
				if(i == 0) { message = p ? *is_P : *not_P; } // Show All Values of P
				
				if(i == 1) { message = q ? *is_Q : *not_Q; } // Show All Values of Q
				
				if(i == 2) // Show all value of P and Q negated (NAND)
				{
					message = negateOp(p) ? *is_P : *not_P;
					message += " and ";
					message += negateOp(q) ? *is_Q : *not_Q;
				}
				
				if(i == 3) // Show all value of P or Q negated (NOR)
				{
					message = negateOp(p) ? *is_P : *not_P;
					message += " or ";
					message += negateOp(q) ? *is_Q : *not_Q;
				}					
				
				if(i == 4) // Show all values of negated Q implying negative P (contrapositive of implication)
				{
					message = negateOp(q) ? *is_Q : *not_Q;
					message += " implies ";
					message += negateOp(p) ? *is_P : *not_P;
				}
				
				// Determine how much lines the message takes up.
				lineWrapper(message, &layOut, exampLayout_3, extraSpace, charIndex, allowedLength, &totalLines, totalLines - 1);
				charIndex = maxSpace; // Update the charIndex to go to the next row.
			}
			break;
	}
	
	// Display The Table Values
	cout << layOut;
	
	// REMOVING ALL NUMBERS REMAINING IN THE ROW
	for(int i = 0; i < totalLines - 1; i++)
	{
		int currIndex = 0;
		for(char c : extraSpace[i])
		{
			if( (int)c >= '0' && (int)c <= '9')
			{
				extraSpace[i][currIndex] = ' ';
			}
			
			currIndex++;
		}
	}
	
	for(int i = 0; i < totalLines - 1; i++)
	{
		cout << extraSpace[i];
	}
	
	delete[] extraSpace; // Free up memory now that we don't need it anymore
	
	// Use the proper ending section
	switch(section)
	{
		case 1: cout << "|-----------------|-----------------|-------------------|-------------------|-------------------|---------------------|\n"; break;
		case 2: cout << "|-----------------|-----------------|---------------------|-------------------|---------------------|\n"; break;
		case 3: cout << "|-----------------|-----------------|-----------------------|------------------------|------------------------|\n"; break;
	}
}

// Helper Function to wrap each message into its own individual boxes
void lineWrapper(string message, string* layOut, string exampLayOut, string*& extraSpaces, int startIndex, unsigned int allowedLength, int* totalLines, int size)
{
	double totalRawLines;
	int neededLines;
	bool createdNewSpace = false;
	string* oldSpace = nullptr;
	
	if(message.length() >= allowedLength-1)
	{
		
		// Check if we'll break any characters in the first line 
		if( (message[allowedLength-1] >= 'a' || message[allowedLength-1] <= 'z' ) &&
			(message[allowedLength] >= 'A' || message[allowedLength] <= 'Z' ) )
		{
			char storedChar = message[allowedLength - 1];
			message[allowedLength - 1] = '-';
			
			if(allowedLength <= (unsigned)size)
			{
				message.insert(allowedLength, 1, storedChar);
			}
			else
			{
				message.insert(allowedLength-1, 1, storedChar);
			}
		}
		
		// Get the Lines Needed for this Message
		totalRawLines = (double)message.length() / (double)allowedLength;
		neededLines = totalRawLines > (int)totalRawLines ? (int)totalRawLines + 1 : (int)totalRawLines;
		
		if(neededLines > *totalLines)
		{
			*totalLines = neededLines; // If the needed lines is higher, let totalLines know
		}
		
		if(size < neededLines && extraSpaces != nullptr)
		{
			// COPY THE OLD SPACE BEFORE DELETING
			oldSpace = new string[size];
			for(int i = 0; i < size; i++)
			{
				oldSpace[i] = extraSpaces[i];
			}
			
			// delete to make new space for the new lines
			delete[] extraSpaces; 
			extraSpaces = new string[neededLines - 1];
			
			for(int i = 0; i < neededLines - 1; i++)
			{
				if(i < size)
				{
					// Copy pre-existing data
					extraSpaces[i] = oldSpace[i];
				}
				else
				{
					// Input template data
					extraSpaces[i] = exampLayOut;
				}
			}
			
			delete[] oldSpace; // immediately delete as it's no longer needed
		}
		else if(extraSpaces == nullptr)
		{
			createdNewSpace = true;
			extraSpaces = new string[neededLines - 1];
		}
		
		if(createdNewSpace)
		{
			// Create the empty spaces
			for(int i = 0; i < neededLines - 1; i++)
			{
				extraSpaces[i] = exampLayOut;
			}
		}
		
		// Write to the first line
		layOut->replace(startIndex,allowedLength,message.substr(0,allowedLength));
		
		// Write to the empty spaces
		for(int i = 0; i < neededLines - 1; i++)
		{	
			// Get the start index of the current line we're on
			unsigned int start = allowedLength * (i + 1);

			// Get the remainder to check if this is the last message
			unsigned int remaining = message.length() - start;
			unsigned int len = (allowedLength < remaining) ? allowedLength : remaining;
			
			
			// Check to see if we're cutting off a word
			char lastChar = message[start + len -1];
			char nextLineChar = message[start + len];
			
			string currentLineMessage = message.substr(start,len); // Store current message
			
			if( ((lastChar >= 'a' && lastChar <= 'z') || (lastChar >= 'A' && lastChar <= 'Z')) && 
				((nextLineChar >= 'a' && nextLineChar <= 'z') || (nextLineChar >= 'A' && nextLineChar <= 'Z')) ) // If lastChar & nextLineChar are characters, that we're cutting off a word.
			{
				// Store the character we're moving, then push it forward.
				char movedChar = currentLineMessage[len - 1];
				currentLineMessage[len - 1] = '-';
				message.insert(start + len, 1, movedChar);
			}
			
			// Replace the character at extraSpaces with the current line messages given the proper amount of space it needs.
			extraSpaces[i].replace(startIndex, len, currentLineMessage);
		}
	}
	else
	{
		// If we know that the message won't overflow, just replace it normally.
		layOut->replace(startIndex,message.length(),message);
	}
}

bool implyOp(bool p, bool q) // Determine the statement validity : IF 'p' is true, it will imply 'q' will happen
{
	if(q == false)
	{
		return (p == true) ? false : true;
	}
	
	return true;
}
bool biConditionOp(bool p, bool q) // Determine the statement validity : IF AND ONLY IF BOTH VALUES ARE THE SAME
{
	return p == q;
}

bool negateOp(bool arg) // Negates a boolean
{
	return !arg;
}

bool andOp(bool p, bool q) // Determine the truth between two variables : TRUE when both p and q are TRUE
{
	if(p == true && q == true)
	{
		return true;
	}
	
	return false;
}

bool orOp(bool p, bool q) // Determine the truth between two variables : TRUE when either p or q is TRUE
{
	return p || q;
}

bool exclus_OrOp(bool p, bool q) // Determine the truth between two variables : TRUE when P and Q is DIFFERENT.
{
	return p != q;
}