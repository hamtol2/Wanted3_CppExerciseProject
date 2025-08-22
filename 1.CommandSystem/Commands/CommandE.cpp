#include "CommandE.h"
#include <iostream>

void CommandE::Execute()
{
	std::cout << "CommandE Executed!" << "\n";
}

void CommandE::Undo()
{
	std::cout << "CommandE Un done!" << "\n";
}

void CommandE::ShowName()
{
	std::cout << commandName << "\n";
}