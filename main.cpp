#include <iostream>
#include <vector>
#include <string>
#include "basic.cpp"
#include "advanced.cpp"
using namespace std;

struct stProcess
{
    char Name;
    int ArrivalTime;
    int ServiceTime;
    int Priority;
};

struct stPolicy
{
    int Id;
    int Quantum;
};

vector<stProcess> Processes;
vector<stPolicy> Policies;
vector<vector<char>> Timeline;
vector<int> FinishTimes;
string Mode;
int SimulationTime;


void readinput()
{
}

void printtrace()
{
}

void printstats()
{
}

int main()
{
    readinput();
    return 0;
}
