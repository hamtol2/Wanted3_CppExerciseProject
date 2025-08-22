#pragma once

#include "ICommand.h"

class CommandE : public ICommand
{
public:
	virtual void Execute() override;
	virtual void Undo() override;
	virtual void ShowName() override;

private:
	const char* commandName = "CommandE";
};