#pragma once

#include <Windows.h>

class Input
{
	struct KeyState
	{
		bool isKeyDown = false;
		bool previousKeyDown = false;
	};

public:

	void ProcessInput();
	void SaveKeyStates();

	bool IsKeyDown(int key);
	bool IsKeyUp(int key);
	bool IsKey(int key);

private:
	KeyState keyStates[256] = {};
};