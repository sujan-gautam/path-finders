#include "Graph.h"
#include <queue>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <climits>

void Graph::addVertex(string building) {
    if (adjList.find(building) != adjList.end()) {
        cout << "Building already exists.\n";
        return;
    }
    adjList[building] = vector<pair<string, int>>();
    cout << "Added building: " << building << "\n";
}

void Graph::removeVertex(string building) {
    if (adjList.find(building) == adjList.end()) {
        cout << "Building does not exist.\n";
        return;
    }
    // Remove all edges connected to this building
    for (auto& edge : adjList[building]) {
        string neighbor = edge.first;
        auto& neighborEdges = adjList[neighbor];
        neighborEdges.erase(remove_if(neighborEdges.begin(), neighborEdges.end(),
            [&](const pair<string, int>& p) { return p.first == building; }), neighborEdges.end());
    }
    adjList.erase(building);
    cout << "Removed building: " << building << "\n";
}

void Graph::addEdge(string b1, string b2, int distance) {
    if (adjList.find(b1) == adjList.end() || adjList.find(b2) == adjList.end()) {
        cout << "One or both buildings do not exist.\n";
        return;
    }
    // Check if edge already exists
    for (const auto& edge : adjList[b1]) {
        if (edge.first == b2) {
            cout << "Path already exists. Use update path instead.\n";
            return;
        }
    }
    adjList[b1].push_back({b2, distance});
    adjList[b2].push_back({b1, distance});
    cout << "Added path between " << b1 << " and " << b2 << " with distance " << distance << "\n";
}

void Graph::removeEdge(string b1, string b2) {
    if (adjList.find(b1) == adjList.end() || adjList.find(b2) == adjList.end()) {
        cout << "One or both buildings do not exist.\n";
        return;
    }
    
    auto& edges1 = adjList[b1];
    auto it1 = remove_if(edges1.begin(), edges1.end(), [&](const pair<string, int>& p) { return p.first == b2; });
    bool found = (it1 != edges1.end());
    edges1.erase(it1, edges1.end());

    auto& edges2 = adjList[b2];
    edges2.erase(remove_if(edges2.begin(), edges2.end(), [&](const pair<string, int>& p) { return p.first == b1; }), edges2.end());

    if (found) {
        cout << "Removed path between " << b1 << " and " << b2 << "\n";
    } else {
        cout << "Path does not exist.\n";
    }
}

void Graph::updateEdge(string b1, string b2, int newDist) {
    if (adjList.find(b1) == adjList.end() || adjList.find(b2) == adjList.end()) {
        cout << "One or both buildings do not exist.\n";
        return;
    }
    bool found = false;
    for (auto& edge : adjList[b1]) {
        if (edge.first == b2) {
            edge.second = newDist;
            found = true;
            break;
        }
    }
    for (auto& edge : adjList[b2]) {
        if (edge.first == b1) {
            edge.second = newDist;
            break;
        }
    }
    if (found) {
        cout << "Updated path between " << b1 << " and " << b2 << " to " << newDist << "\n";
    } else {
        cout << "Path does not exist.\n";
    }
}

void Graph::displayBuildings() {
    cout << "\n--- Campus Buildings ---\n";
    if (adjList.empty()) {
        cout << "(No buildings available)\n";
    }
    for (const auto& pair : adjList) {
        cout << "- " << pair.first << "\n";
    }
    cout << "------------------------\n";
}

void Graph::displayPaths() {
    cout << "\n--- Campus Paths ---\n";
    bool hasPaths = false;
    for (const auto& pair : adjList) {
        string b1 = pair.first;
        for (const auto& edge : pair.second) {
            string b2 = edge.first;
            if (b1 < b2) { // To avoid displaying undirected edge twice
                cout << b1 << " <---> " << b2 << " (" << edge.second << ")\n";
                hasPaths = true;
            }
        }
    }
    if (!hasPaths) {
        cout << "(No paths available)\n";
    }
    cout << "--------------------\n";
}

pair<vector<string>, int> Graph::shortestPath(string start, string end) {
    if (adjList.find(start) == adjList.end() || adjList.find(end) == adjList.end()) {
        cout << "Start or end building does not exist.\n";
        return {{}, -1};
    }

    unordered_map<string, int> distances;
    unordered_map<string, string> previous;
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;

    for (const auto& pair : adjList) {
        distances[pair.first] = INT_MAX;
    }
    distances[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int currentDist = pq.top().first;
        string currentBuilding = pq.top().second;
        pq.pop();

        if (currentBuilding == end) break; // Optimization: stop when target is reached
        
        if (currentDist > distances[currentBuilding]) continue;

        for (const auto& edge : adjList[currentBuilding]) {
            string neighbor = edge.first;
            int weight = edge.second;
            int newDist = currentDist + weight;

            if (newDist < distances[neighbor]) {
                distances[neighbor] = newDist;
                previous[neighbor] = currentBuilding;
                pq.push({newDist, neighbor});
            }
        }
    }

    if (distances[end] == INT_MAX) {
        return {{}, -1};
    }

    vector<string> path;
    string current = end;
    while (current != start) {
        path.push_back(current);
        current = previous[current];
    }
    path.push_back(start);
    reverse(path.begin(), path.end());

    return {path, distances[end]};
}

