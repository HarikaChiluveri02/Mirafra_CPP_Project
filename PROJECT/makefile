CXX = g++
CXXFLAGS = -std=c++17 -Wall
TARGET = smart_robot

OBJS = main.o \
       SmartCleaningRobotSystem_Grid.o \
       SmartCleaningRobotSystem_Graph.o \
       SmartCleaningRobot_Graph_MST.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

main.o: main.cpp SmartCleaningRobot.h
	$(CXX) $(CXXFLAGS) -c main.cpp

SmartCleaningRobotSystem_Grid.o: SmartCleaningRobotSystem_Grid.cpp SmartCleaningRobot.h
	$(CXX) $(CXXFLAGS) -c SmartCleaningRobotSystem_Grid.cpp

SmartCleaningRobotSystem_Graph.o: SmartCleaningRobotSystem_Graph.cpp SmartCleaningRobot.h
	$(CXX) $(CXXFLAGS) -c SmartCleaningRobotSystem_Graph.cpp

SmartCleaningRobotSystem_Graph_MST.o: SmartCleaningRobot_Graph_MST.cpp SmartCleaningRobot.h
	$(CXX) $(CXXFLAGS) -c SmartCleaningRobot_Graph_MST.cpp

clean:
	rm -f *.o $(TARGET)
	
	
