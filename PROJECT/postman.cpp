#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int from, to;
    double dist;
};

// Total zones (4x4 grid)
const int TOTAL_ZONES = 16;

// MST adjacency list
vector<pair<int,double>> mstGraph[TOTAL_ZONES];

// Track visited nodes
vector<bool> visited(TOTAL_ZONES,false);

// Store cleaning path
vector<int> cleaningPath;

// Nearest Neighbor traversal
void tspNearestNeighbor(int start) {
    int current = start;
    visited[current] = true;
    cleaningPath.push_back(current);

    for(int step=0; step<TOTAL_ZONES-1; step++) {
        double minDist = 1e9;
        int nextNode = -1;
        for(auto &nbr : mstGraph[current]) {
            int zone = nbr.first;
            double d = nbr.second;
            if(!visited[zone] && d < minDist) {
                minDist = d;
                nextNode = zone;
            }
        }
        if(nextNode == -1) break; // all visited
        current = nextNode;
        visited[current] = true;
        cleaningPath.push_back(current);
    }
}

int main() {
    // Example MST edges (from your optimized MST)
    mstGraph[5].push_back({1,18.09}); mstGraph[1].push_back({5,18.09});
    mstGraph[6].push_back({2,13.29}); mstGraph[2].push_back({6,13.29});
    mstGraph[7].push_back({3,375}); mstGraph[3].push_back({7,375});
    mstGraph[0].push_back({4,375}); mstGraph[4].push_back({0,375});
    mstGraph[4].push_back({5,23.22}); mstGraph[5].push_back({4,23.22});
    mstGraph[10].push_back({6,44.09}); mstGraph[6].push_back({10,44.09});
    mstGraph[6].push_back({7,48.71}); mstGraph[7].push_back({6,48.71});
    mstGraph[4].push_back({8,375}); mstGraph[8].push_back({4,375});
    mstGraph[8].push_back({9,17.28}); mstGraph[9].push_back({8,17.28});
    mstGraph[9].push_back({10,47.52}); mstGraph[10].push_back({9,47.52});
    mstGraph[7].push_back({11,375}); mstGraph[11].push_back({7,375});
    mstGraph[8].push_back({12,375}); mstGraph[12].push_back({8,375});
    mstGraph[9].push_back({13,47.05}); mstGraph[13].push_back({9,47.05});
    mstGraph[10].push_back({14,375}); mstGraph[14].push_back({10,375});
    mstGraph[11].push_back({15,375}); mstGraph[15].push_back({11,375});

    // Start from battery port (e.g., zone 0)
    tspNearestNeighbor(0);

    // Print optimized single path
    cout << "Single ordered cleaning path (TSP Nearest Neighbor):\n";
    for(size_t i=0;i<cleaningPath.size()-1;i++)
        cout << "Cleaning Zone " << cleaningPath[i] 
             << " --> Zone " << cleaningPath[i+1] << "\n";

    return 0;
}
