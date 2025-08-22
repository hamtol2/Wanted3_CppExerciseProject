#pragma once

#include "ICommand.h"

class CommandD : public ICommand
{
public:
	virtual void Execute() override;
	virtual void Undo() override;
	virtual void ShowName() override;

private:
	const char* commandName = "CommandD";
};