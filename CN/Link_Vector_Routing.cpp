#include<iostream>
using namespace std;

int main() {

    int n;
    int cost[10][10];
    int dist[10], visited[10];

    cout<<"Enter the number of routers: ";
    cin>>n;

    cout<<"Enter the cost matrix (999 for no connection):\n";

    for(int i=0;i<n;i++) {
        for(int j=0;j<n;j++) {
            cin>>cost[i][j];
        }
    }

    int source;

    cout<<"Enter the source router (0 to "<<n-1<<"): ";
    cin>>source;

    for(int i=0;i<n;i++) {
        dist[i] = cost[source][i];
        visited[i] = 0;
    }

    dist[source] = 0;
    visited[source] = 1;

    // Dijkstra's Algorithm

    for(int count=1;count<n;count++) {

        int min = 999;
        int u = -1;

        for(int i=0;i<n;i++) {
            if(!visited[i] && dist[i]<min) {
                min = dist[i];
                u = i;
            }
        }

        if(u == -1)
            break;

        visited[u] = 1;

        for(int v=0;v<n;v++) {

            if(!visited[v] && cost[u][v]!=999 &&
               dist[u]+cost[u][v]<dist[v]) {

                dist[v] = dist[u]+cost[u][v];

            }
        }
    }

    cout<<"\nShortest distances from Router "<<source<<":\n";

    for(int i=0;i<n;i++) {
        cout<<"Router "<<i<<" = "<<dist[i]<<endl;
    }

    return 0;
}
