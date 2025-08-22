#pragma once

#include "ICommand.h"

class CommandA : public ICommand
{
public:
	virtual void Execute() override;
	virtual void Undo() override;
	virtual void ShowName() override;

private:
	const char* commandName = "CommandA";
};