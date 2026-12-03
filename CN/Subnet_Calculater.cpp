
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

int main()
{
    string ip;
    int a, b, c, d, prefix;

    cout << "Enter IP Address: ";
    cin >> ip;

    cout << "Enter CIDR Prefix: ";
    cin >> prefix;

    char dot1, dot2, dot3;
    stringstream ss(ip);

    //INPUT VALIDATION

    if (!(ss >> a >> dot1 >> b >> dot2 >> c >> dot3 >> d) ||
        dot1 != '.' || dot2 != '.' || dot3 != '.' || ss.peek() != EOF)
    {
        cout << "Invalid IP Address";
        return 0;
    }


    if (a < 0 || a > 255 || b < 0 || b > 255 ||
        c < 0 || c > 255 || d < 0 || d > 255 ||
        prefix < 0 || prefix > 30)
    {
        cout << "Invalid IP Address or CIDR Prefix";
        return 0;
    }



    // Convert IP into one number
    unsigned int ipnum = ((unsigned int)a << 24) |
                         ((unsigned int)b << 16) |
                         ((unsigned int)c << 8) | d;

    // Calculate Subnet Mask
    unsigned int mask = (prefix == 0) ? 0 :
                        (0xFFFFFFFFu << (32 - prefix));

    // Calculate Network and Broadcast
    unsigned int network = ipnum & mask;
    unsigned int broadcast = network | (~mask);

    // Calculate Total and Usable Hosts
    unsigned long long total = 1ULL << (32 - prefix);
    unsigned long long usable = total - 2;

    unsigned int first = network + 1;
    unsigned int last = broadcast - 1;

    // Display Subnet Mask
    cout << "\nSubnet Mask: ";
    cout << ((mask >> 24) & 255) << ".";
    cout << ((mask >> 16) & 255) << ".";
    cout << ((mask >> 8) & 255) << ".";
    cout << (mask & 255);

    // Display Network Address
    cout << "\nNetwork Address: ";
    cout << ((network >> 24) & 255) << ".";
    cout << ((network >> 16) & 255) << ".";
    cout << ((network >> 8) & 255) << ".";
    cout << (network & 255);

    // Display Broadcast Address
    cout << "\nBroadcast Address: ";
    cout << ((broadcast >> 24) & 255) << ".";
    cout << ((broadcast >> 16) & 255) << ".";
    cout << ((broadcast >> 8) & 255) << ".";
    cout << (broadcast & 255);

    // Display First Usable IP
    cout << "\nFirst Usable IP: ";
    cout << ((first >> 24) & 255) << ".";
    cout << ((first >> 16) & 255) << ".";
    cout << ((first >> 8) & 255) << ".";
    cout << (first & 255);

    // Display Last Usable IP
    cout << "\nLast Usable IP: ";
    cout << ((last >> 24) & 255) << ".";
    cout << ((last >> 16) & 255) << ".";
    cout << ((last >> 8) & 255) << ".";
    cout << (last & 255);

    cout << "\nTotal IP Addresses: " << total;
    cout << "\nUsable Hosts: " << usable << endl;

    return 0;
}
