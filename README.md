## Student
Tomasz Przewoznik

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
All nine student tests passed.

| # | Test Input / Scenario | Expected Result | Actual Result | Status |
|---|---|---|---|---|
| 1 | Graph with duplicate, reversed, and unsorted edges, plus an isolated vertex | Correct undirected adjacency lists, sorted neighbors, no duplicates, and isolated vertex preserved | Matched expected graph | PASS |
| 2 | Graph with 0 vertices and no edges | Empty graph | Empty graph | PASS |
| 3 | BFS from vertex 0 to vertex 3 | `{0, 1, 3}` | `{0, 1, 3}` | PASS |
| 4 | BFS from vertex 0 to itself | `{0}` | `{0}` | PASS |
| 5 | BFS from vertex 0 to isolated vertex 4 | Empty vector | Empty vector | PASS |
| 6 | DFS starting at vertex 0 | `{0, 1, 3, 2}` | `{0, 1, 3, 2}` | PASS |
| 7 | DFS starting at vertex 0, checking isolated vertex 4 is excluded | Four reachable vertices | Four reachable vertices | PASS |
| 8 | DFS starting at isolated vertex 4 | `{4}` | `{4}` | PASS |
| 9 | BFS on a modified graph, from vertex 0 to vertex 3 | `{0, 1, 3}` | `{0, 1, 3}` | PASS |

**Student Test Summary:** 9 passed, 0 failed.

## Analysis Questions
### 1. 
BFS uses a FIFO queue, so when it process A, it discovers and then adds both B and C. From B, it then discovers D, placing it after the already discovered C. When C is processed, it discovers E and is set as its parent.
### 2.
The DFS call for C has no unvisited neighbors to explore, so it returns. It will then resume on E, checking its neighbors and discovering F.
### 3.
The time complexities for both BFS and DFS are both O(V + E). The auxiliary space bounds for both are O(V).

## AI Use
ChatGPT was used to help create the test code, how to better format the README.md, and for error fixing. It also taught me how to create a helper function for the DFS function. 
