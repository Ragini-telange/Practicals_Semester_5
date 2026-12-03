#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
#include<cstring>

using namespace std;

int main(){
    int p1[2],p2[2];
    char msg1[100],msg2[100],buffer[100];

    pipe(p1);
    pipe(p2);

    cout<<"Enter message for parent:";
    cin.getline(msg1,100);

    cout<<"Enter message for child:";
    cin.getline(msg2,100);

    pid_t pid=fork();

    if(pid==0){
        close(p1[0]);
        close(p2[1]);

        write(p1[1],msg1,strlen(msg1)+1);

        cout<<"\n child :message send to parent]\n";

        read(p2[0],buffer,sizeof(buffer));

        cout<<"child received:"<<buffer<<endl;

        close(p1[1]);
        close(p2[0]);
    }

    else if(pid>0){

        close(p1[1]);
        close(p2[0]);

        read(p1[0],buffer,sizeof(buffer));

        cout<<"\nparent received:"<<buffer<<endl;

        write(p2[1],msg2,strlen(msg2)+1);

        cout<<"parent :message send to child\n";

        close(p1[0]);
        close(p2[1]);

        wait(NULL);

    }

    else{
        cout<<"fork failed"<<endl;
        return 1;
    }

    return 0;

}