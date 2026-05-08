#include "SmartCleaningRobot.h"

void SmartCleaningRobotSystem::OptimizedCleaningPlan()
{
	auto plan=computeOptimizedCleaningPath(0);

	double totalTravel=0.0;
	double Remain_Battery=100.0;

	int currentZone=0;
	int stepNo=1;

	cout<<BOLD<<GREEN<<"\n===== Optimized Cleaning Route Summary =====\n";
	cout<<BLUE<<"--------------------------------------------------\n";
	cout<<"|Step| From | To   | Distance(cm) | Battery      |\n";
	cout<<"--------------------------------------------------\n";
	sleep(1);

	for(auto step:plan)
	{
		if(step.first.first!=-1)
		{
			double distNext=step.second;
			double batteryNext=(distNext/5000.0)*100.0;

			double distPortFromNext=shortestDistance(step.first.second,BatteryPort);
			double batteryPortFromNext=(distPortFromNext/5000.0)*100.0;

			if(Remain_Battery<batteryNext || (Remain_Battery-batteryNext)<batteryPortFromNext)
			{
				cout<<BOLD<<YELLOW<<"Battery insufficient. Navigating to Battery Port "<<BatteryPort<<"\n";
				sleep(2);

				double distToPort=shortestDistance(currentZone,BatteryPort);
				double batteryToPort=(distToPort/5000.0)*100.0;

				Remain_Battery-=batteryToPort;
				totalTravel+=distToPort;

				cout<<MAGENTA<<"Move "<<currentZone<<"->"<<BatteryPort<<" | Dist:"<<distToPort<<"cm |🔋⚡:"<<RED<<Remain_Battery<<"%\n"<<RESET;

				sleep(5);

				cout<<BOLD<<GREEN<<"Charging Completed. Battery Restored to 100%\n"<<RESET;

				Remain_Battery=100.0;
				currentZone=BatteryPort;
			}

			Remain_Battery-=batteryNext;
			totalTravel+=distNext;

		         cout<<BLUE<<"|"<<RESET<<setw(4)<<stepNo++<<BLUE<<"| "<<RESET
				<<setw(4)<<step.first.first<<BLUE<<" | "<<RESET
				<<setw(4)<<step.first.second<<BLUE<<" | "<<RESET
				<<setw(10)<<fixed<<setprecision(2)<<distNext<<BLUE<<"   | "<<RESET;

			if(Remain_Battery<=20)
				cout<<BOLD<<RED<<setw(7)<<Remain_Battery<<"% 🔋⚡"<<BLUE<<"|\n"<<RESET;
			else if(Remain_Battery>20 && Remain_Battery<=50)
				cout<<BOLD<<YELLOW<<setw(7)<<Remain_Battery<<"% 🔋⚡"<<BLUE<<"|\n"<<RESET;
			else
				cout<<BOLD<<GREEN<<setw(7)<<Remain_Battery<<"% 🔋⚡"<<BLUE<<"|\n"<<RESET;
			currentZone=step.first.second;

			sleep(1);
		}
		
	}
        cout<<BLUE<<"--------------------------------------------------\n";
	sort(permanentBlockedZones.begin(),permanentBlockedZones.end());
	permanentBlockedZones.erase(unique(permanentBlockedZones.begin(),permanentBlockedZones.end()),permanentBlockedZones.end());

	cout<<BOLD<<RED<<"\nBlocked Zones: ";
	for(size_t i=0;i<permanentBlockedZones.size();i++)
		cout<<permanentBlockedZones[i]<<" ";
	cout<<"\n";

	cout<<BOLD<<CYAN<<"\nTotal Optimized Cleaning Distance:"<<fixed<<setprecision(2)<<totalTravel<<"cm\n";
	cout<<BOLD<<CYAN<<"Remaining Battery:"<<Remain_Battery<<"%\n";

	cout<<BOLD<<GREEN<<"\nCleaning route optimization completed successfully.\n";
	sleep(1);
}
void  SmartCleaningRobotSystem::CheckNavigationConnect(int node,vector<bool>&visited)const
{
	visited[node]=true;

	if(!navigationGraph.count(node))
		return;

	for(auto &nbr:navigationGraph.at(node))
		if(!visited[nbr.zoneID])
			CheckNavigationConnect(nbr.zoneID,visited);
}

