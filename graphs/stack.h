#pragma once

template<typename T>
class Stack
{
private:
	typedef struct node_t
	{
		T data = nullptr;
		node_t* next = nullptr;
	} node_t;

	node_t* pointer = nullptr;
	size_t n = 0;
public:
	constexpr Stack() = default;
	constexpr Stack(const Stack& stack);
	constexpr Stack(Stack&& stack) noexcept;

	constexpr T& top();
	constexpr T& top() const;

	constexpr void push(const T& data);

	constexpr void pop();

	constexpr size_t& size() const;

	constexpr bool empty() const;

	~Stack();
};

template<typename T>
constexpr Stack<T>::Stack(const Stack& stack)
{
	for (node_t* tmp = stack.pointer; tmp != nullptr; tmp = tmp->next)
	{
		push(tmp->data);
	}
}

template<typename T>
constexpr Stack<T>::Stack(Stack&& stack) noexcept
{
	n = stack.n;
	pointer = stack.pointer;

	stack.n = 0;
	stack.pointer = nullptr;
}

template<typename T>
constexpr T& Stack<T>::top()
{
	return pointer->data;
}
template<typename T>
constexpr T& Stack<T>::top() const
{
	return pointer->data;
}

template<typename T>
constexpr void Stack<T>::push(const T& data)
{
	n++;
	pointer = new node_t{ data, pointer };
}

template<typename T>
constexpr void Stack<T>::pop()
{
	node_t* tmp = pointer;
	pointer = pointer->next;
	delete tmp;
	n--;
}

template<typename T>
constexpr size_t& Stack<T>::size() const
{
	return n;
}

template<typename T>
constexpr bool Stack<T>::empty() const
{
	return 0 == n;
}

template<typename T>
Stack<T>::~Stack()
{
	while (nullptr != pointer)
	{
		node_t* next = pointer->next;
		delete pointer;
		pointer = next;
	}
	n = 0;
}