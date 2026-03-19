#pragma once
#include "DynamicArray.h"
#include "Queue.h"

template <typename T>
class PriorityQueue
{
private:
	DynamicArray<Queue<T>> queue;
	size_t current = 0;
public:
	constexpr PriorityQueue() = default;
	constexpr PriorityQueue(const size_t& n) : queue(n, Queue<T>()) {}

	constexpr bool empty() const
	{
		return queue[current].empty();
	}

	constexpr T& front()
	{
		return queue[current].front();
	}
	constexpr T& front() const
	{
		return queue[current].front();
	}

	constexpr void pop()
	{
		queue[current].pop();
		while (current != 0 && queue[current].empty())
		{
			--current;
		}
	}

	constexpr void push(const T& data, const size_t& priority)
	{
		queue[priority].push(data);
		if (current < priority)
		{
			current = priority;
		}
	}

	void place(const T& data, const size_t& priority)
	{
		queue[priority].place(data);
		if (current < priority)
		{
			current = priority;
		}
	}
};