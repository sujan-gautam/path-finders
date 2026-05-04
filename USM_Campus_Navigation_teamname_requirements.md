# Project Requirements Document
**Project Name:** USM Campus Navigation System
**Team Name:** [Insert Team Name Here]
**Course:** CSC 307 Data Structures and Algorithm Analysis
**Semester:** Spring 2026

## 1. Overview
The **USM Campus Navigation System** addresses the need for students, faculty, and campus visitors to efficiently find the shortest walking paths between buildings on the University of Southern Mississippi's Hattiesburg campus. Currently, finding optimal routes can be difficult for newcomers. This software product solves this problem by providing a user-friendly console application that models the campus layout. Users can dynamically add buildings, establish paths with respective distances, and query the system to generate step-by-step navigation instructions between any two locations on campus.

## 2. Project Technical Requirements

### 2.1 Primary Data Structure
The primary data structure for this project is a **non-linear Undirected, Weighted Graph**. 

*   **Implementation:** The graph is implemented using an adjacency list (`std::unordered_map<std::string, std::vector<std::pair<std::string, int>>>`). Vertices represent campus buildings, and edges represent the walkable paths between them, with the weights signifying the distance in feet.
*   **Algorithms Supported:** 
    *   **Adding:** Adding new vertices (buildings) and edges (paths) directly to the adjacency list.
    *   **Modifying:** Updating the weights (distances) of existing edges.
    *   **Removing:** Iteratively removing edges associated with a specific vertex before removing the vertex itself to maintain graph integrity.
    *   **Organizing/Querying:** Utilizing **Dijkstra's Algorithm** (via a priority queue/min-heap) to efficiently traverse the graph and calculate the shortest path and minimum total distance between a given source and destination node.

### 2.2 User Interface
The application utilizes a **Command-Line Interface (CLI)** to take user input. The application is highly user-responsive; it rests in a menu loop and only executes operations (such as finding a path, managing buildings, or showing the map) when the user initiates a command by typing the corresponding menu number. Additionally, it features a visually appealing ASCII map and directional UI (leveraging ANSI escape codes for coloring) to present navigation results clearly.

### 2.3 Persistent Storage
The program uses **CSV (Comma-Separated Values) Files** for persistent data storage. 
*   **mechanism:** The application manages two separate files: `buildings.csv` (storing the list of vertices) and `paths.csv` (storing edge data in `Source,Destination,Distance` format). 
*   This ensures that any modifications made to the campus layout during runtime can be saved to the disk and reloaded upon subsequent launches of the application without data loss.

### 2.4 Programming Language
The entire back-end logic, data structures, and user interface are written exclusively in **C++** (C++11 standard).

## 3. Application Commands

The C++ console application supports the following operations to interact with the underlying graph data structure:

### 3.1 Adding Data
*   **Add Building (Option 1):** Inserts a new vertex/building into the graph.
*   **Add Path (Option 2):** Prompts the user for two building names and a distance, then inserts an undirected edge between them into the graph.

### 3.2 Reading Data
*   **View All Buildings (Option 3):** Iterates through the graph's vertices and prints all available buildings.
*   **View All Paths (Option 4):** Iterates through the graph's edges and prints all connected buildings and their distances.
*   **Find Shortest Path (Option 5):** Prompts the user for a start and end building. It runs Dijkstra's Algorithm on the graph structure and returns the optimal route, total distance, and a step-by-step directional UI.
*   **View Location on Map (Option 11):** Prompts for a building name and visualizes its location on a hardcoded ASCII campus map.

### 3.3 Manipulating Data
*   **Update Path (Option 6):** Prompts the user for two connected buildings and a new distance. It looks up the existing edge in the adjacency list and updates its weight.

### 3.4 Removing Data
*   **Remove Path (Option 7):** Removes a specific edge (path) between two specified buildings from the graph.
*   **Remove Building (Option 8):** Deletes a vertex from the graph and automatically cleans up/removes all incident edges connected to that building.

### 3.5 Storage Commands
*   **Save Data (Option 9):** Serializes the current state of the graph's adjacency list and writes the data to `buildings.csv` and `paths.csv`.
*   **Load Data (Option 10):** Reads `buildings.csv` and `paths.csv`, parses the data, and populates the graph data structure in memory. *(Note: The program also automatically loads the default dataset upon startup).*

### 3.6 Application Exit
*   **Exit (Option 12):** Terminates the menu loop and safely exits the application.

## 4. Member Contributions
*(Provide a breakdown of what each team member contributed to the requirements phase and project planning as per the template).*

*   **Sagun Ghimire:** Determined the Graph data structure approach, mapped out the UI commands, and wrote the Overview section.
*   **Saimon Thapa:** Defined the persistent storage mechanism, outlined the technical requirements for Dijkstra's algorithm, and drafted the Application Commands section.
*   **Sujan Gautam:** Formatted the final requirements document, reviewed all constraints, and standardized the terminology.
