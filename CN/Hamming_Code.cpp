#include <iostream>
#include <vector>
using namespace std;

int main() {
    string data;

    cout << "Enter data bits: ";
    cin >> data;

    int m = data.length();
    int r = 0;

    while ((1 << r) < (m + r + 1))
        r++;

    int n = m + r;

    vector<int> code(n + 1);

    int j = 0;

    // Place data bits
    for (int i = 1; i <= n; i++) {
        if ((i & (i - 1)) == 0)
            code[i] = 0; // parity position
        else
            code[i] = data[j++] - '0';
    }

    // Calculate parity bits
    for (int p = 1; p <= n; p *= 2) {
        int parity = 0;
        for (int i = 1; i <= n; i++) {
            if (i & p)
                parity ^= code[i];
        }
        code[p] = parity;
    }


    cout << "Generated Hamming Code: ";
    for (int i = 1; i <= n; i++)
        cout << code[i];
    cout << endl;


    string received;
    cout << "Enter received code: ";
    cin >> received;


    int errorPos = 0;

    for (int p = 1; p <= n; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= n; i++) {
            if (i & p)
                parity ^= (received[i - 1] - '0');
        }

        if (parity)
            errorPos += p;
    }

    if (errorPos == 0) {
        cout << "No error detected." << endl;
    } else {
        cout << "Error detected at position: " << errorPos << endl;

        if (received[errorPos - 1] == '0')
            received[errorPos - 1] = '1';
        else
            received[errorPos - 1] = '0';

        cout << "Corrected code: " << received << endl;
    }

    return 0;
}
