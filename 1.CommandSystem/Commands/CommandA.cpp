#include "CommandA.h"
#include <iostream>

void CommandA::Execute()
{
	std::cout << "CommandA Executed!" << "\n";
}

void CommandA::Undo()
{
	std::cout << "CommandA Un done!" << "\n";
}

void CommandA::ShowName()
{
	std::cout << commandName << "\n";
}