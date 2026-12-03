
#include<iostream>
using namespace std;

int main()
{
    int pages[50], frame[10];
    int n, f;
    int faults = 0, hits = 0;
    int found, replace;
    int farthest, next;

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
            int empty = -1;

            // Find empty frame
            for(int j = 0; j < f; j++)
            {
                if(frame[j] == -1)
                {
                    empty = j;
                    break;
                }
            }

            if(empty != -1)
            {
                frame[empty] = pages[i];
            }
            else
            {
                farthest = -1;
                replace = 0;

                // Find page used farthest in future
                for(int j = 0; j < f; j++)
                {
                    next = n + 1;

                    for(int k = i + 1; k < n; k++)
                    {
                        if(frame[j] == pages[k])
                        {
                            next = k;
                            break;
                        }
                    }

                    if(next > farthest)
                    {
                        farthest = next;
                        replace = j;
                    }
                }

                frame[replace] = pages[i];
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
