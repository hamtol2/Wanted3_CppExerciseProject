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

template<typename T>
void SafeDelete(T*& pointer)
{
	if (pointer != nullptr)
	{
		delete pointer;
		pointer = nullptr;
	}
}

ICommand* CreateCommand(const char* input);
void ProgramLoop(Queue<ICommand*>& commandQueue, Stack<ICommand*>& undoStack, Stack<ICommand*>& redoStack);
void Cleanup(Queue<ICommand*>& commandQueue, Stack<ICommand*>& undoStack, Stack<ICommand*>& redoStack);

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	Queue<ICommand*> commandQueue;
	Stack<ICommand*> undoStack;
	Stack<ICommand*> redoStack;

	ProgramLoop(commandQueue, undoStack, redoStack);
	Cleanup(commandQueue, undoStack, redoStack);
}

ICommand* CreateCommand(const char* input)
{
	if (strcmp(input, "A") == 0 || strcmp(input, "a") == 0)
	{
		return new CommandA();
	}
	else if (strcmp(input, "B") == 0 || strcmp(input, "b") == 0)
	{
		return new CommandB();
	}
	else if (strcmp(input, "C") == 0 || strcmp(input, "c") == 0)
	{
		return new CommandC();
	}
	else if (strcmp(input, "D") == 0 || strcmp(input, "d") == 0)
	{
		return new CommandD();
	}
	else if (strcmp(input, "E") == 0 || strcmp(input, "e") == 0)
	{
		return new CommandE();
	}
	return nullptr;
}

void ProgramLoop(Queue<ICommand*>& commandQueue, Stack<ICommand*>& undoStack, Stack<ICommand*>& redoStack)
{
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

		if ((input[0] >= 'A' && input[0] <= 'E') || (input[0] >= 'a' && input[0] <= 'e'))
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
}

void Cleanup(Queue<ICommand*>& commandQueue, Stack<ICommand*>& undoStack, Stack<ICommand*>& redoStack)
{
	ICommand* command = nullptr;
	while (!undoStack.IsEmpty())
	{
		command = undoStack.Pop();
		SafeDelete(command);
	}

	while (!redoStack.IsEmpty())
	{
		command = redoStack.Pop();
		SafeDelete(command);
	}

	while (commandQueue.Dequeue(command))
	{
		SafeDelete(command);
	}
}