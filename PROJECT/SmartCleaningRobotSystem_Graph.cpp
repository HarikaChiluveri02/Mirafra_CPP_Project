#include "SmartCleaningRobot.h"

void SmartCleaningRobotSystem::buildNavigationGraph()
{
	cout<<BOLD<<GREEN<<"\nScanning facility and building navigation model...\n";
	sleep(1);
        //displayFacilityGrid();
        navigationGraph.clear();
        navigationGraph.reserve(totalRows*totalCols);

	permanentBlockedZones.clear();
	temporaryBlockedZones.clear();

	for(int i=0;i<totalRows;i++)
	{
		for(int j=0;j<totalCols;j++)
		{
			if(facilityMap[i][j]==1)
			{
				//cout<<BOLD<<RED<<"Permanent obstacle detected (Wall/Fixed Object)\n";
				permanentBlockedZones.push_back(i*totalCols+j);
				continue;
 			}
                        else if(facilityMap[i][j]==2)
                        {
                               //cout<<BOLD<<RED<<"Temporary obstacle Detected \n";
                               temporaryBlockedZones.push_back(i*totalCols+j);
                               continue;
                        }
                        analyzeAdjacentZones(i,j);
		}
	}

	cout<<BOLD<<GREEN<<"Navigation model built successfully.\n";
	sleep(1);
}

/*vector<pair<pair<int,int>,double>> SmartCleaningRobotSystem::computeOptimizedCleaningPath(int startZone) const
{
	if(startZone<0 || startZone>=totalRows*totalCols)
		throw out_of_range("Invalid starting position!");


	cout<<BOLD<<GREEN<<"\nComputing optimized cleaning route...\n";
	sleep(1);

	priority_queue<NavigationLink,vector<NavigationLink>,MinimumDistanceComparator>pq;

	vector<bool>zoneVisited(totalRows*totalCols,false);
	vector<double>minimumDistance(totalRows*totalCols,DBL_MAX);
	vector<int>parentZone(totalRows*totalCols,-1);

	minimumDistance[startZone]=0;
	pq.push(NavigationLink(startZone,0));

	while(!pq.empty())
	{
		int currentZone=pq.top().zoneID;
		pq.pop();

		if(zoneVisited[currentZone])
			continue;

		zoneVisited[currentZone]=true;

		for(auto &neighbor:navigationGraph[currentZone])
		{
			int nextZone=neighbor.zoneID;
			double distance=neighbor.travelDistance;

			if(!zoneVisited[nextZone] && distance<minimumDistance[nextZone])
			{
				parentZone[nextZone]=currentZone;
				minimumDistance[nextZone]=distance;
				pq.push(NavigationLink(nextZone,minimumDistance[nextZone]));
			}
		}
	}

	vector<pair<pair<int,int>,double>>optimizedPlan;

	for(int i=0;i<totalRows*totalCols;i++)
		optimizedPlan.push_back({{parentZone[i],i},minimumDistance[i]});

	return optimizedPlan;
}
*/

vector<pair<pair<int,int>,double>> SmartCleaningRobotSystem::computeOptimizedCleaningPath(int startZone)const
{
	if(startZone<0 || startZone>=totalRows*totalCols)
		throw out_of_range("Invalid starting position!");

	cout<<BOLD<<GREEN<<"\nComputing optimized cleaning route...\n";
	sleep(1);

	priority_queue<NavigationLink,vector<NavigationLink>,MinimumDistanceComparator>pq;

	vector<bool>zoneVisited(totalRows*totalCols,false);
	vector<double>minimumDistance(totalRows*totalCols,DBL_MAX);
	vector<int>parentZone(totalRows*totalCols,-1);

	minimumDistance[startZone]=0;
	pq.push(NavigationLink(startZone,0));

	while(!pq.empty())
	{
		int currentZone=pq.top().zoneID;
		pq.pop();

		if(zoneVisited[currentZone])
			continue;

		zoneVisited[currentZone]=true;

		auto it=navigationGraph.find(currentZone);
		if(it==navigationGraph.end())
			continue;

		for(const auto &neighbor:it->second)
		{
			int nextZone=neighbor.zoneID;
			double distance=neighbor.travelDistance;

			if(!zoneVisited[nextZone] && distance<minimumDistance[nextZone])
			{
				parentZone[nextZone]=currentZone;
				minimumDistance[nextZone]=distance;
				pq.push(NavigationLink(nextZone,minimumDistance[nextZone]));
			}
		}
	}

	vector<pair<pair<int,int>,double>>optimizedPlan;

	for(int i=0;i<totalRows*totalCols;i++)
		optimizedPlan.push_back({{parentZone[i],i},minimumDistance[i]});

	return optimizedPlan;
}

double SmartCleaningRobotSystem::shortestDistance(int src,int dest)
{
	priority_queue<NavigationLink,vector<NavigationLink>,MinimumDistanceComparator>pq;

	vector<double>dist(totalRows*totalCols,DBL_MAX);
	vector<bool>vis(totalRows*totalCols,false);

	dist[src]=0;
	pq.push(NavigationLink(src,0));

	while(!pq.empty())
	{
		int node=pq.top().zoneID;
		pq.pop();

		if(vis[node]) continue;
		vis[node]=true;

		if(node==dest)
			return dist[node];

		for(auto &n:navigationGraph[node])
		{
			if(!vis[n.zoneID] && dist[node]+n.travelDistance<dist[n.zoneID])
			{
				dist[n.zoneID]=dist[node]+n.travelDistance;
				pq.push(NavigationLink(n.zoneID,dist[n.zoneID]));
			}
		}
	}

	return DBL_MAX;

}

