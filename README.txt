Smart Campus Navigation and Facility Analytics System - Emma Stanaway, Gabriela Magana, Zeynep Cansu
====================================================================

1. PROJECT DESCRIPTION
-------------------------------------------------------------------------------------------------------------------
The Smart Campus Navigation and Facility Analytics System is a C++ program that loads campus data from text files and lets a user locate facilities, explore building connections, find routes, browse a department hierarchy, and view summary reports.

The system uses several data structures to organize and retrieve information. These include:
A custom hash table for facility lookup by ID.
An undirected graph for campus buildings and walkways, including Breadth-First Search (BFS).
A general tree for the academic department hierarchy.

The program loads information from the provided input files, validates the data, and allows users to access the system’s features through a menu.


2. FEATURES
-------------------------------------------------------------------------------------------------------------------
View all facilities
Search facilities by ID using a custom hash table
View the campus graph
Display graph counts and degrees
Find reachable buildings using Breadth-First Search (BFS)
Add and search departments
Display the department hierarchy
Perform preorder traversal
Perform level-order traversal
Display department statistics, including total departments, leaf departments, and tree height


3. MAIN CLASSES AND MODULES
-------------------------------------------------------------------------------------------------------------------
Facility: Stores information about a campus facility, such as its ID, name, category, and building.
FacilityHashTable: Stores facility records in a custom hash table and can perform searching by facility ID.
FacilityManager: Loads facility data from a file (data or testdata) and handles facility related searches and reports.
CampusGraph: Represents campus buildings and their connections using an adjacency list. It can do graph operations such as BFS, shortest path, and connectivity checking.
DepartmentTree: Represents the academic department hierarchy using a general tree. It supports department insertion, case-insensitive searching, hierarchy display, preorder, postorder, and level-order traversals. It also calculates department statistics and validates department records during file loading and insertion.
main.cpp: Loads the data files, creates the main objects, and provides the menu for interacting with the campus system.


4. DATA STRUCTURES
-------------------------------------------------------------------------------------------------------------------
Hash Table and Hash Function:

The FacilityHashtable class uses a custom hash table. The hash function extracts the numeric portion of the facility ID and calculates the bucket index using the formula:

      Bucket Index = numeric ID % capacity

The capacity is initially 15.

The IDs are normalized to uppercase using toupper() before insertion and searching. The program rejects duplicate IDs and keeps the first accepted record.

Collision Handling:

The hash table uses separate chaining to handle collisions. Each bucket points to a linked list of nodes. This allows multiple facilities to be in the same bucket.

There is a collision counter, which increases every time a facility is inserted into a non-empty bucket. Facility records are stored separately in a vector to keep their original insertion order.

========================================

Graph Representation:

- The CampusGraph class uses an undirected graph to represent campus buildings and map out their walkways.
- Each node holds a building name string and a vector of neighbor names.
- Used adjacency list for memory savings and to preserve neighbor order.
- Connections are undirected and update both building neighbor lists simultaneously.
- File loading functions reject edge cases.

========================================

Department Tree
Tree structure: Uses a general tree to organize the university's academic departments.

Each node contains:
- The department's name.
- A pointer to its parent department.
- A vector containing pointers to its child departments.

Tree Operations:
- Departments are searched recursively using case-insensitive name comparisons.
- Duplicate department names and invalid parent references are rejected.
- The hierarchy is displayed using four spaces of indentation per depth level.
- Preorder traversal visits the parent before its children.
- Postorder traversal visits the children before their parent.
- Level-order traversal uses a queue to visit departments level by level.
- Department statistics include the total number of departments, the number of leaf departments, and the tree height measured in edges.
- Dynamically allocated department nodes are released recursively when the tree is destroyed.


5. INPUT DATA FILES
-------------------------------------------------------------------------------------------------------------------
buildings.txt: Contains campus building records
connections.txt: Contains the connections between buildings
departments.txt: Contains department records
facilities.txt: Contains facility records

The original input files are located in the data/ directory. Separate test input files are located in the testdata/ directory.


6. DIRECTORY LAYOUT
-------------------------------------------------------------------------------------------------------------------

Project 2/
|
|——include/ Header files
|	|--CampusGraph.h
|	|--DepartmentTree.h
|	|--Facility.h
|	|--FacilityHashTable.h
|	|--FacilityManager.h
|——src/ Implementation files, including main.cpp
|	|--CampusGraph.cpp
|	|--DepartmentTree.cpp
|	|--Facility.cpp
|	|--FacilityHashTable.cpp
|	|--FacilityManager.cpp
|	|--main.cpp
|——data/ The four starter input files (unchanged)
|	|--buildings.txt
|	|--connections.txt
|	|--departments.txt
|	|--facilities.txt
|——testdata/ Your own test files (the file names are the same but the data in them are different)
|	|--buildings.txt
|	|--connections.txt
|	|--departments.txt
|	|--facilities.txt
|——README.txt
|——CONTRIBUTIONS.txt
|——design_document.txt
|——test_results.txt
|——.gitignore


7. BUILD INSTRUCTIONS
-------------------------------------------------------------------------------------------------------------------
In a Linux terminal, type “ g++ -Iinclude src/*.cpp -o project2 ” to compile the project and create an executable.
In CLion IDE, ensure CMakeLists.txt from the repository is present and use the GUI (or Ctrl+F9) to build the project.


8. RUN INSTRUCTIONS
-------------------------------------------------------------------------------------------------------------------
In a Linux terminal, type “ ./project2 “ to run the executable created by the g++ compiler.
Note: if using a data directory named something other than ‘data’, type “./project2 testdata” where ‘testdata’ is the name of the directory.
In CLion IDE, ensure CMakeLists.txt from the repository is present and use the GUI (or Shift+F10) to run the project.



