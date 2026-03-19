#include "Graph.h"
#include "PriorityQueue.h"

void Graph::ex1()
{
	for (graphsize_t i = degree; i != GRAPHSIZE_MAX; i--)
	{
		for (graphsize_t j = 0; j < degree_sequence[i]; j++)
		{
			std::cout << i << ' ';
		}
	}

	std::cout << '\n';
}

void Graph::ex2()
{
	std::cout << number_of_components << '\n';
}

void Graph::ex3()
{
	std::cout << (bipartines ? 'T' : 'F') << '\n';
}

void Graph::ex4()
{
	std::cout << "?\n";
}

void Graph::ex5()
{
	std::cout << "?\n";
}

void Graph::ex6()
{
	printColor(color_vertices);
	printColor(color_lf);
	printColor(color_slf);
}

void Graph::ex7()
{
	DynamicArray<bool> visited(n + 1, false);
	std::cout << countC4(visited) << '\n';
}

void Graph::ex8()
{
	std::cout << noGraphComplementEdge() << '\n';
}

void Graph::intialise()
{
	helper = DynamicArray<bool>(n + 1, true);
	color_vertices = DynamicArray<graphsize_t>(n + 1, 0);
	color_lf = DynamicArray<graphsize_t>(n + 1, 0);
	color_slf = DynamicArray<graphsize_t>(n + 1, 0);

	family = DynamicArray<graphsize_t>(n + 1);
	bicolor = DynamicArray<Color>(n + 1, Color::EMPTY);

	for (graphsize_t i = 1; i <= n; ++i)
	{
		if (degree < graph[i].size())
		{
			degree = graph[i].size();
		}
	}

	degree_sequence = DynamicArray<graphsize_t>(degree + 1, 0);
}

void Graph::count()
{
	DynamicArray<bool> visited(n + 1, false);
	countDegreeSequence();
	for (graphsize_t i = 1; i <= n; ++i)
	{
		if (!visited[i])
		{
			++number_of_components;
			family[i] = number_of_components;
			bicolor[i] = Color::BLUE;
			DFS(i, visited);
		}
	}
	no_edges = noGraphEdge();

	ex6_1();
	ex6_2();
	ex6_3();
}

constexpr void Graph::countDegreeSequence()
{
	for (graphsize_t i = 1; i <= n; ++i)
	{
		graphsize_t degree = graph[i].size();
		if (this->degree < degree)
		{
			this->degree = degree;
		}
		degree_sequence[degree]++;
	}
}

void Graph::DFS(const graphsize_t& index, DynamicArray<bool>& visited)
{
	Stack<graphsize_t> stack;
	stack.push(index);
	while (!stack.empty())
	{
		graphsize_t v = stack.top();
		stack.pop();
		if (!visited[v])
		{
			visited[v] = true;
			for (graphsize_t i = 0; i < graph[v].size(); ++i)
			{
				graphsize_t w = graph[v][i];
				if (bicolor[v] == bicolor[w])
				{
					bipartines = false;
				}
				stack.push(w);
				bicolor[w] = bicolor[v] == Color::BLUE ? Color::RED : Color::BLUE;
				family[w] = family[v];
			}
		}
	}
}

constexpr graphsize_t Graph::colorOfNode(const DynamicArray<graphsize_t>& color, const NeighbourRow& current)
{
	graphsize_t answer = -1;

	for (graphsize_t i = 0; i < current.size(); ++i)
	{
		helper[color[current[i]]] = false;
	}

	for (graphsize_t i = 1; i <= n; ++i)
	{
		if (helper[i])
		{
			answer = i;
			break;
		}
	}

	for (graphsize_t i = 0; i < current.size(); ++i)
	{
		helper[color[current[i]]] = true;
	}

	return answer;
}

constexpr graphsize_t Graph::hueueOfNode(const DynamicArray<graphsize_t>& color, const NeighbourRow& current, const graphsize_t& col)
{
	for (graphsize_t i = 0; i < current.size(); ++i)
	{
		if (color[current[i]] == col)
		{
			return 0;
		}
	}

	return 1;
}

constexpr void Graph::ex6_1()
{
	for (graphsize_t i = 1; i <= n; ++i)
	{
		color_vertices[i] = colorOfNode(color_vertices, graph[i]);
	}
}

