#include<iostream>
using namespace std;

int main()
{
    int n, ws, error;

    cout<<"Enter total number of frames: ";
    cin>>n;

    cout<<"Enter window size: ";
    cin>>ws;

    int i=1;

    while(i<=n)
    {
        cout<<"\nSending frames: ";

        for(int j=i; j<i+ws && j<=n; j++)
        {
            cout<<j<<" ";
        }

        cout<<"\nEnter lost frame number (0 for no error): ";
        cin>>error;

        if(error==0)
        {
            cout<<"All frames received successfully"<<endl;
            i=i+ws;
        }
        else
        {
            cout<<"Frame "<<error<<" lost!"<<endl;
            cout<<"Retransmitting only Frame "<<error<<endl;

            cout<<"Enter ACK (1 for received): ";
            int ack;
            cin>>ack;

            if(ack==1)
            {
                cout<<"Frame "<<error<<" received successfully"<<endl;
                i=i+ws;
            }
            else
            {
                cout<<"Frame lost again! Retransmit it."<<endl;
                i=error;
            }
        }
    }

    cout<<"\nAll frames sent successfully!";

    return 0;
}