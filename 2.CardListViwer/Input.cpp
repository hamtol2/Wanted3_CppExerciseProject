#include "Input.h"

void Input::ProcessInput()
{
	for (int ix = 0; ix < 256; ++ix)
	{
		keyStates[ix].isKeyDown = (GetAsyncKeyState(ix) & 0x8000) != 0;
	}
}

void Input::SaveKeyStates()
{
	for (int ix = 0; ix < 256; ++ix)
	{
		keyStates[ix].previousKeyDown = keyStates[ix].isKeyDown;
	}
}

bool Input::IsKeyDown(int key)
{
	return keyStates[key].isKeyDown && !keyStates[key].previousKeyDown;
}

bool Input::IsKeyUp(int key)
{
	return !keyStates[key].isKeyDown && keyStates[key].previousKeyDown;
}

bool Input::IsKey(int key)
{
	return keyStates[key].isKeyDown;
}