void Graph::saveToCSV(string buildingFile, string pathFile) {
    ofstream bFile(buildingFile);
    if (bFile.is_open()) {
        bFile << "BuildingName\n";
        for (const auto& pair : adjList) {
            bFile << pair.first << "\n";
        }
        bFile.close();
        cout << "Buildings saved to " << buildingFile << "\n";
    } else {
        cout << "Could not open " << buildingFile << " for writing.\n";
    }

    ofstream pFile(pathFile);
    if (pFile.is_open()) {
        pFile << "Source,Destination,Distance\n";
        for (const auto& pair : adjList) {
            string b1 = pair.first;
            for (const auto& edge : pair.second) {
                string b2 = edge.first;
                if (b1 < b2) {
                    pFile << b1 << "," << b2 << "," << edge.second << "\n";
                }
            }
        }
        pFile.close();
        cout << "Paths saved to " << pathFile << "\n";
    } else {
        cout << "Could not open " << pathFile << " for writing.\n";
    }
}

void Graph::loadFromCSV(string buildingFile, string pathFile) {
    ifstream bFile(buildingFile);
    string line;
    int bCount = 0;
    if (bFile.is_open()) {
        getline(bFile, line); // Skip header
        while (getline(bFile, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) {
                if (adjList.find(line) == adjList.end()) {
                    adjList[line] = vector<pair<string, int>>();
                    bCount++;
                }
            }
        }
        bFile.close();
        cout << "Loaded " << bCount << " buildings from " << buildingFile << "\n";
    } else {
        cout << "Could not open " << buildingFile << " for reading.\n";
    }

    ifstream pFile(pathFile);
    int pCount = 0;
    if (pFile.is_open()) {
        getline(pFile, line); // Skip header
        while (getline(pFile, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            
            stringstream ss(line);
            string b1, b2, distStr;
            if (getline(ss, b1, ',') && getline(ss, b2, ',') && getline(ss, distStr)) {
                if (!distStr.empty() && distStr.back() == '\r') distStr.pop_back();
                try {
                    int dist = stoi(distStr);
                    // Add edge silently if buildings exist
                    if (adjList.find(b1) != adjList.end() && adjList.find(b2) != adjList.end()) {
                        bool exists = false;
                        for(auto& edge : adjList[b1]) {
                            if(edge.first == b2) {
                                exists = true;
                                break;
                            }
                        }
                        if(!exists) {
                            adjList[b1].push_back({b2, dist});
                            adjList[b2].push_back({b1, dist});
                            pCount++;
                        }
                    } else {
                        cout << "Skipping path: One or both buildings do not exist (" << b1 << ", " << b2 << ")\n";
                    }
                } catch (...) {
                    cout << "Invalid distance in line: " << line << "\n";
                }
            }
        }
        pFile.close();
        cout << "Loaded " << pCount << " paths from " << pathFile << "\n";
    } else {
        cout << "Could not open " << pathFile << " for reading.\n";
    }
}

void Graph::displayMap(string highlightBuilding) {
    auto m = [&](string b) {
        if (b == highlightBuilding) {
             return "\033[1;32m[-> " + b + " <-]\033[0m";
        }
        return "    " + b + "    ";
    };

    cout << "\n================================================================================\n";
    cout << "|                                USM Campus Map                                |\n";
    cout << "================================================================================\n";
    cout << "|                                                                              |\n";
    cout << "| " << m("Athletic Center") << "                         " << m("M.M. Roberts Stadium") << " |\n";
    cout << "|                                               |                                |\n";
    cout << "| " << m("Johnson Science Tower") << "                   " << m("International Center") << " |\n";
    cout << "|                                               |                                |\n";
    cout << "| " << m("Lake Byron") << "                                                          |\n";
    cout << "|                                               |                                |\n";
    cout << "|                          " << m("Bond Hall") << "                                   |\n";
    cout << "|                                               |                  |           |\n";
    cout << "| " << m("All-American Rose Garden") << "              |                  |           |\n";
    cout << "|                                               |                  |           |\n";
    cout << "|                          " << m("College Hall") << "                                |\n";
    cout << "|                                                                  |           |\n";
    cout << "| " << m("Hattiesburg Hall") << "               " << m("Lucas Administration Building") << " |\n";
    cout << "|                                                                              |\n";
    cout << "================================================================================\n";
}

void Graph::displayRoute(const vector<string>& path) {
    if (path.empty()) return;

    cout << "\n=======================================================\n";
    cout << "                  DIRECTIONAL ROUTE                    \n";
    cout << "=======================================================\n\n";

    for (size_t i = 0; i < path.size(); ++i) {
        if (i == 0) {
            cout << "  \033[1;32m[START]\033[0m       ::: " << path[i] << "\n";
        } else if (i == path.size() - 1) {
            cout << "  \033[1;31m[DESTINATION]\033[0m ::: " << path[i] << "\n";
        } else {
            cout << "  \033[1;33m[WAYPOINT]\033[0m    ::: " << path[i] << "\n";
        }

        if (i < path.size() - 1) {
            int dist = 0;
            for (const auto& edge : adjList[path[i]]) {
                if (edge.first == path[i+1]) {
                    dist = edge.second;
                    break;
                }
            }
            cout << "                 |\n";
            cout << "                 |-- Walk " << dist << " ft\n";
            cout << "                 v\n";
        }
    }
    cout << "\n=======================================================\n";
}
