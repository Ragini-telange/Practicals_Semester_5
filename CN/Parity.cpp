#include <iostream> 
#include <string> 
using namespace std; 
 
int main() 
{ 
    string data, received; 
 
    cout << "Enter data bits: "; 
    cin >> data; 
 
    // Calculate even parity bit 
    int ones = 0; 
    for (int i = 0; i < data.length(); i++) 
    { 
        if (data[i] == '1') 
        { 
            ones++; 
        } 
    } 
    int parityBit = ones % 2;
    string transmittedData = data + char('0' + parityBit); 
    cout << "Parity bit: " << parityBit << endl; 
    cout << "Transmitted data: " << transmittedData << endl; 

    cout << "Enter received data: "; 
    cin >> received; 
    
    // Check parity 
    ones = 0; 
    for (int i = 0; i < received.length(); i++) 
    { 
        if (received[i] == '1') 
        { 
            ones++; 
        } 
    } 
    if (ones % 2 == 0) 
    { 
        cout << "No error detected." << endl; 
    } 
    else 
    { 
        cout << "Single-bit error detected." << endl; 
    } 
    return 0; 
} 
