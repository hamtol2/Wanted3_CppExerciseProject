#include <iostream>
#include <Windows.h>

#include "Container/Queue.h"
#include "Container/Stack.h"

#include "Commands/ICommand.h"
#include "Commands/CommandA.h"
#include "Commands/CommandB.h"
#include "Commands/CommandC.h"
#include "Commands/CommandD.h"
#include "Commands/CommandE.h"

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

ICommand* CreateCommand(const char* input)
{
	if (strcmp(input, "A") == 0)
	{
		return new CommandA();
	}
	else if (strcmp(input, "B") == 0)
	{
		return new CommandB();
	}
	else if (strcmp(input, "C") == 0)
	{
		return new CommandC();
	}
	else if (strcmp(input, "D") == 0)
	{
		return new CommandD();
	}
	else if (strcmp(input, "E") == 0)
	{
		return new CommandE();
	}
	return nullptr;
}

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	Queue<ICommand*> commandQueue;
	Stack<ICommand*> undoStack;
	Stack<ICommand*> redoStack;

	bool isQuit = false;
	while (!isQuit)
	{
		while (!commandQueue.IsEmpty())
		{
			ICommand* command = nullptr;
			if (commandQueue.Dequeue(command))
			{
				command->Execute();
				undoStack.Push(command);
			}
		}

		char input[50] = {};
		std::cin >> input;

		if (input[0] >= 'A' && input[0] <= 'E')
		{
			ICommand* newCommand = CreateCommand(input);
			commandQueue.Enqueue(newCommand);
		}

		if (strcmp(input, "quit") == 0)
		{
			isQuit = true;
			continue;
		}

		if (strcmp(input, "undo") == 0)
		{
			ICommand* command = undoStack.Pop();
			command->Undo();
			redoStack.Push(command);
			continue;
		}

		if (strcmp(input, "redo") == 0)
		{
			ICommand* command = redoStack.Pop();
			command->Execute();
			undoStack.Push(command);
			continue;
		}

		if (strcmp(input, "show") == 0)
		{
			std::cout << "Undo Stack:\n";
			for (int ix = undoStack.Count() - 1; ix >= 0; --ix)
			{
				std::cout << "Command " << ix + 1 << ": ";
				undoStack[ix]->ShowName();
			}

			std::cout << "\n";
			std::cout << "Redo Stack:\n";
			for (int ix = redoStack.Count() - 1; ix >= 0; --ix)
			{
				std::cout << "Command " << ix + 1 << ": ";
				redoStack[ix]->ShowName();
			}
		}
	}

	ICommand* command = nullptr;
	while (!undoStack.IsEmpty())
	{
		command = undoStack.Pop();
		delete command;
		command = nullptr;
	}

	while (!redoStack.IsEmpty())
	{
		command = redoStack.Pop();
		delete command;
		command = nullptr;
	}

	while (commandQueue.Dequeue(command))
	{
		delete command;
		command = nullptr;
	}
}