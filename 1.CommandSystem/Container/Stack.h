#pragma once

#include <iostream>

const int maxCount = 100;

template<typename T>
class Stack
{
public:
	Stack()
	{
		Clear();
	}

	// 초기화.
	void Clear()
	{
		count = 0;
	}

	// 스택에 저장된 개수.
	int Count() const
	{
		return count;
	}

	// 저장된 데이터가 없는지 확인.
	bool IsEmpty()
	{
		return count == 0;
	}

	// 데이터 저장.
	bool Push(T value)
	{
		// 저장 가능한 개수를 넘었는지 확인.
		if (count >= maxCount)
		{
			return false;
		}

		// 저장 후 개수를 하나 늘린다.
		data[count] = value;
		count++;

		return true;
	}

	// 스택에서 데이터 빼기.
	T Pop()
	{
		// 저장된 데이터가 없으면 0을 반환.
		if (count < 1)
		{
			return 0;
		}

		// 개수를 하나 감소시킨 후 반환.
		--count;
		return data[count];
	}

	T operator[](int index) const
	{
		if (index < 0 || index >= count)
		{
			std::cerr << "Index out of bounds: " << index << "\n";
			return T();
		}
		return data[index];
	}

private:
	T data[maxCount] = { };
	int count = 0;
};