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

        cout<<"\nEnter frame number where error occurs (0 for no error): ";
        cin>>error;

        if(error==0)
        {
            cout<<"All frames acknowledged successfully"<<endl;
            i=i+ws;
        }
        else
        {
            cout<<"Frame "<<error<<" lost!"<<endl;
            cout<<"Go Back and retransmit from Frame "<<error<<endl;

            i=error;
        }
    }
    cout<<"\nAll frames sent successfully!";

    return 0;
}
