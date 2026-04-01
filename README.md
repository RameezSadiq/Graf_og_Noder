This project implements a **graph data structure** in C++ in a safe and robust way.  
The program uses modern C++ practices and standard containers (`std::vector` and `std::list`) to manage nodes and edges.

- Create nodes with unique IDs  
- Add edges between nodes  
- Safely delete edges between nodes  
- Delete nodes (including all edges to/from the node)  
- Print the graph and all edges in a readable format  

- `main.cpp` → Entry point of the program and demonstration of usage  
- `Node` → Represents a node with an ID and a list of edges  
- `Kanter` → Represents an edge from one node to another  
- `Graph` → Manages nodes and edges, including safe deletion and updates  
