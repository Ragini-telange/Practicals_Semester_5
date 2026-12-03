#include<iostream>
using namespace std;

int main()
{
    int pages[50], frame[10], time[10];
    int n, f;
    int faults = 0, hits = 0;
    int found, replace;

    cout << "Enter number of pages: ";
    cin >> n;

    if(n < 1 || n > 50){
        cout << "Invalid number of pages";
        return 0;
    }

    cout << "Enter page reference string: ";
    for(int i = 0; i < n; i++){
        cin >> pages[i];
    }

    cout << "Enter number of frames: ";
    cin >> f;

    if(f < 1 || f > 10){
        cout << "Invalid number of frames";
        return 0;
    }

    for(int i = 0; i < f; i++){
        frame[i] = -1;
        time[i] = 0;
    }

    for(int i = 0; i < n; i++){
        found = 0;
        for(int j = 0; j < f; j++)
        {
            if(frame[j] == pages[i])
            {
                found = 1;
                hits++;

                time[j] = i + 1;
                break;
            }
        }

        // Page fault
        if(found == 0)
        {
            faults++;
            int empty = -1;

            // Find empty frame
            for(int j = 0; j < f; j++){

                if(frame[j] == -1)
                {
                    empty = j;
                    break;
                }
            }

            if(empty != -1){
                frame[empty] = pages[i];
                time[empty] = i + 1;
            }

            else{
                replace = 0;

                // Find least recently used page
                for(int j = 1; j < f; j++)
                {
                    if(time[j] < time[replace])
                        replace = j;
                }

                frame[replace] = pages[i];
                time[replace] = i + 1;
            }
        }

        cout << "\nPage " << pages[i] << " : ";

        for(int j = 0; j < f; j++)
        {
            if(frame[j] == -1)
                cout << "- ";
            else
                cout << frame[j] << " ";
        }

        if(found == 1)
            cout << "Hit";
        else
            cout << "Page Fault";
    }

    cout << "\n\nTotal Page Hits = " << hits;
    cout << "\nTotal Page Faults = " << faults;

    return 0;
}
