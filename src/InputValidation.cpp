#include "pch.h"
#include "InputValidation.h"
#include <iostream>
#include <limits>

namespace InputValidation {

	void ignoreLine() {

		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
}