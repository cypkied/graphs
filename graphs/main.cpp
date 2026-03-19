#include <iostream>
#include "Graph.h"
#include "PriorityQueue.h"

int main()
{
    size_t n = 0;
    std::cin >> n;

    for (size_t i = 0; i < n; i++)
    {
        Graph graph;
        std::cin >> graph;
        graph.intialise();
        graph.count();
        graph.ex1();
        graph.ex2();
        graph.ex3();
        graph.ex4();
        graph.ex5();
        graph.ex6();
        std::cout << "?\n";//graph.ex7();
        graph.ex8();
    }
    
    return 0;
}