void SmartCleaningRobotSystem::displayNavigationModel()const
{
	cout<<BOLD<<GREEN<<"\n===== Facility Navigation Connectivity Map =====\n";

	for(auto data:navigationGraph)
	{
		cout<<BOLD<<BLUE<<"Zone "<<left<<setw(3)<<data.first<<" -> ";
		for(auto link:data.second)
			cout<<BOLD<<YELLOW<<"["<<left<<setw(3)<<link.zoneID<<",Dist:"
				<<setw(6)<<fixed<<setprecision(2)<<link.travelDistance<<"CM] ";
		cout<<endl;
		sleep(1);
	}

	cout<<BOLD<<GREEN<<"==============================================\n";
	sleep(1);
}



// Checks if all zones are reachable
bool SmartCleaningRobotSystem::isConnected()const
{
	vector<bool>visited(totalRows*totalCols,false);

	for(auto z:permanentBlockedZones)
		visited[z]=true;

	int components=0;

	for(int i=0;i<totalRows*totalCols;i++)
	{
		if(!visited[i])
		{
			CheckNavigationConnect(i,visited);
			components++;
		}
	}
	return components<=1;
}
void SmartCleaningRobotSystem::exportGraphviz() const
{
    std::ofstream file("navigation_graph.dot");

    file << "graph FacilityNavigation {\n";

    file << "rankdir=LR;\n";
    file << "ratio=compress;\n";
    file << "nodesep=0.4;\n";
    file << "ranksep=0.6;\n";
    file << "overlap=false;\n";
    file << "splines=true;\n";

    file << "node [shape=ellipse fontsize=11 width=1.1 height=0.5 fontname=\"Arial\"];\n";
    file << "edge [fontsize=10 fontname=\"Arial\"];\n";

    for(const auto& data : navigationGraph)
    {
        int src = data.first;

        for(const auto& link : data.second)
        {
            int dst = link.zoneID;

            if(src < dst)
            {
                file << "\"" << src << "\" -- \"" << dst
                     << "\" [label=\"" << fixed << setprecision(2)
                     << link.travelDistance << " cm\"];\n";
            }
        }
    }

    file << "}\n";

    file.close();
}
void SmartCleaningRobotSystem::showNavigationGraph() const
{
    exportGraphviz();

    cout << "Generating navigation graph...\n";

    system("dot -Tpng navigation_graph.dot -o navigation_graph.png");

    cout << "Opening graph viewer...\n";

    system("xdg-open navigation_graph.png &");
}
void SmartCleaningRobotSystem::exportCleaningPlanGraphviz() const
{
    auto plan=computeOptimizedCleaningPath(0);

    ofstream file("cleaning_plan.dot");

    file<<"graph CleaningPlan {\n";

    file<<"rankdir=LR;\n";
    file<<"node [shape=circle fontsize=11 fontname=\"Arial\"];\n";
    file<<"edge [fontsize=10 fontname=\"Arial\"];\n";

    for(const auto& step:plan)
    {
        if(step.first.first==-1)
            continue;

        int src=step.first.first;
        int dst=step.first.second;
        double dist=step.second;

        file<<"\""<<src<<"\" -- \""<<dst
            <<"\" [label=\""<<fixed<<setprecision(2)
            <<dist<<" cm\"];\n";
    }

    file<<"}\n";

    file.close();
}
void SmartCleaningRobotSystem::showCleaningPlanGraph() const
{
    exportCleaningPlanGraphviz();

    cout << "Generating optimized cleaning graph...\n";

    system("dot -Tpng cleaning_plan.dot -o cleaning_plan.png");

    cout << "Opening graph viewer...\n";
    system("xdg-open cleaning_plan.png &");
}
