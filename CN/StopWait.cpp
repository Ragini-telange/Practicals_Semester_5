#include<iostream>
using namespace std;

int main()
{
    int n, ack;

    cout<<"Enter number of frames: ";
    cin>>n;

    if(n<=0)
    {
        cout<<"Invalid number of frames";
        return 0;
    }

    for(int i=1; i<=n; i++)
    {
        cout<<"\nSending Frame "<<i<<endl;

        while(true)
        {
            cout<<"Enter ACK (1 for received, 0 for lost): ";
            cin>>ack;

            if(ack==1)
            {
                cout<<"ACK received for Frame "<<i<<endl;
                cout<<"Frame "<<i<<" sent successfully"<<endl;
                break;
            }
            else if(ack==0)
            {
                cout<<"ACK not received!"<<endl;
                cout<<"Retransmitting Frame "<<i<<endl;
            }
            else
            {
                cout<<"Invalid ACK! Enter 0 or 1."<<endl;
            }
        }
    }

    cout<<"\nAll frames sent successfully!";

    return 0;
}