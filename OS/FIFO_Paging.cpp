
#include<iostream>
using namespace std;

int main()
{
    int pages[50], frame[10];
    int n, f;
    int faults = 0, hits = 0;
    int pointer = 0, found;

    cout << "Enter number of pages: ";
    cin >> n;

    if(n < 1 || n > 50)
    {
        cout << "Invalid number of pages";
        return 0;
    }

    cout << "Enter page reference string: ";
    for(int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> f;

    if(f < 1 || f > 10)
    {
        cout << "Invalid number of frames";
        return 0;
    }

    for(int i = 0; i < f; i++)
        frame[i] = -1;

    for(int i = 0; i < n; i++)
    {
        found = 0;

        // Check page is present
        for(int j = 0; j < f; j++)
        {
            if(frame[j] == pages[i])
            {
                found = 1;
                hits++;
                break;
            }
        }

        // Page fault
        if(found == 0)
        {
            faults++;

            frame[pointer] = pages[i];
            pointer = (pointer + 1) % f;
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
