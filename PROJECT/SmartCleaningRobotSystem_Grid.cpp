#include "SmartCleaningRobot.h"


double SmartCleaningRobotSystem::simulateSensorDistance() // return the random distance between (10-50)cm using echoTime 
{
	int echoTime=rand()%2301+600; //  rand()%MAX-MIN+MIN  (600-2900)microseconds
	double d=echoTime/58.0; // distance in range (10-50)cm

	if(d>50 || d<10)
		throw runtime_error("Distance is Not In Range (10-50 )cm !!");

	return d; 
}


SmartCleaningRobotSystem::SmartCleaningRobotSystem(double fl,double fw,int r,int c):FacilityLength(fl),FacilityWidth(fw),totalRows(r),totalCols(c)
{
	horizontalDist=FacilityLength/totalCols;
	verticalDist=FacilityWidth/totalRows;
	sleep(2);
	cout<<BOLD<<WHITE
		<< "\n========== Facility Configuration Summary ==========\n"
		<< "  Facility Length            :  " << FacilityLength << " cm\n"
		<< "  Facility Width             :  " << FacilityWidth  << " cm\n"
		<< "  Grid Rows                  :  " << totalRows << "\n"
		<< "  Grid Columns               :  " << totalCols << "\n"
		<< "  Total Cleaning Zones       :  " << totalRows * totalCols << "\n"
		<< "  Horizontal Zone Distance   :  " << fixed << setprecision(2)
		<< horizontalDist << " cm\n"
		<< "  Vertical Zone Distance     :  " << fixed << setprecision(2)
		<< verticalDist << " cm\n"
		<< "====================================================\n"
		<< RESET;
	if(r<=0 || c<=0)
		throw invalid_argument("Invalid facility dimensions!");

	facilityMap.resize(totalRows,vector<int>(totalCols,0)); //Intializing entire grid with free space(0)
	cout<<YELLOW<<"\n===== Smart Cleaning Robot System Initialized =====\n";
	sleep(1);
l:
	cout<<BLUE<<"Enter the Battery Port: "<<RESET;
	cin>>BatteryPort;
	if(BatteryPort<0 || BatteryPort>=totalRows*totalCols)
	{
		cout<<BOLD<<RED<<"Invalid Port !!! Re-enter\n";
		goto l;
	}
	configureObstacles();
	srand(time(0));
}


SmartCleaningRobotSystem::~SmartCleaningRobotSystem()
{
	cout << BOLD << GREEN
		<< "\n=================================================\n"
		<< "     Smart Cleaning Robot System De-Initialized\n"
		<< "     Sensors Stopped\n"
		<< "     Memory Released\n"
		<< "     System Shutdown Completed\n"
		<< "=================================================\n"
		<< RESET;
}
void SmartCleaningRobotSystem::displayFacilityGrid() const
{
	cout<<WHITE<<"\nFacility Grid\n";

	for(int i=0;i<totalRows;i++)
	{
		for(int j=0;j<totalCols;j++)
		{

			int zone=i*totalCols+j;

			if(zone==BatteryPort)
				cout<<" B";

			else if(facilityMap[i][j]==1)
				cout<<" P ";

			else if(facilityMap[i][j]==2)
				cout<<" T ";

			else
				cout<<" . ";
		}

		cout<<RESET<<endl;
	}

}
void SmartCleaningRobotSystem::configureObstacles()
{
	int row,col,permanentCount,temporaryCount,zone;

	cout<<MAGENTA<<"Enter number of permanent obstacles (walls/fixed objects): ";
	cin>>permanentCount;

	cout<<"Enter number of temporary obstacles (chairs/boxes): ";
	cin>>temporaryCount;

	if(permanentCount<0 || temporaryCount<0)
		throw runtime_error("Obstacle count cannot be negative!");

	cout<<YELLOW<<"---------------------------------------\n";

	//Permanent Obstacles
	for(int i=0;i<permanentCount;i++)
	{
		cout<<BOLD<<YELLOW<<"Permanent Obstacle "<<i+1<<" -> Zone ID: ";
		cin>>zone;

		if(zone<0 || zone>=totalRows*totalCols)
		{
			cout<<BOLD<<RED<<"Invalid Zone ID. Re-enter.\n";
			i--;
			continue;
		}

		if(zone==BatteryPort)
		{
			cout<<BOLD<<YELLOW<<"Battery Port Can't be Permanent Obstacle\n";
			i--;
			continue;
		}

		row = zone / totalCols;
		col = zone % totalCols;

		facilityMap[row][col]=1;  // Permanent obstacle
	}


	cout<<"--------------------------------------------\n";

	// Temporary Obstacles
	for(int i=0;i<temporaryCount;i++)
	{
		cout<<BOLD<<YELLOW<<"Temporary Obstacle "<<i+1<<" -> Zone ID: ";
		cin>>zone;

		if(zone<0 || zone>=totalRows*totalCols)
		{
			cout<<BOLD<<RED<<"Invalid Zone ID. Re-enter.\n";
			i--;
			continue;
		}

		if(zone==BatteryPort)
		{
			cout<<BOLD<<YELLOW<<"Battery Port Can't be Temporary Obstacle\n";
			i--;
			continue;
		}

		row = zone / totalCols;
		col = zone % totalCols;

		facilityMap[row][col]=2;  // Temporary obstacle
	}
	displayFacilityGrid();
	cout<<BOLD<<GREEN<<"Facility mapping completed successfully.\n";
	sleep(1);
}




