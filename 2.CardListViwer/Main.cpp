#include <iostream>
#include <Windows.h>
#include "Vector.h"
#include "Core.h"
#include "CardItem.h"
#include "Input.h"

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

void LoadCardList(const char* filename, Vector<CardItem*>& items);

void ClearScreen()
{
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, 0 });
	std::cout
		<< "                          \n"
		<< "                          \n"
		<< "                          \n"
		<< "                          \n"
		<< "                          \n"
		<< "                          \n"
		<< "                          \n"
		<< "                          \n"
		<< "                          \n";
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, 0 });
}

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	CONSOLE_CURSOR_INFO info;
	GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
	info.bVisible = false;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

	Vector<CardItem*> items;
	items.Reserve(100);
	LoadCardList("Data/CardItemList.txt", items);

	Input input;

	int currentIndex = 0;
	items[currentIndex]->Show();

	bool isQuit = false;
	while (!isQuit)
	{
		input.ProcessInput();

		if (input.IsKeyDown(VK_ESCAPE))
		{
			isQuit = true;
		}

		if (input.IsKeyDown(VK_LEFT))
		{
			ClearScreen();
			currentIndex = (currentIndex - 1 + (int)items.Size()) % (int)items.Size();
			items[currentIndex]->Show();
		}

		if (input.IsKeyDown(VK_RIGHT))
		{
			ClearScreen();
			currentIndex = (currentIndex + 1) % (int)items.Size();
			items[currentIndex]->Show();
		}

		input.SaveKeyStates();
	}

	for (CardItem* item : items)
	{
		SafeDelete(item);
	}
}

void LoadCardList(const char* filename, Vector<CardItem*>& items)
{
	FILE* file = nullptr;
	fopen_s(&file, filename, "rt");

	if (file == nullptr)
	{
		std::cerr << "Failed to open file: " << filename << "\n";
		__debugbreak();
		return;
	}

	fseek(file, 0, SEEK_END);
	size_t fileLength = ftell(file);
	rewind(file);

	char* fileBuffer = new char[fileLength + 1];
	memset(fileBuffer, 0, sizeof(fileLength + 1));

	fread(fileBuffer, sizeof(char), fileLength, file);

	char* fileBufferContext = nullptr;
	char* line = strtok_s(fileBuffer, "\n", &fileBufferContext);

	while (fileBufferContext && strcmp(fileBufferContext, "") != 0)
	{
		line = strtok_s(nullptr, "\n", &fileBufferContext);

		char* context = nullptr;
		char* token = strtok_s(line, ",", &context);

		int id = 0;
		char name[50] = {};
		char type[50] = {};
		int cost = 0;
		int rarity = 0;

		int order = 0;
		while (token)
		{
			switch (order)
			{
				case 0: id = atoi(token); break;
				case 1: strcpy_s(name, sizeof(name), token); break;
				case 2: strcpy_s(type, sizeof(type), token); break;
				case 3: cost = atoi(token); break;
				case 4: rarity = atoi(token); break;
			}

			token = strtok_s(nullptr, ",", &context);
			++order;
		}

		items.PushBack(new CardItem(id, name, type, cost, rarity));
	}

	delete[] fileBuffer;
	fileBuffer = nullptr;
	fclose(file);
}