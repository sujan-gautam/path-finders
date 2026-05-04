#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <utility>

using namespace std;

class Graph {
private:
    unordered_map<string, vector<pair<string, int>>> adjList;

public:
    void addVertex(string building);
    void removeVertex(string building);
    void addEdge(string b1, string b2, int distance);
    void removeEdge(string b1, string b2);
    void updateEdge(string b1, string b2, int newDist);
    void displayBuildings();
    void displayPaths();
    void displayMap(string highlightBuilding = "");
    void displayRoute(const vector<string>& path);
    pair<vector<string>, int> shortestPath(string start, string end); // Dijkstra
    void saveToCSV(string buildingFile, string pathFile);
    void loadFromCSV(string buildingFile, string pathFile);
};

#endif
