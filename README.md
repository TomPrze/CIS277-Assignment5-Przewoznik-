## Design

This program explores a campus map with breadth-first search (BFS) and depth-first search (DFS). It builds an adjacency list from walkway pairs. BFS returns the route with the fewest walkways, while recursive DFS returns the order in which buildings are first visited. Each walkway is two-way and counts as one step.

My initial implementation plan is:

- **Adjacency List:** Each walkway will be added to both connected vertices' neighbor lists because walkways are two-way.
- **BFS Queue:** BFS will use a FIFO queue containing individual vertex IDs. It will process vertices in the order they enter the queue.
- **Visited and Parent Records:** A vertex will be marked as visited and have its parent recorded when it is first discovered, before it is added to the queue. This prevents duplicate queue entries and allows the shortest route to be reconstructed.
- **Recursive DFS:** DFS will use a recursive helper function to explore unvisited neighbors. When a vertex has no unvisited neighbors, its function call will return to the parent call so the search can continue.

## Predictions:

Neighbors
```
Vertex            Neighbors
A	            B, C
B	            A, D
C	            A, E
D	            B, E
E	            C, D, F
F	            E
```

BFS Queue
```
Vertex processed	Queue afterward
A	                B, C
B	                C, D
C	                D, E
D	                E
E	                F
F	                Empty
```

BFS Shortest Path
```
A -> C -> E -> F
```
3 Walkways


DFS Order
```
A → B → D → E → C → F
```

DFS Recursion

The first call to finish will be DFS(C), because both of its neighbors, A and E, will have already been visited by the time it is called. DFS(E) will then resume and continue to its neighbors.


Campus Graph
```
      A
     / \
    B   C
    |   |
    D - E
        |
        F  
```

## How to Compile
To compile main:
```sh
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
```
To compile the tests:
```sh
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests
```

## How to Run
To run main:
```sh
./campus_search
```
To run the tests:
```sh
./student_tests
```


## Tests and Results


## Analysis Questions


## AI Use
