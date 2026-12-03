#include "GraphSearch.h"
#include <iostream>
#include <string>
#include <vector>

void check(bool condition, const std::string& testName)
{
    std::cout << (condition ? "PASS: " : "FAIL: ")
              << testName << '\n';
}

int main()
{
    // Test 1: Build an undirected graph.
    const std::vector<Edge> edges = {
        {0, 2},
        {0, 1},
        {1, 3},
        {2, 3},
        {0, 1}, // Duplicate edge
        {3, 2}  // Reversed duplicate edge
    };

    const Graph graph = buildGraph(5, edges);

    const Graph expectedGraph = {
        {1, 2},    // Vertex 0
        {0, 3},    // Vertex 1
        {0, 3},    // Vertex 2
        {1, 2},    // Vertex 3
        {}         // Vertex 4 (isolated)
    };

    check(graph == expectedGraph,
          "Graph construction, sorting, duplicates, and isolated vertex");

    // Test 2: Build an empty graph.
    const Graph emptyGraph = buildGraph(0, {});
    check(emptyGraph.empty(), "Empty graph construction");

    // Test 3: BFS finds a shortest path.
    const std::vector<Vertex> bfsPath =
        shortestPathBFS(graph, 0, 3);

    const std::vector<Vertex> expectedBFS = {0, 1, 3};

    check(bfsPath == expectedBFS,
          "BFS finds shortest path");

    // Test 4: BFS when start and goal are the same.
    const std::vector<Vertex> sameVertexPath =
        shortestPathBFS(graph, 0, 0);

    check(sameVertexPath == std::vector<Vertex>{0},
          "BFS when start equals goal");

    // Test 5: BFS when the goal is unreachable.
    const std::vector<Vertex> unreachablePath =
        shortestPathBFS(graph, 0, 4);

    check(unreachablePath.empty(),
          "BFS when goal is unreachable");

    // Test 6: DFS visits neighbors in ascending order.
    const std::vector<Vertex> dfsOrder =
        depthFirstOrder(graph, 0);

    const std::vector<Vertex> expectedDFS = {0, 1, 3, 2};

    check(dfsOrder == expectedDFS,
          "DFS traversal order");

    // Test 7: DFS excludes unreachable vertices.
    check(dfsOrder.size() == 4,
          "DFS excludes isolated vertex");

    // Test 8: DFS starting at an isolated vertex.
    const std::vector<Vertex> isolatedDFS =
        depthFirstOrder(graph, 4);

    check(isolatedDFS == std::vector<Vertex>{4},
          "DFS starting at isolated vertex");

    // Test 9: BFS on a modified graph.
    const std::vector<Edge> modifiedEdges = {
        {0, 1},
        {1, 3},
        {2, 3}
    };

    const Graph modifiedGraph = buildGraph(5, modifiedEdges);

    const std::vector<Vertex> modifiedPath =
        shortestPathBFS(modifiedGraph, 0, 3);

    const std::vector<Vertex> expectedModifiedPath = {0, 1, 3};

    check(modifiedPath == expectedModifiedPath,
          "BFS with modified graph");

    std::cout << "\nStudent tests completed.\n";

    return 0;
}