void Graph::ex6_2()
{
	PriorityQueue<graphsize_t> order(degree + 1);

	for (graphsize_t i = 1; i <= n; ++i)
	{
		order.push(i, graph[i].size());
	}

	while (!order.empty())
	{
		color_lf[order.front()] = colorOfNode(color_lf, graph[order.front()]);
		order.pop();
	}
}

void Graph::ex6_3()
{
	DynamicArray<PriorityQueue<graphsize_t>> order(degree + 1, PriorityQueue<graphsize_t>(degree + 1));
	DynamicArray<graphsize_t> hueue(n + 1, 0);
	graphsize_t colored = 0;
	graphsize_t iterrator = 0;

	for (graphsize_t i = 1; i <= n; ++i)
	{
		order[0].push(i, graph[i].size());
	}

	while (colored < n)
	{
		while (order[iterrator].empty() && iterrator > 0)
		{
			--iterrator;
		}

		graphsize_t current = order[iterrator].front();
		order[iterrator].pop();

		if (color_slf[current] == 0)
		{
			graphsize_t col = colorOfNode(color_slf, graph[current]);

			for (graphsize_t i = 0; i < graph[current].size(); ++i)
			{
				graphsize_t neighbor = graph[current][i];
				if (color_slf[neighbor] == 0)
				{
					hueue[neighbor] += hueueOfNode(color_slf, graph[neighbor], col);
					if (iterrator < hueue[neighbor])
					{
						iterrator = hueue[neighbor];
					}
					order[hueue[neighbor]].place(neighbor, graph[neighbor].size());
				}
			}

			color_slf[current] = col;
			++colored;
		}
	}
}

void Graph::printColor(const DynamicArray<graphsize_t>& color)
{
	for (graphsize_t i = 1; i <= n; ++i)
	{
		std::cout << color[i] << ' ';
	}
	std::cout << '\n';
}

constexpr graphsize_t Graph::havesamevertex(const graphsize_t& index1, const graphsize_t& index2, const graphsize_t& no, DynamicArray<bool>& visited)
{
	graphsize_t result = 0;

	const NeighbourRow& list1 = graph[index1];
	const NeighbourRow& list2 = graph[index2];

	for (graphsize_t i = 0; i < list1.size(); ++i)
	{
		if (no < list1[i])
		{
			visited[list1[i]] = true;
		}
	}

	visited[no] = false;

	for (graphsize_t j = 0; j < list2.size(); ++j)
	{
		if (visited[list2[j]])
		{
			result++;
		}
	}

	for (graphsize_t i = 0; i < list1.size(); ++i)
	{
		if (no < list1[i])
		{
			visited[list1[i]] = false;
		}
	}

	return result;
}

void Graph::abortion(const graphsize_t& index, DynamicArray<bool>& aborted)
{
	graphsize_t neighbours = 0;

	for (graphsize_t i = 0; i < graph[index].size(); i++)
	{
		if (!aborted[graph[index][i]])
		{
			neighbours++;
		}
	}

	if (neighbours < 2)
	{
		aborted[index] = true;
		for (graphsize_t i = 0; i < graph[index].size(); i++)
		{
			if (!aborted[graph[index][i]])
			{
				abortion(graph[index][i], aborted);
			}
		}
	}
}

uint64_t Graph::countC4(DynamicArray<bool>& visited)
{
	DynamicArray<bool> aborted(n + 1, false);

	for (graphsize_t i = 1; i <= n; i++)
	{
		if (!aborted[i])
		{
			abortion(i, aborted);
		}
	}

	uint64_t result = 0;

	for (graphsize_t i = 1; i <= n; ++i)
	{
		if (!aborted[i])
		{
			const NeighbourRow& row = graph[i];
			for (graphsize_t j = 0; j < row.size(); ++j)
			{
				if (!aborted[row[j]] && i < row[j])
				{
					for (graphsize_t k = j + 1; k < row.size(); ++k)
					{
						if (!aborted[row[k]] && i < row[k])
						{
							result += havesamevertex(row[j], row[k], i, visited);
						}
					}
				}
			}
		}
	}

	return result;
}

uint64_t Graph::noGraphEdge()
{
	uint64_t ct = 0;

	for (graphsize_t i = 1; i <= n; i++)
	{
		ct += graph[i].size();
	}

	return ct;
}

