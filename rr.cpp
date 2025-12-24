#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Job { int id, at, bt, ct, wt, tat, rt; };

auto pad = [](int prev,int cur){
    if (prev<10 && cur>=10) cout<<"   "<<cur;
    else if (prev>=10 && cur<10) cout<<"  "<<cur;
    else cout<<(cur<10? "   ":"  ")<<cur;
    return cur;
};

int main() {
    vector<Job> job = {{1,0,5},{2,1,3},{3,2,8},{4,3,6}};
    int tq = 2;   // time quantum

    // initialize remaining times
    for (auto &j:job) j.rt = j.bt;

    int clk = 0, doneCnt = 0;
    queue<int> q;
    vector<int> used(job.size(),0);
    vector<pair<int,int>> gantt; // (jobId, execTime)

    // push first arrival
    q.push(0); used[0]=1;

    while (!q.empty()) {
        int idx = q.front(); q.pop();
        Job &j = job[idx];

        // CPU executes this slice
        int exec = min(tq, j.rt);
        clk = max(clk, j.at) + exec;
        j.rt -= exec;
        gantt.push_back({j.id, exec});

        // enqueue new arrivals
        for (int i=0;i<job.size();++i)
            if (!used[i] && job[i].at <= clk) {
                q.push(i); used[i]=1;
            }

        // if not finished, re-enqueue
        if (j.rt > 0) q.push(idx);
        else {
            j.ct  = clk;
            j.tat = j.ct - j.at;
            j.wt  = j.tat - j.bt;
            doneCnt++;
        }
    }

    /* -------------------- results table ---------------------------- */
    cout << "Job  AT  BT  CT  WT TAT\n";
    double totalWT=0, totalTAT=0;
    for (auto &j:job){
        int p=-1;
        cout << 'P'<<j.id;
        p=pad(p,j.at); p=pad(p,j.bt); p=pad(p,j.ct); p=pad(p,j.wt);
        pad(p,j.tat); cout<<'\n';

        totalWT  += j.wt;
        totalTAT += j.tat;
    }

    cout << "\nAverage Waiting Time = "  << totalWT / job.size();
    cout << "\nAverage Turnaround Time = " << totalTAT / job.size() << "\n";

    /* --------------------- Gantt chart ----------------------------- */
    cout << "\nGantt Chart:\n ";
    for (auto &g:gantt){ for(int i=0;i<g.second;++i) cout<<"--"; cout<<' '; }

    cout << "\n|";
    for (auto &g:gantt){
        for(int i=0;i<g.second-1;++i) cout<<' ';
        cout << 'P'<<g.first;
        for(int i=0;i<g.second-1;++i) cout<<' ';
        cout<<'|';
    }

    cout << "\n ";
    for (auto &g:gantt){ for(int i=0;i<g.second;++i) cout<<"--"; cout<<' '; }
    cout << '\n';

    int t=0;
    cout<<t;
    for (auto &g:gantt){
        t+=g.second;
        for(int i=0;i<g.second*2-1;++i) cout<<' ';
        cout<<t;
    }
    cout<<'\n';
}
