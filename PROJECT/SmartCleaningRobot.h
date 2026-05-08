#ifndef SMART_CLEANING_ROBOT_H
#define SMART_CLEANING_ROBOT_H

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <ctime>
#include <cstdlib>
#include <climits>
#include <stdexcept>
#include <unistd.h>
#include <iomanip>
#include <cfloat>
#include <thread>
#include <chrono>
#include <atomic>
#include <algorithm>
#include <fstream>
#include <map>
#include <list>


#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"
#define MAGENTA "\033[35m"
#define WHITE   "\033[37m"

using namespace std;
class SmartCleaningRobotSystem
{
private:

    struct NavigationLink
    {
        int zoneID;
        double travelDistance;

        NavigationLink(int id,double dist)
            : zoneID(id), travelDistance(dist) {}
    };
    
    //Custom Comparator for Min-Heap
    struct MinimumDistanceComparator
    {
        bool operator()(const NavigationLink &a, const NavigationLink &b) const
        {
            return a.travelDistance > b.travelDistance;
        }
    };

    // Internal helper functions
    double simulateSensorDistance(); 
    void CheckNavigationConnect(int node,vector<bool>& visited) const;

    // Core system parameters
    double FacilityLength;
    double FacilityWidth;
    int totalRows;
    int totalCols;
    int BatteryPort;
    double horizontalDist;
    double verticalDist;

          vector<vector<int>> facilityMap;  //Grid
          vector<int> permanentBlockedZones;  //Non_Movable obstacles
          vector<int> temporaryBlockedZones; //Movable Obstacles
          unordered_map<int,vector<NavigationLink>> navigationGraph;

public:

    // Constructor & Destructor
    SmartCleaningRobotSystem(double fl,double fw,int r,int c);
    ~SmartCleaningRobotSystem();

    // Environment Setup
    void configureObstacles();
    void establishNavigationLink(int sourceZone,int destinationZone,double distance); 
    void analyzeAdjacentZones(int r,int c);
    void buildNavigationGraph();

    // Path Optimization
    vector<pair<pair<int,int>,double>>computeOptimizedCleaningPath(int startZone)const;
    double shortestDistance(int src,int dest);
    void OptimizedCleaningPlan();

    // Diagnostics & Display
    void displayFacilityGrid() const;
    void displayNavigationModel() const;
    bool isConnected() const;

//graph display dynamically
void exportCleaningPlanGraphviz() const;
    void showCleaningPlanGraph() const;
    void exportGraphviz() const;
    void showNavigationGraph() const;
};

#endif
