#include "CommandB.h"
#include <iostream>

void CommandB::Execute()
{
	std::cout << "CommandB Executed!" << "\n";
}

void CommandB::Undo()
{
	std::cout << "CommandB Un done!" << "\n";
}

void CommandB::ShowName()
{
	std::cout << commandName << "\n";
}