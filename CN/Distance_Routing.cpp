
#include<iostream>
using namespace std;

int main()
{
    int n, cost[10][10];
    int dist[10];

    cout<<"Enter the number of routers: ";
    cin>>n;

    cout<<"Enter the cost matrix (999 for no connection):\n";

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            cin>>cost[i][j];
        }
    }

    int source;

    cout<<"Enter source router (0 to "<<n-1<<"): ";
    cin>>source;

    for(int i=0;i<n;i++)
    {
        dist[i]=999;
    }

    dist[source]=0;

    // Bellman-Ford Algorithm

    for(int k=1;k<n;k++)
    {
        for(int i=0;i<n;i++)
        {
            for(int j=0;j<n;j++)
            {
                if(cost[i][j]!=999 && dist[i]!=999 &&
                   dist[i]+cost[i][j]<dist[j])
                {
                    dist[j]=dist[i]+cost[i][j];
                }
            }
        }
    }

    cout<<"\nShortest distances from Router "<<source<<":\n";

    for(int i=0;i<n;i++)
    {
        cout<<"Router "<<i<<" = "<<dist[i]<<endl;
    }

    return 0;
}
