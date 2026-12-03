#include<iostream>
#include<algorithm>
#include<queue>

using namespace std;

int main(){
    
    int n,tq;
    bool added[20]={false};
    int pid[20],at[20],bt[20],ct[20],rem[20],tat[20],wt[20];
   
    cout<<"Enter no process:";
    cin>>n;

    for(int i=0;i<n;i++){
        pid[i]=i+1;
        cout<<"Enter at and bt:"<<pid[i]<<":";
        cin>>at[i]>>bt[i];
        rem[i]=bt[i];
    }

    cout<<"Enter tq:";
    cin>>tq;

    // Sort according to arrival time
for(int i=0;i<n-1;i++){
    for(int j=i+1;j<n;j++){
        if(at[i]>at[j]){
            swap(at[i],at[j]);
            swap(bt[i],bt[j]);
            swap(pid[i],pid[j]);
            swap(rem[i],rem[j]);
        }
    }
}

    int time=0;
    int count=0;

    queue<int>q;

    while(count<n){

    for(int i=0;i<n;i++){
        if(!added[i] && at[i]<=time){
            q.push(i);
            added[i]=true;
        }
    }
    
    if(q.empty()){
        time++;
        continue;
    }

    int i=q.front();
    q.pop();

    if(rem[i]>tq){
        time=time+tq;
        rem[i]=rem[i]-tq;
    }
    else{
        time=time+rem[i];
        rem[i]=0;
        ct[i]=time;
        count++;
    }
    
    for(int j=0;j<n;j++){
        if(!added[j] && at[j]<=time){
            q.push(j);
            added[j]=true;
        }
    }
    if(rem[i]>0){
        q.push(i);
    }
}

 // Calculate TAT and WT
    float totalWT = 0, totalTAT = 0;

    cout << "\nP\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        totalWT += wt[i];
        totalTAT += tat[i];

        cout << "P" << pid[i]<< "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage WT = " << totalWT/n;
    cout << "\nAverage TAT = " << totalTAT/n;

    return 0;
}