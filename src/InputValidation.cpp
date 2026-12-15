#include "pch.h"
#include "InputValidation.h"
#include <iostream>
#include <limits>

// courtesy of learncpp.com. Removes extraneous characters including whitespace
namespace InputValidation {

	void ignoreLine() {

		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
}