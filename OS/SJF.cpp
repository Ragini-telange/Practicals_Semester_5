#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int main(){
    
    int n;
    int pid[20],at[20],bt[20],ct[20],tat[20],wt[20];
    bool completed[20]={false};

    cout<<"Enter no process:";
    cin>>n;

    for(int i=0;i<n;i++){
        pid[i]=i+1;
        cout<<"enter at and bt:"<<pid[i]<<":";
        cin>>at[i]>>bt[i];
    }

    int time=0,count=0;
    int totalwt=0;
    int totaltat=0;
    
    while(count<n){
        int shortest=-1;
        for(int i=0;i<n;i++){
            if(!completed[i] && at[i]<=time){
                if(shortest==-1 || bt[i]<bt[shortest]){
                    shortest=i;
                }
            }
        }
        
        if(shortest==-1){
            time++;
        }
        else{
            time=time+bt[shortest];
            ct[shortest]=time;

            tat[shortest]=ct[shortest]-at[shortest];
            wt[shortest]=tat[shortest]-bt[shortest];

            totaltat+=tat[shortest];
            totalwt+=wt[shortest];

            completed[shortest]=true;
            count++;

        }
    }
        cout<<"p\tat\tbt\tct\ttat\twt"<<endl;
        for(int i=0;i<n;i++){
            cout<<"P"<<pid[i]<<"\t"
    <<at[i]<<"\t"
    <<bt[i]<<"\t"
    <<ct[i]<<"\t"
    <<tat[i]<<"\t"
    <<wt[i]<<endl;
        }
        cout<<"averagetat:"<<totaltat/n<<endl;
        cout<<"averagewt:"<<totalwt/n<<endl;
    return 0;
   
    
}