uint64_t Graph::noGraphComplementEdge()
{
	return (uint64_t(n) * (uint64_t(n) - 1) - no_edges) / 2;
}

bool Graph::isK5(const graphsize_t& v1, const graphsize_t& v2, const graphsize_t& v3, const graphsize_t& v4, const graphsize_t& v5)
{
	return areNeighbours(v1, v2, v3, v4, v5) && areNeighbours(v2, v1, v3, v4, v5) && areNeighbours(v3, v2, v1, v4, v5) && areNeighbours(v4, v2, v3, v1, v5) && areNeighbours(v5, v2, v3, v4, v1);
}

bool Graph::haveK5()
{
	DynamicArray<bool> is_ok(n + 1, false);

	for (graphsize_t i = 1; i <= n; i++)
	{
		is_ok[i] = 4 <= graph[i].size();
	}

	for (graphsize_t i = 1; i <= n; i++)
	{
		if (is_ok[i])
		{
			const NeighbourRow& row1 = graph[i];
			is_ok[i] = false;

			for (graphsize_t j = 0; j < row1.size(); j++)
			{
				if (is_ok[row1[j]])
				{
					const NeighbourRow& row2 = graph[row1[j]];
					is_ok[row1[j]] = false;

					for (graphsize_t k = 0; k < row2.size(); k++)
					{
						if (is_ok[row2[k]])
						{
							const NeighbourRow& row3 = graph[row2[k]];
							is_ok[row2[k]] = false;

							for (graphsize_t l = 0; l < row3.size(); l++)
							{
								if (is_ok[row3[l]])
								{
									const NeighbourRow& row4 = graph[row3[l]];
									is_ok[row3[l]] = false;

									for (graphsize_t m = 0; m < row4.size(); m++)
									{
										if (is_ok[row4[m]])
										{
											if (isK5(i, row1[j], row2[k], row3[l], row4[m]))
											{
												return true;
											}
										}
									}

									is_ok[row3[l]] = true;
								}
							}

							is_ok[row2[k]] = true;
						}
					}

					is_ok[row1[j]] = true;
				}
			}
		}
	}

	return false;
}

bool Graph::areNeighbours(const graphsize_t& vertex, const graphsize_t& v1, const graphsize_t& v2, const graphsize_t& v3, const graphsize_t& v4)
{
	graphsize_t ct = 0;
	const NeighbourRow& row = graph[vertex];

	for (graphsize_t i = 0; i < row.size(); i++)
	{
		const graphsize_t& neighbour = row[i];
		ct += neighbour == v1 || neighbour == v2 || neighbour == v3 || neighbour == v4;
	}

	return 4 == ct;
}

bool Graph::haveK33()
{
	for (graphsize_t i = 1; i <= n; ++i) {
		for (graphsize_t j = i + 1; j <= n; ++j) {
			for (graphsize_t k = j + 1; k <= n; ++k) {
				for (graphsize_t l = k + 1; l <= n; ++l) {
					for (graphsize_t m = l + 1; m <= n; ++m) {
						for (graphsize_t o = m + 1; o <= n; ++o) {
							if (isK33(i, j, k, l, m, o)) {
								return true;
							}
						}
					}
				}
			}
		}
	}
	return false;
}

bool Graph::isK33(const graphsize_t& v1, const graphsize_t& v2, const graphsize_t& v3, const graphsize_t& v4, const graphsize_t& v5, const graphsize_t& v6)
{
	return areNeighbours(v1, v4, v5, v6) && areNeighbours(v2, v4, v5, v6) && areNeighbours(v3, v4, v5, v6) &&
		areNeighbours(v4, v1, v2, v3) && areNeighbours(v5, v1, v2, v3) && areNeighbours(v6, v1, v2, v3);
}

bool Graph::areNeighbours(const graphsize_t& vertex, const graphsize_t& v1, const graphsize_t& v2, const graphsize_t& v3)
{
	graphsize_t ct = 0;
	const NeighbourRow& row = graph[vertex];
	for (graphsize_t i = 0; i < row.size(); i++) {
		const graphsize_t& neighbour = row[i];
		ct += (neighbour == v1 || neighbour == v2 || neighbour == v3);
	}
	return 3 == ct;
}
