#include <iostream>
#include <queue>
#include <vector>
using namespace std;
struct Job { int id, at, bt, ct, wt, tat; };

int main() {
    std::queue<Job> q;                     // static FCFS workload
    q.push({1,0,5}); q.push({2,1,3});
    q.push({3,2,8}); q.push({4,3,6});

    int clk = 0; std::vector<Job> done;
    while (!q.empty()) {                   // FCFS execution order
        Job j = q.front(); q.pop();
        if (clk < j.at) clk = j.at;        // CPU idle gap
        j.ct  = clk + j.bt;
        j.tat = j.ct - j.at;
        j.wt  = j.tat - j.bt;
        clk   = j.ct;
        done.push_back(j);
    }

 
    auto pad = [](int prev,int cur){   
        if (prev<10 && cur>=10)       
           std::cout<<"   "<<cur;
        else if (prev>=10 && cur<10)  
           std::cout<<"  "<<cur;
        else                          
           std::cout<<(cur<10? "   ":"  ")<<cur;
        return cur;
    };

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

    /* ----- ASCII Gantt chart ----- */
    std::cout << "\nGantt Chart:\n ";
    for (auto &j:done){ for(int i=0;i<j.bt;++i) std::cout<<"--"; std::cout<<' '; }

    std::cout << "\n|";
    for (auto &j:done){
        for(int i=0;i<j.bt-1;++i) std::cout<<' ';
        std::cout << 'P'<<j.id;
        for(int i=0;i<j.bt-1;++i) std::cout<<' ';
        std::cout<<'|';
    }

    std::cout << "\n ";
    for (auto &j:done){ for(int i=0;i<j.bt;++i) std::cout<<"--"; std::cout<<' '; }
    std::cout<<'\n';

    int time=0;
    std::cout<<time;
    for (auto &j:done){
        time+=j.bt;
        for(int i=0;i<j.bt*2-1;++i) std::cout<<' ';
        std::cout<<time;
    }
    std::cout<<'\n';
}
