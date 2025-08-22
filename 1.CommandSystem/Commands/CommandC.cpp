#include "CommandC.h"
#include <iostream>

void CommandC::Execute()
{
	std::cout << "CommandC Executed!" << "\n";
}

void CommandC::Undo()
{
	std::cout << "CommandC Un done!" << "\n";
}

void CommandC::ShowName()
{
	std::cout << commandName << "\n";
}