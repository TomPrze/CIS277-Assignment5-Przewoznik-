## Design

This program explores a campus map with breadth-first search (BFS) and depth-first search (DFS). It builds an adjacency list from walkway pairs. BFS returns the route with the fewest walkways, while recursive DFS returns the order in which buildings are first visited. Each walkway is two-way and counts as one step.

My initial implementation plan is:

- **Adjacency List:** Each walkway will be added to both connected vertices' neighbor lists because walkways are two-way.
- **BFS Queue:** BFS will use a FIFO queue containing individual vertex IDs. It will process vertices in the order they enter the queue.
- **Visited and Parent Records:** A vertex will be marked as visited and have its parent recorded when it is first discovered, before it is added to the queue. This prevents duplicate queue entries and allows the shortest route to be reconstructed.
- **Recursive DFS:** DFS will use a recursive helper function to explore unvisited neighbors. When a vertex has no unvisited neighbors, its function call will return to the parent call so the search can continue.

Predictions:
```sh
Vertex processed	Queue afterward
A	                B, C
B	                C, D
C	                D, E
D	                E
E	                F
F	                Empty
```
