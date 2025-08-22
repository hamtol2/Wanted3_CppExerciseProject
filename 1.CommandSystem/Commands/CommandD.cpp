#include "CommandD.h"
#include <iostream>

void CommandD::Execute()
{
	std::cout << "CommandD Executed!" << "\n";
}

void CommandD::Undo()
{
	std::cout << "CommandD Un done!" << "\n";
}

void CommandD::ShowName()
{
	std::cout << commandName << "\n";
}