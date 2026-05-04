#include <iostream>
#include <string>
#include <limits>
#include "Graph.h"

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

using namespace std;

void displayMenu() {
    cout << "\n===== USM Campus Navigation =====\n";
    cout << "1. Add Building\n";
    cout << "2. Add Path\n";
    cout << "3. View All Buildings\n";
    cout << "4. View All Paths\n";
    cout << "5. Find Shortest Path\n";
    cout << "6. Update Path\n";
    cout << "7. Remove Path\n";
    cout << "8. Remove Building\n";
    cout << "9. Save Data\n";
    cout << "10. Load Data\n";
    cout << "11. View Location on Map\n";
    cout << "12. Exit\n";
    cout << "Enter choice: ";
}

int main() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleMode(hOut, &dwMode)) {
        dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, dwMode);
    }
#endif

    Graph campusGraph;
    int choice;
    string b1, b2;
    int dist;

    // Hard-coded default load logic (optional, user can also select 10 to load)
    cout << "Loading default dataset...\n";
    campusGraph.loadFromCSV("buildings.csv", "paths.csv");

    do {
        displayMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                cout << "Enter building name: ";
                getline(cin, b1);
                campusGraph.addVertex(b1);
                break;
            case 2:
                cout << "Enter first building: ";
                getline(cin, b1);
                cout << "Enter second building: ";
                getline(cin, b2);
                cout << "Enter distance: ";
                if (!(cin >> dist)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid distance.\n";
                } else {
                    campusGraph.addEdge(b1, b2, dist);
                }
                break;
            case 3:
                campusGraph.displayBuildings();
                break;
            case 4:
                campusGraph.displayPaths();
                break;
            case 5:
                cout << "Enter start building: ";
                getline(cin, b1);
                cout << "Enter end building: ";
                getline(cin, b2);
                {
                    pair<vector<string>, int> result = campusGraph.shortestPath(b1, b2);
                    if (result.second != -1) {
                        cout << "\nShortest Path from " << b1 << " to " << b2 << ":\n";
                        for (size_t i = 0; i < result.first.size(); ++i) {
                            cout << result.first[i];
                            if (i != result.first.size() - 1) cout << " -> ";
                        }
                        cout << "\nTotal Distance: " << result.second << "\n";
                        campusGraph.displayRoute(result.first);
                    } else {
                        cout << "No path found between " << b1 << " and " << b2 << ".\n";
                    }
                }
                break;
            case 6:
                cout << "Enter first building: ";
                getline(cin, b1);
                cout << "Enter second building: ";
                getline(cin, b2);
                cout << "Enter new distance: ";
                if (!(cin >> dist)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid distance.\n";
                } else {
                    campusGraph.updateEdge(b1, b2, dist);
                }
                break;
            case 7:
                cout << "Enter first building: ";
                getline(cin, b1);
                cout << "Enter second building: ";
                getline(cin, b2);
                campusGraph.removeEdge(b1, b2);
                break;
            case 8:
                cout << "Enter building name to remove: ";
                getline(cin, b1);
                campusGraph.removeVertex(b1);
                break;
            case 9:
                campusGraph.saveToCSV("buildings.csv", "paths.csv");
                break;
            case 10:
                campusGraph.loadFromCSV("buildings.csv", "paths.csv");
                break;
            case 11:
                cout << "Enter building name to view on map: ";
                getline(cin, b1);
                campusGraph.displayMap(b1);
                break;
            case 12:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 12);

    return 0;
}
