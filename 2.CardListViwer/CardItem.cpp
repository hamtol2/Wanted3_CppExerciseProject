#include "CardItem.h"

CardItem::CardItem(int id, const char* name, const char* type, int cost, int rarity)
	: id(id), cost(cost), rarity(rarity)
{
	CopyString(&this->name, name);
	CopyString(&this->type, type);
}

CardItem::~CardItem()
{
	SafeDelete(name);
	SafeDelete(type);
}

void CardItem::Show()
{
	std::cout
		<< "\n"
		<< " -------------------\n"
		<< " Card Item Details\n"
		<< " ID    : " << id << "\n"
		<< " Name  : " << name << "\n"
		<< " Type  : " << type << "\n"
		<< " Cost  : " << cost << "\n"
		<< " Rarity: " << rarity << "\n"
		<< " -------------------\n"
		<< " Move: <- -> | ESC: quit\n";
}

void CardItem::CopyString(char** destination, const char* source)
{
	size_t length = strlen(source) + 1;
	*destination = new char[length];
	strcpy_s(*destination, length, source);
}