void SmartCleaningRobotSystem::establishNavigationLink(int sourceZone,int destinationZone,double distance) //creating unidirected adjacency list
{
	for(auto &n : navigationGraph[sourceZone])
	{
		if(n.zoneID == destinationZone)
			return;
	}
	navigationGraph[sourceZone].push_back(NavigationLink(destinationZone,distance));
	navigationGraph[destinationZone].push_back(NavigationLink(sourceZone,distance));
}


void SmartCleaningRobotSystem::analyzeAdjacentZones(int r,int c)
{
	struct MovementDirection{int dx;int dy;};
	MovementDirection move[4]={{-1,0},{1,0},{0,-1},{0,1}};

	int currentZone=r*totalCols+c;

	for(int d=0;d<4;d++)
	{
		double dist=0.0;

		int newRow=r+move[d].dx;
		int newCol=c+move[d].dy;

		if(newRow>=0 && newCol>=0 && newRow<totalRows && newCol<totalCols)
		{
			int nextZone=newRow*totalCols+newCol;

			if(newRow==r)
				dist=horizontalDist;
			else
				dist=verticalDist;

			auto it=find(permanentBlockedZones.begin(),permanentBlockedZones.end(),nextZone);
			auto it1=find(temporaryBlockedZones.begin(),temporaryBlockedZones.end(),nextZone);

			if(currentZone<nextZone || (currentZone>nextZone && (it!=permanentBlockedZones.end() || it1!=temporaryBlockedZones.end() || facilityMap[newRow][newCol]==0)))
			{
				if(facilityMap[newRow][newCol]==1)
				{
					double measuredDistance=simulateSensorDistance();

					cout<<BOLD<<RED<<"Permanent obstacle detected (Wall/Fixed Object) at : "<<fixed<<setprecision(2)<<measuredDistance<<" Cm."<<endl;
					sleep(1);
					establishNavigationLink(currentZone,nextZone,measuredDistance);
				}
				else if(facilityMap[newRow][newCol]==2)
				{
					double measuredDistance=simulateSensorDistance();

					cout<<BOLD<<RED<<"Temporary obstacle detected (Movable Object)\n";
					sleep(1);
					cout<<BOLD<<YELLOW<<"Clear obstacle? (yes/no) : "<<"Zone-> "<<nextZone<<flush<<endl;
					string userInput;
					cin>>userInput;

					sleep(2);

					if(userInput=="yes" || userInput=="YES")
					{
						facilityMap[newRow][newCol]=0;

						if(it1!=temporaryBlockedZones.end())
							temporaryBlockedZones.erase(it1);

						cout<<BOLD<<GREEN<<"Path cleared successfully.\n";

						establishNavigationLink(currentZone,nextZone,dist);
						analyzeAdjacentZones(newRow,newCol);
					}
					else
					{
						cout<<BOLD<<RED<<"Obstacle not cleared. Keeping it blocked.\n";
						facilityMap[newRow][newCol]=1;

						//if(it==permanentBlockedZones.end())
						permanentBlockedZones.push_back(nextZone);

						if(it1!=temporaryBlockedZones.end())
						{
							temporaryBlockedZones.erase(it1);
							permanentBlockedZones.push_back(nextZone);
						}
						establishNavigationLink(currentZone,nextZone,measuredDistance);
					}
				}
				else
				{
					establishNavigationLink(currentZone,nextZone,dist);
				}
			}
		}
	}

}

