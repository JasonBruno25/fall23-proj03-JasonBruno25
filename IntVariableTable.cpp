#include "IntVariableTable.h"
#include "Tokens.h"
#include <assert.h>
#include <iostream>
#include <iomanip>





// The IntVariableTable constructor dynamically allocates the fixed size array of integer variables.

IntVariableTable::IntVariableTable()
{
	int_variable_table = new IntVariableEntry[MAX_INT_VARIABLES];
}


// The IntVariableTable destructor deallocates the integer variable array.

IntVariableTable::~IntVariableTable()
{
	delete[] int_variable_table;
}


// Returns the number of variables added to the integer variable table.

int IntVariableTable::numVariables() const
{
	return num_int_variables;
}


// Returns the index of the string token argument in the integer variable table,
// or -1 if the variable name is not found in the integer variable table.

int IntVariableTable::lookupVariable(const std::string& token) const
{
	// needs to iterate through the integer variable table

	for (int i = 0; i < num_int_variables; i++)
	{
		if (int_variable_table[i].name == token)
		{
			return i;
		}
	}

	// else
	return -1;

}


// Adds integer variable name and initial value string tokens to the integer variable
// table, and returns the index of the table entry used to store the variable.
// If the variable name is already present in the integer variable table, a message is
// generated and the table entry index is returned.
// If there is no available entry in the integer variable table, a message is generated
// and -1 is returned.

int IntVariableTable::defineVariable(const std::string& token1, const std::string& token2)
{
	// add the integer variable name and initial value string to the table
	// check if it is or it isn't already in the table
	// generate a message if there is no available entry in the integer variable table and return -1

	int tokenValue = lookupVariable(token1); // calls the lookupVariable to check if the member function is there
	//  no double entry
	if (tokenValue != -1) 
	{
		std::cout << "The variable '" << token1 << "' is already stored in the integer variable table." << std::endl;
		return tokenValue;
	}


	if (num_int_variables >= MAX_INT_VARIABLES) 
	{
		std::cout << "No available entry in the integer variable table." << std::endl;
		return -1;
	}

	// now add the value to the table
	int_variable_table[num_int_variables].name = token1;
	int_variable_table[num_int_variables].value = std::stoi(token2);
	num_int_variables++;

	return (num_int_variables - 1); // should return the last index after it is added into the the variable table
}


// Returns the name string present in the integer variable table entry specified
// by the index argument.
// An assertion is triggered if the index argument is out of bounds.

std::string IntVariableTable::getName(int index) const
{
	assert(validIndex(index));

	return int_variable_table[index].name;
}


// Returns the numeric value present in the integer variable table entry specified
// by the index argument.
// An assertion is triggered if the index argument is out of bounds.

int IntVariableTable::getValue(int index) const
{
	assert(validIndex(index));

	return int_variable_table[index].value;
}


// Sets the numeric value in the integer variable table entry specified by the index argument.
// An assertion is triggered if the index argument is out of bounds.

void IntVariableTable::setValue(int index, int value)
{
	assert(validIndex(index));

	int_variable_table[index].value = value;
}


// Returns whether the argument is a valid integer variable table index.

bool IntVariableTable::validIndex(int index) const
{
	return ((index >= 0) && (index < num_int_variables));
}


// Displays the contents of the integer variable table on the console.

void IntVariableTable::display() const
{
	if (num_int_variables == 0) {
		std::cout << std::endl << "The integer variable table is empty" << std::endl;
	}
	else {
		std::cout << std::endl << "Integer variable table: [index | variable name | initial value]" << std::endl << std::endl;
		for (int i = 0; i < num_int_variables; i++) {
			std::cout << std::right << std::setw(8)  << i << "    "
				 << std::left  << std::setw(24) << addQuotes(int_variable_table[i].name)
				 << std::right << std::setw(8)  << int_variable_table[i].value << std::endl;
		}
	}
}
