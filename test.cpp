
#include "graph.hpp"
#include "graph.cpp"
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void printMaze(const vector<vector<char>>& maze) {
    if (maze.empty()) {
        cout << "Empty maze!" << endl;
        return;
    }
    
    int rows = maze.size();
    int cols = maze[0].size();
    
    // Print column numbers
    cout << "   "; // Space for row numbers
    for (int j = 0; j < cols; j++) {
        printf("%2d ", j); // Right-aligned column numbers
    }
    cout << endl;
    
    // Print separator line
    cout << "   ";
    for (int j = 0; j < cols; j++) {
        cout << "---";
    }
    cout << endl;
    
    // Print maze with row numbers
    for (int i = 0; i < rows; i++) {
        printf("%2d|", i); // Row number with separator
        for (int j = 0; j < cols; j++) {
            cout << " " << maze[i][j] << " ";
        }
        cout << endl;
    }
}

void printPath(const vector<pair<int, int>>& path) {
    if (path.empty()) {
        cout << "No path found!" << endl;
        return;
    }

    // Display the path coordinates (optional: visualize the maze with the path marked)
    cout << "Path found (coordinates S to E):" << endl;
    cout << "S";
    
    // Iterate from the second element (first step after S) up to the second-to-last (step before E)
    for (size_t i = 1; i < path.size() - 1; ++i) {
        cout << " -> (" << path[i].first << "," << path[i].second << ")";
    }

    // Check if the path is more than just S and E (size > 1)
    if (path.size() > 1) {
        cout << " -> E" << endl;
        cout << "Shortest path length = " << path.size() - 1 << " steps" << endl;
    } else if (path.size() == 1) {
        // This case would only happen if S == E, but for a clean output:
        cout << " -> E (Start and End are the same)" << endl;
        cout << "Shortest path length = 0 steps" << endl;
    }

}

int main() {
    // Maze input
    // Test 1: Normal Maze (Single clear path)
    vector<vector<char>> maze = {
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', 'S', '.', '.', '.', '.', '#'},
        {'#', '#', '#', '#', '#', '.', '#'},
        {'#', '.', '.', '.', '.', '.', '#'},
        {'#', '.', '#', '#', '#', '#', '#'},
        {'#', '.', '.', '.', '.', 'E', '#'},
        {'#', '#', '#', '#', '#', '#', '#'}
    };

// Test 2: No Path Maze (Impossible to reach E)
    // vector<vector<char>> maze = {
    //     {'#', '#', '#', '#', '#', '#', '#'},
    //     {'#', 'S', '#', '.', '.', '.', '#'},
    //     {'#', '#', '#', '#', '#', '.', '#'},
    //     {'#', '#', '#', '#', '#', '.', '#'},
    //     {'#', '#', '#', '#', '#', '.', '#'},
    //     {'#', '#', '#', '#', '#', 'E', '#'},
    //     {'#', '#', '#', '#', '#', '#', '#'}
    // };

// Test 3: Multiple Paths Maze (with one shortest path)
    // vector<vector<char>> maze = {
    //     {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    //     {'#', 'S', '.', '.', '.', '.', '.', '.', '.', '#'},
    //     {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    //     {'#', '.', '.', '.', '.', '.', '.', '#', '.', '#'},
    //     {'#', '#', '#', '#', '#', '#', '.', '#', '.', '#'},
    //     {'#', '.', '.', '.', '.', '.', '.', '#', '.', '#'},
    //     {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    //     {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    //     {'#', '.', '.', '.', '.', '.', '.', '.', 'E', '#'},
    //     {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    // };


    cout << "### Maze Solver ###" << endl;
    cout << "Maze Input:" << endl;
    printMaze(maze);
    cout << "---" << endl;

    // Call the function from graph.cpp
    vector<pair<int, int>> path = findShortestPath(maze);

    // Output result
    printPath(path);
    
    return 0;
}