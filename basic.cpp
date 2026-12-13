void checkRunningProcesses(const vector<stProcess>&vProcesses,queue<int>&qProcesses,int i)
{
    int Counter = 0;
    for (const stProcess& P: vProcesses)
    {
        if(P.ArrivalTime==i)
        {
            qProcesses.push(Counter);
        }
        Counter++;
    }
}
void fcfs()
{
    queue<int> qProcesses;
    vector<int> vTimeSaving;
    int Process = -1;
    for(const stProcess& P: vProcesses)
    vTimeSaving.push_back(P.ServiceTime);
    for(int i=0;i<SimulationTimer;i++)
    {
        checkRunningProcesses(vProcesses,qProcesses,i);
        if(!qProcesses.empty()&&Process==-1)
        {
            Process = qProcesses.front();
            qProcesses.pop();
        }
        for(int j=0;j<vProcesses.size();j++)
        {
            if(vProcesses[j].ArrivalTime<=i&&vTimeSaving[j]>0&&Process!=j)
            vTimeLine[j][i]='.';
        }
        if(Process!=-1)
        {
            vTimeLine[Process][i]='*';
            vTimeSaving[Process]--;
            if(!vTimeSaving[Process])
            {
                vFinishTimes[Process]=i+1;
                Process=-1;
            }
        }
    }
}

void rr(int Quantum)
{
    queue<int> qProcesses;
    vector<int> vTimeSaving;
    int Process = -1;
    int QuantumSlicer = 0;
    for(const stProcess& P: vProcesses)
    vTimeSaving.push_back(P.ServiceTime);
    for(int i=0;i<SimulationTimer;i++)
    {
        checkRunningProcesses(vProcesses,qProcesses,i);
        if(!qProcesses.empty()&&Process==-1)
        {
            QuantumSlicer=0;
            Process = qProcesses.front();
            qProcesses.pop();
        }
        for(int j=0;j<vProcesses.size();j++)
        {
            if(vProcesses[j].ArrivalTime<=i&&vTimeSaving[j]>0&&Process!=j)
            vTimeLine[j][i]='.';
        }
        if(Process!=-1)
        {
            vTimeLine[Process][i]='*';
            vTimeSaving[Process]--;
            QuantumSlicer++;
            if(!vTimeSaving[Process])
            {
                vFinishTimes[Process]=i+1;
                Process=-1;
            }
            else if(QuantumSlicer==Quantum)
            {
                qProcesses.push(Process);
                Process = -1;
            }
        }
    }
}

void spn()
{
    vector<int> vTimeSaving;
    int Process=-1;
    for(const stProcess& P: vProcesses)
    vTimeSaving.push_back(P.ServiceTime);
    for(int i=0;i<SimulationTime;i++)
    {
        if(Process==-1)
        {
            for(int j =0;j<vProcesses.size();j++)
            {
                if(vProcesses[j].ArrivalTime<=i&&vTimeSaving[j]!=0)
                {
                    if(Process==-1)
                    Process = j;
                    else if(vProcesses[j].ServiceTime<vProcesses[Process].ServiceTime)
                    Process = j;
                }
            }
        }
        for(int j=0;j<vProcesses.size();j++)
        {
            if(vProcesses[j].ArrivalTime<=i&&vTimeSaving[j]>0&&Process!=j)
            vTimeLine[j][i]='.';
        }
        if(Process!=-1)
        {
            vTimeLine[Process][i]='*';
            vTimeSaving[Process]--;
            if(!vTimeSaving[Process])
            {
                vFinishTimes[Process]=i+1;
                Process=-1;
            }

        }
    }
}

void srt()
{
    vector<int> vTimeSaving;
    int Process=-1;
    for(const stProcess& P: vProcesses)
    vTimeSaving.push_back(P.ServiceTime);
    for(int i=0;i<SimulationTime;i++)
    {
            for(int j =0;j<vProcesses.size();j++)
            {
                if(vProcesses[j].ArrivalTime<=i&&vTimeSaving[j]!=0)
                {
                    if(Process==-1)
                    Process = j;
                    else if(vTimeSaving[j]<vTimeSaving[Process])
                    Process = j;
                }
            }
        for(int j=0;j<vProcesses.size();j++)
        {
            if(vProcesses[j].ArrivalTime<=i&&vTimeSaving[j]>0&&Process!=j)
            vTimeLine[j][i]='.';
        }
        if(Process!=-1)
        {
            vTimeLine[Process][i]='*';
            vTimeSaving[Process]--;
            if(!vTimeSaving[Process])
            {
                vFinishTimes[Process]=i+1;
                Process=-1;
            }

        }
    }
}
float getResponseRatio(const stProcess&Process,int CurrentTime)
{
    int WaitingTime= CurrentTime-Process.ArrivalTime;
    float ResponseRatio = 1+((float)WaitingTime/Process.ServiceTime);
    return ResponseRatio;
}

void hrrn()
{
    vector<int> vTimeSaving;
    int Process=-1;
    for(const stProcess& P: vProcesses)
    vTimeSaving.push_back(P.ServiceTime);
    for(int i=0;i<SimulationTime;i++)
    {
        if(Process==-1)
        {
            for(int j =0;j<vProcesses.size();j++)
            {
                if(vProcesses[j].ArrivalTime<=i&&vTimeSaving[j]!=0)
                {
                    if(Process==-1)
                    Process = j;
                    else if(getResponseRatio(vProcesses[j],i)>getResponseRatio(vProcesses[Process],i))
                    Process = j;
                }
            }
        }
        for(int j=0;j<vProcesses.size();j++)
        {
            if(vProcesses[j].ArrivalTime<=i&&vTimeSaving[j]>0&&Process!=j)
            vTimeLine[j][i]='.';
        }
        if(Process!=-1)
        {
            vTimeLine[Process][i]='*';
            vTimeSaving[Process]--;
            if(!vTimeSaving[Process])
            {
                vFinishTimes[Process]=i+1;
                Process=-1;
            }
        }
    }
}
