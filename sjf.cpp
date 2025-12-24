#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;                 // avoid std:: prefixes

struct Job { int id, at, bt, ct, wt, tat; };

/* ---------- helper: spacing rule (3 blanks for 1-digit, 2 for 2-digit)
   if previous value was single-digit and current is double-digit,
   still print 3 blanks so all digits stay in their columns.            */
auto pad = [](int prev,int cur){
    if (prev<10 && cur>=10) cout<<"   "<<cur;
    else if (prev>=10 && cur<10) cout<<"  "<<cur;
    else cout<<(cur<10? "   ":"  ")<<cur;
    return cur;
};

int main() {
    /* static workload: id, arrival, burst ---------------------------- */
    vector<Job> job = {{1,0,5},{2,1,3},{3,2,8},{4,3,6}};

    /* -------- non-pre-emptive Shortest-Job-First scheduling --------- */
    int clk = 0, doneCnt = 0;
    vector<Job> done;
    vector<int>  used(job.size(),0);

    while (doneCnt < (int)job.size()) {
        int idx = -1, minBt = 1e9;
        for (int i=0;i<(int)job.size();++i)
            if (!used[i] && job[i].at <= clk && job[i].bt < minBt)
                minBt = job[i].bt, idx = i;

        if (idx == -1) { ++clk; continue; }     // CPU idle
        Job &j = job[idx];
        j.ct  = clk + j.bt;
        j.tat = j.ct - j.at;
        j.wt  = j.tat - j.bt;
        clk   = j.ct;
        used[idx] = 1;  done.push_back(j); ++doneCnt;
    }

    /* -------------------- results table ---------------------------- */
    cout << "Job  AT  BT  CT  WT TAT\n";
    double totalWT=0, totalTAT=0;
    for (auto &j:done){
        int p=-1;
        cout << 'P'<<j.id;
        p=pad(p,j.at); p=pad(p,j.bt); p=pad(p,j.ct); p=pad(p,j.wt);
        pad(p,j.tat); cout<<'\n';

        totalWT  += j.wt;
        totalTAT += j.tat;
    }

    cout << "\nAverage Waiting Time = "  << totalWT / done.size();
    cout << "\nAverage Turnaround Time = " 
         << totalTAT / done.size() << "\n";
    /* --------------------- Gantt chart ----------------------------- */
    cout << "\nGantt Chart:\n ";
    for (auto &j:done){ for(int i=0;i<j.bt;++i) cout<<"--"; cout<<' '; }

    cout << "\n|";
    for (auto &j:done){
        for(int i=0;i<j.bt-1;++i) cout<<' ';
        cout << 'P'<<j.id;
        for(int i=0;i<j.bt-1;++i) cout<<' ';
        cout<<'|';
    }

    cout << "\n ";
    for (auto &j:done){ for(int i=0;i<j.bt;++i) cout<<"--"; cout<<' '; }
    cout << '\n';

    int t=0;                        // time labels
    cout<<t;
    for (auto &j:done){
        t+=j.bt;
        for(int i=0;i<j.bt*2-1;++i) cout<<' ';
        cout<<t;
    }
    cout<<'\n';
}
