
#include<iostream>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
using namespace std;

int main()
{
    int s, c;
    char msg[100];

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a;
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 1);

    cout<<"Server waiting..."<<endl;
    c = accept(s, NULL, NULL);

    recv(c, msg, 100, 0);
    cout<<"Client: "<<msg<<endl;

    send(c, "Hello Client", 13, 0);

    close(c);
    close(s);

    return 0;
}
