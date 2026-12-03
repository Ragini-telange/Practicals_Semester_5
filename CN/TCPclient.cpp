
#include<iostream>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
using namespace std;

int main()
{
    int c;
    char msg[100];

    c = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a;
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(c,(sockaddr*)&a, sizeof(a));

    send(c, "Hello Server", 13, 0);

    recv(c, msg, 100, 0);
    cout<<"Server: "<<msg<<endl;

    close(c);

    return 0;
}
