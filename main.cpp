#include <iostream>
#include <vector>
#include <string>
#include <sstream>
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

vector<stProcess> vProcesses;
vector<stPolicy> vPolicies;
vector<vector<char>> vTimeline;
vector<int> vFinishTimes;
string Mode;
int SimulationTime;


void readInput()
{
    string Line;
    getline(cin,Line);
    if(Line=="stats"||Line=="trace")
    Mode = Line;
    else
    return;
    vector<string>vString;
    stPolicy Policy;
    stProcess Process;
    getline(cin,Line);
    stringstream Stream(Line);
    string Buffer;
    while(getline(Stream,Buffer,','))
    {
        vString.push_back(Buffer);
    }
    for(string &s:vString)
    {
        if(s.find('-')!=string::npos)
        {
            Policy.Id = stoi(s.substr(0,1));
            Policy.Quantum = stoi(s.substr(2));
        }
        else
        {
            Policy.Id = stoi(s);
            Policy.Quantum=0;
        }
        vPolicies.push_back(Policy);
    }
    vString.clear();
    getline(cin,Line);
    SimulationTime = stoi(Line);
    getline(cin,Line);
    int NumberOfProcesses = stoi(Line);
    bool AgingPolicyFlag = false;
    for(const stPolicy&P:vPolicies)
    {
        if(P.Id==8)
            AgingPolicyFlag = true;
    }
    for(int i=0;i<NumberOfProcesses;i++)
    {
        getline(cin,Line);
        stringstream Stream(Line);
        while(getline(Stream,Buffer,','))
        {
            vString.push_back(Buffer);
        }
        Process.Name = vString[0][0];
        Process.ArrivalTime = stoi(vString[1]);
        if(AgingPolicyFlag)
        {
        Process.ServiceTime = 0;
        Process.Priority = stoi(vString[2]);
        }
        else
        {
            Process.ServiceTime = stoi(vString[2]);
            Process.Priority = 0;
        }
        vProcesses.push_back(Process);
        vString.clear();
    }
}

void printTrace()
{
}

void printStats()
{
}

int main()
{
    readInput();
    return 0;
}
