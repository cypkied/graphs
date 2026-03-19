#pragma once
#include <istream>
#include <stdexcept>

//Na wzór https://en.cppreference.com/w/cpp/container/array
template<typename T>
class DynamicArray
{
protected:
	size_t n = 0;
	T* pointer = nullptr;

	friend std::istream& operator>>(std::istream& in, DynamicArray& dynamic_array)
	{
		dynamic_array.n = 0;
		delete[] dynamic_array.pointer;

		in >> dynamic_array.n;
		
		dynamic_array.pointer = new T[dynamic_array.n];

		for (size_t i = 0; i < dynamic_array.n; i++)
		{
			in >> dynamic_array[i];
		}

		return in;
	}
public:
	constexpr DynamicArray() = default;
	constexpr DynamicArray(const size_t& n);
	constexpr DynamicArray(const size_t& n, const T& data);
	constexpr DynamicArray(const DynamicArray& dynamic_array);
	constexpr DynamicArray(DynamicArray&& dynamic_array) noexcept;

	constexpr T& at(const size_t& index);
	constexpr T& at(const size_t& index) const;

	constexpr T& operator[](const size_t& index);
	constexpr T& operator[](const size_t& index) const;

	constexpr const DynamicArray<T>& operator=(const DynamicArray<T>& dynamic_array);

	constexpr T& front();
	constexpr T& front() const;

	constexpr T& back();
	constexpr T& back() const;

	constexpr T* data() noexcept;
	constexpr T* data() const;

	constexpr bool empty() const;

	constexpr const size_t& size() const;

	constexpr void fill(const T& data);

	~DynamicArray();
};

template<typename T>
constexpr DynamicArray<T>::DynamicArray(const size_t& n)
{
	this->n = n;
	pointer = new T[n];
}

template<typename T>
constexpr DynamicArray<T>::DynamicArray(const size_t& n, const T& data)
{
	this->n = n;
	pointer = new T[n];
	for (size_t i = 0; i < n; i++)
	{
		pointer[i] = data;
	}
}

template<typename T>
constexpr DynamicArray<T>::DynamicArray(const DynamicArray& dynamic_array)
{
	n = dynamic_array.n;
	pointer = new T[n];
	for (size_t i = 0; i < n; i++)
	{
		pointer[i] = dynamic_array.pointer[i];
	}
}

template<typename T>
constexpr DynamicArray<T>::DynamicArray(DynamicArray&& dynamic_array) noexcept
	: n(dynamic_array.n), pointer(dynamic_array.pointer)
{
	dynamic_array.n = 0;
	dynamic_array.pointer = nullptr;
}

template<typename T>
constexpr T& DynamicArray<T>::at(const size_t& index)
{
	if (index < n)
	{
		return pointer[index];
	}

	throw std::out_of_range("");
}
template<typename T>
constexpr T& DynamicArray<T>::at(const size_t& index) const
{
	if (index < n)
	{
		return pointer[index];
	}

	throw std::out_of_range("");
}

template<typename T>
constexpr T& DynamicArray<T>::operator[](const size_t& index)
{
	return pointer[index];
}
template<typename T>
constexpr T& DynamicArray<T>::operator[](const size_t& index) const
{
	return pointer[index];
}

template<typename T>
constexpr const DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray<T>& dynamic_array)
{
	delete[] pointer;

	n = dynamic_array.n;
	pointer = new T[n];

	for (size_t i = 0; i < n; i++)
	{
		pointer[i] = dynamic_array[i];
	}

	return dynamic_array;
}

template<typename T>
constexpr T& DynamicArray<T>::front()
{
	return pointer[0];
}
template<typename T>
constexpr T& DynamicArray<T>::front() const
{
	return pointer[0];
}

template<typename T>
constexpr T& DynamicArray<T>::back()
{
	return pointer[n - 1];
}
template<typename T>
constexpr T& DynamicArray<T>::back() const
{
	return pointer[n - 1];
}

template<typename T>
constexpr T* DynamicArray<T>::data() noexcept
{
	return pointer;
}
template<typename T>
constexpr T* DynamicArray<T>::data() const
{
	return pointer;
}

template<typename T>
constexpr bool DynamicArray<T>::empty() const
{
	return 0 == n || nullptr == pointer;
}

template<typename T>
constexpr const size_t& DynamicArray<T>::size() const
{
	return n;
}

template<typename T>
constexpr void DynamicArray<T>::fill(const T& data)
{
	for (size_t i = 0; i < n; i++)
	{
		pointer[i] = data;
	}
}

template<typename T>
DynamicArray<T>::~DynamicArray()
{
	if (nullptr != pointer)
	{
		delete[] pointer;
		n = 0;
		pointer = nullptr;
	}
}