
#include<iostream>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>

using namespace std;

int main() {

    int s;
    char msg[100];

    // Create the socket
    s = socket(AF_INET, SOCK_DGRAM, 0);

    // Define Server Address
    sockaddr_in a, client;
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = INADDR_ANY;

    // Bind function
    bind(s, (sockaddr*)&a, sizeof(a));

    // Receive message from client
    socklen_t len = sizeof(client);

    recvfrom(s, msg, 100, 0, (sockaddr*)&client, &len);

    cout<<"Client: "<<msg<<endl;

    // Send message to client
    sendto(s, "Hello Client", 13, 0, (sockaddr*)&client, len);

    close(s);

    return 0;
}
