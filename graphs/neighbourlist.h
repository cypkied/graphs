#pragma once
#include <istream>

template<typename graphsize_t>
class DynamicArray;

template<typename graphsize_t>
class NeighbourList : public DynamicArray<graphsize_t>
{
public:
	constexpr NeighbourList() = default;
	constexpr NeighbourList(const size_t& n) : DynamicArray<graphsize_t>(n) {}

	constexpr graphsize_t& at(const size_t& index);
	constexpr graphsize_t& at(const size_t& index) const;

	constexpr graphsize_t& operator[](const size_t& index);
	constexpr graphsize_t& operator[](const size_t& index) const;

	~NeighbourList() = default;
};

template<typename graphsize_t>
constexpr graphsize_t& NeighbourList<graphsize_t>::at(const size_t& index)
{
	return DynamicArray<graphsize_t>::at(index - 1);
}

template<typename graphsize_t>
constexpr graphsize_t& NeighbourList<graphsize_t>::at(const size_t& index) const
{
	return DynamicArray<graphsize_t>::at(index - 1);
}

template<typename graphsize_t>
constexpr graphsize_t& NeighbourList<graphsize_t>::operator[](const size_t& index)
{
	return DynamicArray<graphsize_t>::operator[](index - 1);
}
template<typename graphsize_t>
constexpr graphsize_t& NeighbourList<graphsize_t>::operator[](const size_t& index) const
{
	return DynamicArray<graphsize_t>::operator[](index - 1);
}