#pragma once

#include <iostream>
#include "Core.h"

class CardItem
{
public:
	CardItem(int id, const char* name, const char* type, int cost, int rarity);
	~CardItem();

	void Show();

private:
	void CopyString(char** destination, const char* source);

public:
	int id = 0;
	char* name = nullptr;
	char* type = nullptr;
	int cost = 0;
	int rarity = 0;
};