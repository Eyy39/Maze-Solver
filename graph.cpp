#include "graph.hpp"
#include <queue>
#include <iostream>
#include <algorithm>

using namespace std;

// Direction arrays for movement (Up, Down, Left, Right)
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

// Helper struct to hold coordinates (row, col)
struct Coord {
    int r, c;
};

vector<pair<int, int>> findShortestPath(const vector<vector<char>>& maze) {
    if (maze.empty() || maze[0].empty()) {
        return {};
    }

    int rows = maze.size();
    int cols = maze[0].size();

    // Find Start (S) and End (E) coordinates
    Coord start = {-1, -1};
    Coord end = {-1, -1};
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == 'S') {
                start = {i, j};
            }
            if (maze[i][j] == 'E') {
                end = {i, j};
            }
        }
    }

    if (start.r == -1 || end.r == -1) {
        // Start or End not found
        return {}; 
    }

    // BFS structures
    queue<Coord> q;
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    // Stores the predecessor coordinate for path reconstruction
    vector<vector<Coord>> parent(rows, vector<vector<Coord>::value_type>(cols));

    q.push(start);
    visited[start.r][start.c] = true;
    bool found = false;

    // BFS loop
    while (!q.empty()) {
        Coord cur = q.front();
        q.pop();

        if (cur.r == end.r && cur.c == end.c) {
            found = true;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nr = cur.r + dx[i];
            int nc = cur.c + dy[i];

            // Check boundaries, walls, and visited status
            if (nr >= 0 && nr < rows &&
                nc >= 0 && nc < cols &&
                maze[nr][nc] != '#' &&
                !visited[nr][nc]) 
            {
                visited[nr][nc] = true;
                parent[nr][nc] = cur;
                q.push({nr, nc});
            }
        }
    }

    if (!found) {
        return {}; // No path found
    }

    // Path reconstruction (retrace from End to Start)
    vector<pair<int, int>> path;
    Coord current = end;

    while (current.r != start.r || current.c != start.c) {
        path.push_back({current.r, current.c});
        current = parent[current.r][current.c];
    }
    path.push_back({start.r, start.c}); // Add the start coordinate

    // The path is currently E -> S, reverse it to S -> E
    reverse(path.begin(), path.end()); 

    return path;
}
