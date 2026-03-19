#pragma once

template<typename T>
class Queue
{
private:
	typedef struct node_t
	{
		T data;
		node_t* next = nullptr;
	} node_t;

	size_t n = 0;
	node_t* p_front = nullptr;
	node_t* p_back = nullptr;
public:
	constexpr Queue() = default;

	constexpr T& front();
	constexpr T& front() const;

	constexpr T& back();
	constexpr T& back() const;
	
	constexpr void push(const T& data);

	constexpr void pop();

	constexpr bool empty() const;

	constexpr size_t& size() const;

	void place(const T& data);

	~Queue();
};

template<typename T>
constexpr T& Queue<T>::front()
{
	return p_front->data;
}
template<typename T>
constexpr T& Queue<T>::front() const
{
	return p_front->data;
}

template<typename T>
constexpr T& Queue<T>::back()
{
	return p_back->data;
}
template<typename T>
constexpr T& Queue<T>::back() const
{
	return p_back->data;
}

template<typename T>
constexpr void Queue<T>::push(const T& data)
{
	n++;
	if (nullptr == p_front)
	{
		p_front = new node_t{ data, nullptr };
		p_back = p_front;
		return;
	}

	p_back->next = new node_t{ data, nullptr };
	p_back = p_back->next;
}

template<typename T>
constexpr void Queue<T>::pop()
{
	n--;
	node_t* tmp = p_front;
	p_front = p_front->next;
	if (nullptr == p_front)
	{
		p_back = nullptr;
	}
	delete tmp;
}

template<typename T>
constexpr bool Queue<T>::empty() const
{
	return 0 == n;
}

template<typename T>
constexpr size_t& Queue<T>::size() const
{
	return n;
}

template<typename T>
void Queue<T>::place(const T& data)
{
	if (empty() || back() < data)
	{
		return push(data);
	}

	if (data < front())
	{
		++n;
		p_front = new node_t{ data, p_front };
		return;
	}

	for (node_t* tmp = p_front; tmp->next != nullptr; tmp = tmp->next)
	{
		if (tmp->data < data && data < tmp->next->data)
		{
			++n;
			tmp->next = new node_t{ data, tmp->next };
			return;
		}
	}
}

template<typename T>
Queue<T>::~Queue()
{
	while (!empty())
	{
		pop();
	}
}