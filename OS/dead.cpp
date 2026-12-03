#include <iostream>
using namespace std;

int n, m;
int alloc[10][10], maxm[10][10], need[10][10], avail[10];

void safety()
{
    int work[10], finish[10] = {0};
    int count = 0, safe[10];

    for(int j = 0; j < m; j++){
        work[j] = avail[j];
    }

    while(count < n)
    {
        int found = 0;
        for(int i = 0; i < n; i++)
        {
            if(finish[i] == 0){

                int j;
                for(j = 0; j < m; j++){
                    if(need[i][j] > work[j])
                        break;
                }

                if(j == m)
                {
                    for(int k = 0; k < m; k++){
                        work[k] += alloc[i][k];
                    }

                    safe[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if(found == 0){
            break;
        }
    }

    if(count == n)
    {
        cout << "SAFE STATE\nSequence: ";
        for(int i = 0; i < n; i++)
            cout << "P" << safe[i] << " ";
    }
    else{
        cout << "UNSAFE STATE";
    }
}

int main()
{
    cout << "Enter processes and resources: ";
    cin >> n >> m;

    cout << "Enter Allocation Matrix:\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "Enter Max Matrix:\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            cin >> maxm[i][j];

    cout << "Enter Available:\n";
    for(int j = 0; j < m; j++)
        cin >> avail[j];

    // Calculate Need
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            need[i][j] = maxm[i][j] - alloc[i][j];

    cout << "\nInitial State:\n";
    safety();

    // Increase resources
    cout << "\nEnter resources to increase:\n";
    for(int j = 0; j < m; j++)
    {
        int x;
        cin >> x;
        if(x < 0) {
            cout << "Invalid increase";
            return 0;
        }
        avail[j] += x;
    }

    cout << "\nAfter Increasing:\n";
    safety();

    // Decrease resources
    cout << "\nEnter resources to decrease:\n";
    for(int j = 0; j < m; j++)
        cin >> avail[j];

    cout << "\nAfter Decreasing:\n";
    safety();

    return 0;
}
