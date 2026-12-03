#include "GraphSearch.h"
#include <algorithm>
#include <queue>

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges)
{
	Graph graph(vertexCount);
	
	for(const Edge& edge : edges)
	{
	    graph[edge.first].push_back(edge.second);
		graph[edge.second].push_back(edge.first);
	}
	
	for(std::size_t i = 0; i < vertexCount; i++)
	{
	    std::sort(graph[i].begin(), graph[i].end());
	
	    auto newEnd = std::unique(graph[i].begin(), graph[i].end());
	    graph[i].erase(newEnd, graph[i].end());
	}
	
	return graph;
}

std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal)
{
	std::queue<Vertex> pending;
    std::vector<bool> seen(graph.size(), false);
    std::vector<Vertex> parent(graph.size(), graph.size());
    parent[start] = start;
    
    seen[start] = true;
	pending.push(start);
	
	while (!pending.empty())
	{
		const Vertex current = pending.front();
		pending.pop();
		
		if (current == goal)
		{
    		std::vector<Vertex> path;
    		Vertex step = goal;
    		
    		while (step != start)
			{
				path.push_back(step);
				step = parent[step];
			}
			
			path.push_back(start);
			std::reverse(path.begin(), path.end());
			
			return path;
		}
		
		for (Vertex next : graph[current])
		{
			if (seen[next])
    			continue;
    		
    		seen[next] = true;
			parent[next] = current;
			pending.push(next);
		}
	}
	
	return {};
}

void dfsHelper(const Graph& graph, Vertex current, std::vector<bool>& seen, std::vector<Vertex>& order)
{
	seen[current] = true;
	order.push_back(current);
	
	for (Vertex next : graph[current])
	{
		if (!seen[next])
		{
			dfsHelper(graph, next, seen, order);
		}
	}
}

std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start)
{
	std::vector<bool> seen(graph.size(), false);
	std::vector<Vertex> order;
	
	dfsHelper(graph, start, seen, order);
	
	return order;
}