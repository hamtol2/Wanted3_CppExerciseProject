#pragma once

#include <iostream>

template<typename T, int Size = 10>
class Queue
{
public:
	Queue()
		: front(0), rear(0), size(Size + 1)
	{
	}

	bool IsEmpty()
	{
		return front == rear;
	}

	bool IsFull()
	{
		return (rear + 1) % size == front;
	}

	bool Enqueue(const T& value)
	{
		if (IsFull() == true)
		{
			std::cout << "Error: 큐가 가득 차 있습니다." << std::endl;
			return false;
		}

		rear = (rear + 1) % size;
		data[rear] = value;
		return true;
	}

	bool Dequeue(T& outValue)
	{
		if (IsEmpty() == true)
		{
			std::cout << "Error: 큐가 비어 있습니다." << std::endl;
			return false;
		}

		front = (front + 1) % size;
		outValue = data[front];
		data[front] = T();
		//memset(&data[front], 0, sizeof(T));
		return true;
	}

	T Peek()
	{
		if (IsEmpty() == true)
		{
			std::cout << "Error: 큐가 비어 있습니다." << std::endl;
		}
		else
		{
			return data[(front + 1) % size];
		}
	}

private:
	int front = 0;
	int rear = 0;
	size_t size = 0;
	T data[Size + 1];
};