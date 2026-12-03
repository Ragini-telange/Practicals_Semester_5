
#include<iostream>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>

using namespace std;

int main() {

    int c;
    char msg[100];

    // Create the socket
    c = socket(AF_INET, SOCK_DGRAM, 0);

    // Define Server Address
    sockaddr_in a;
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send message to server
    sendto(c, "Hello Server", 13, 0, (sockaddr*)&a, sizeof(a));

    // Receive message from server
    socklen_t len = sizeof(a);

    recvfrom(c, msg, 100, 0, (sockaddr*)&a, &len);

    cout<<"Server: "<<msg<<endl;

    close(c);

    return 0;
}
