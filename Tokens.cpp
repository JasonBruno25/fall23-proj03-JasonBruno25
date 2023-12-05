#include "Tokens.h"
#include "Opcodes.h"
#include <cctype>


using namespace std;


// Returns whether the string token argument represents an identifier such as a variable name.
// Identifier names are non-empty, begin with an alphabetic character, are not terminated with a ':' character,
// and are not an opcode.
// No other error checking is performed.

bool isIdentifier(const std::string& token)
{
	// such as a variable name
	// checks it is not empty
	// check if it begins with an alphabetic character (isalpha)
	// and does not end with a ':' char (back())
	// and it is not an opcode (isOpcode())

	if (isblank(token.front()) ||
		!isalpha(token.front()) ||
		token.back() == ':' ||
		isOpcode(token)
		)
	{
		return false; // if any of these is true, it should be false
	}
	else
	{
		return true;
	}
}


// Returns whether the string token argument represents an integer constant.
// Integer constants are non-empty and contain only digits optionally preceded by a '+' or '-' sign.

bool isIntConstant(const std::string& token)
{

	// if it is integer
	// non-empty 
	// only digits (isdigit()

	if ( isblank(token.front()) || 
		   ( !isdigit(token[0]) && 
			    token[0] != '+' && 
			    token[0] != '-'
			)
	   ) 
	{
		return false; // if any of these is true it should be false
	}

	// now we need to make sure all values within the token
	// are digits
	for (size_t i = 1; i < token.length(); i++)
	{
		if (!isdigit(token[i]))
		{
			return false;
		}
	}

	return true; // otherwise... make all conditins in which it would
	// not fit

}


// Returns whether the string token argument represents a label definition.
// Labels are non-empty, begin with an alphabetic character, and are terminated with a ':' character.
// No other error checking is performed.

bool isLabelDefinition(const std::string& token)
{
	// labels are not empty
	// begins with an alphabetic character
	// has to end with :
	if (isblank(token.front()) || !isalpha(token.front()) || token.back() == ':')
	{
		return false;
	}

	// no other error checkings is necessary
	// doesn't say that in the tests
	// have to check all characters and values
	for (char c : token.substr(0, token.length() - 1)) 
	{
		if (!isalnum(c)) 
		{
			return false;
		}
	}

	return true; // this could probably be a single line command
}


// Returns whether the string token argument represents a drone command.
// Drone commands consist of at least 2 characters where the first character is '<'
// and the last character is '>'.
// No other error checking is performed.

bool isDroneCommand(const std::string& token)
{
	return ( token.front() == '<' && token.back() == '>' && token.length() >= 2);
}


// Returns whether the string token argument represents an opcode.

bool isOpcode(const std::string& token)
{
	return (stringToOpcode(token) != Opcodes::UNDEFINED);
}


// Return the string argument surrounded with double quotes.

std::string addQuotes(const std::string& token)
{
	return ('"' + token + '"');
}
