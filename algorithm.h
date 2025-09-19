#ifndef ALGORITHM_H
#define ALGORITHM_H

	#include <string>
	using std::string;
	// Generate All Possible Truth Values for P & Q --- BASIC TRUTH TABLE
	void generateTableValues(bool p, bool q);
	int findNextChar(int charIndex, string* text); // Helper function for generatingTableValues -- Basic Truth Table
	
	// Display Table Results --- BASIC TRUTH TABLE
	void displayTable(bool values[], bool showLogicStatements, string* is_P = nullptr, string* not_P = nullptr, string* is_Q = nullptr, string* not_Q = nullptr);
	
	// Generate All Possible Values for P & Q --- LOGICAL STATEMENT TABLE
	void generateTableValues(bool p, bool q, int section, string* is_P, string* not_P, string* is_Q, string* not_Q);
	int findEnd(int charIndex, string* text); // Helper function for generatingTableValues -- Logical Statement
	void lineWrapper(string message, string* layOut, string exampLayOut, string*& extraSpaces, int startIndex, unsigned int allowedLength, int* totalLines, int size = 0); // Helper function to wrap lines
	
	// Computing Truth Values
	bool implyOp(bool p, bool q); // Determine the statement validity : IF 'p' is true, it will imply 'q' will happen
	bool biConditionOp(bool p, bool q); // Determine the statement validity : IF AND ONLY IF BOTH VALUES ARE THE SAME
	
	bool negateOp(bool arg); // Negates a boolean
	
	bool andOp(bool p, bool q); // Determine the truth between two variables : TRUE when both p and q are TRUE
	bool orOp(bool p, bool q); // Determine the truth between two variables : TRUE when either p or q is TRUE
	bool exclus_OrOp(bool p, bool q); // Determine the truth between two variables : TRUE when P and Q is DIFFERENT.

#endif