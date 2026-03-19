#pragma once
#include <iostream>

#include "DynamicArray.h"
#include "NeighbourList.h"
#include "Color.h"
#include "Queue.h"
#include "Stack.h"

using graphsize_t = uint32_t;
constexpr graphsize_t GRAPHSIZE_MAX = UINT32_MAX;

using NeighbourRow = DynamicArray<graphsize_t>;

class Graph
{
private:
	DynamicArray<bool> helper;
	DynamicArray<graphsize_t> color_vertices;
	DynamicArray<graphsize_t> color_lf;
	DynamicArray<graphsize_t> color_slf;

	NeighbourList<NeighbourRow> graph;
	DynamicArray<graphsize_t> family;
	graphsize_t families = 0;
	DynamicArray<graphsize_t> degree_sequence;
	graphsize_t number_of_components = 0;
	graphsize_t degree = 0;
	const size_t& n = graph.size();
	bool bipartines = true;
	DynamicArray<Color> bicolor;
	uint64_t no_edges = 0;
protected:
	friend std::istream& operator>>(std::istream& in, Graph& graph)
	{
		in >> graph.graph;
		return in;
	}
public:
	constexpr Graph() = default;

	//the degree sequence;
	void ex1();
	//the number of components;
	void ex2();
	//bipartiteness;
	void ex3();
	//the eccentricity of vertices(within the components)
	void ex4();
	//planarity;
	void ex5();
	//vertices colours(consecutive natural numbers from 1) obtained using algorithms:
	void ex6();
	//the number of different C4 subgraphs
	void ex7();
	//the number of the graph complement's edges
	void ex8();

	void intialise();

	void count();

	constexpr void countDegreeSequence();

	void DFS(const graphsize_t& index, DynamicArray<bool>& visited);

	constexpr graphsize_t colorOfNode(const DynamicArray<graphsize_t>& color, const NeighbourRow& current);
	constexpr graphsize_t hueueOfNode(const DynamicArray<graphsize_t>& color, const NeighbourRow& current, const graphsize_t& col);

	constexpr void ex6_1();

	void ex6_2();

	void ex6_3();

	void printColor(const DynamicArray<graphsize_t>& color);

	constexpr graphsize_t havesamevertex(const graphsize_t& index1, const graphsize_t& index2, const graphsize_t& no, DynamicArray<bool>& visited);

	void abortion(const graphsize_t& index, DynamicArray<bool>& aborted);

	uint64_t countC4(DynamicArray<bool>& visited);

	uint64_t noGraphEdge();

	uint64_t noGraphComplementEdge();

	bool haveK5();
	bool isK5(const graphsize_t& v1, const graphsize_t& v2, const graphsize_t& v3, const graphsize_t& v4, const graphsize_t& v5);
	bool areNeighbours(const graphsize_t& vertex, const graphsize_t& v1, const graphsize_t& v2, const graphsize_t& v3, const graphsize_t& v4);

	bool haveK33();
	bool isK33(const graphsize_t& v1, const graphsize_t& v2, const graphsize_t& v3, const graphsize_t& v4, const graphsize_t& v5, const graphsize_t& v6);
	bool areNeighbours(const graphsize_t& vertex, const graphsize_t& v1, const graphsize_t& v2, const graphsize_t& v3);
	~Graph() = default;
};