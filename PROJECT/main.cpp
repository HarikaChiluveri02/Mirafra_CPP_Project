#include "SmartCleaningRobot.h"

int main()
{
	try
	{
		cout<<YELLOW<<"=============================================\n";
                cout<<BOLD<<GREEN<<"Booting Smart Cleaning Robot..."<<RESET<<endl;
		sleep(1);
                double length,width;
                int rows,cols;
	        cout<<WHITE<<"Enter the grid INFO i,e Length Width Partitions(rows and colums)"<<endl;
                cout<<"Length :";
                cin>>length;
                cout<<"Width  :";
                cin>>width;
                cout<<"Rows   :";
                cin>>rows;
                cout<<"Cols   :";
                cin>>cols;
		SmartCleaningRobotSystem robot(length,width,rows,cols);

		robot.buildNavigationGraph();
		robot.displayNavigationModel();
		
		if(!robot.isConnected())
		{
			cout<<BOLD<<RED<<"Navigation Failure: Some zones unreachable\n"<<RESET;
			sleep(2);
			return 0;
		}
		robot.OptimizedCleaningPlan();
                robot.showNavigationGraph();
                robot.showCleaningPlanGraph();
		cout<<BOLD<<GREEN<<"\nRobot operation completed successfully.\n";
		sleep(1);
	}
	catch(const exception &e)
	{
		cout<<"\nSystem Failure: "<<e.what()<<endl;
	}

	return 0;
}
