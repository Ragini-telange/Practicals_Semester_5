
#include<iostream>
using namespace std;

int main(){
    int n,choice;
    int pid[20],at[20],bt[20],priority[20];
    int ct[20],tat[20],wt[20];
    bool completed[20];

    cout<<"Enter no process:";
    cin>>n;

    for(int i=0;i<n;i++){
        pid[i]=i+1;

        cout<<"Enter at and bt for P"<<pid[i]<<":";
        cin>>at[i]>>bt[i];

        cout<<"Enter priority for P"<<pid[i]<<":";
        cin>>priority[i];
    }

    do{

        cout<<"\n----- MENU -----";
        cout<<"\n1. SJF Scheduling";
        cout<<"\n2. Priority Scheduling";
        cout<<"\n3. Exit";
        cout<<"\nEnter choice:";
        cin>>choice;

        if(choice==1 || choice==2){

            for(int i=0;i<n;i++){
                completed[i]=false;
            }

            int time=0,count=0;
            int totalwt=0,totaltat=0;

            while(count<n){

                int shortest=-1;

                for(int i=0;i<n;i++){

                    if(!completed[i] && at[i]<=time){

                        if(shortest==-1){
                            shortest=i;
                        }
                        else if(choice==1 && bt[i]<bt[shortest]){
                            shortest=i;
                        }
                        else if(choice==2 && priority[i]<priority[shortest]){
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

                    totaltat=totaltat+tat[shortest];
                    totalwt=totalwt+wt[shortest];

                    completed[shortest]=true;
                    count++;
                }
            }

            cout<<"\nP\tAT\tBT\tPriority\tCT\tTAT\tWT\n";

            for(int i=0;i<n;i++){

                cout<<"P"<<pid[i]<<"\t"
                    <<at[i]<<"\t"
                    <<bt[i]<<"\t"
                    <<priority[i]<<"\t\t"
                    <<ct[i]<<"\t"
                    <<tat[i]<<"\t"
                    <<wt[i]<<endl;
            }

            cout<<"\nAverage TAT:"<< (float)totaltat/n;
            cout<<"\nAverage WT:"<< (float)totalwt/n<<endl;

        }

        else if(choice==3){
            cout<<"Exiting program...";
        }

        else{
            cout<<"Invalid choice!";
        }

    }while(choice!=3);

    return 0;
}
