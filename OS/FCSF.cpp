#include<iostream>
#include<algorithm>
using namespace std;

int main(){
    int n;
    int pid[20],at[20],bt[20],ct[20],tat[20],wt[20];

    cout<<"Enter number of processes:";
    cin>>n;

    for(int i=0;i<n;i++){
        pid[i]=i+1;
        cout<<"Enter AT and BT for P"<<pid[i]<<":";
        cin>>at[i]>>bt[i];
    }

    for(int i=0;i<n-1;i++){
        for(int j=i+1;j<n;j++){
            if(at[i]>at[j]){
                swap(at[i],at[j]);
                swap(bt[i],bt[j]);
                swap(pid[i],pid[j]);
            }
        }
    }

    int time=0;
    float totalwt=0,totaltat=0;

    for(int i=0;i<n;i++){
        if(time<at[i]){
            time=at[i];
        }
        
            time=time+bt[i];
            ct[i]=time;

            tat[i]=ct[i]-at[i];
            wt[i]=tat[i]-bt[i];
           
            totalwt+=wt[i];
            totaltat+=tat[i];
    }
        cout<<"\nP\tAT\tBT\tCT\tTAT\tWT\n";

        for(int i=0;i<n;i++){
            cout<<"p"<<pid[i]<<"\t"<<at[i]<<"\t"<<bt[i]<<"\t"<<ct[i]<<"\t"<<tat[i]<<"\t"<<wt[i]<<endl;
        }
        cout<<"\nAverage WT="<<totalwt/n<<endl;
        cout<<"Average TAT="<<totaltat/n<<endl;
     return 0;
    }
    