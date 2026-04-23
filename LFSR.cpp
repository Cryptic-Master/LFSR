#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

int main() {
    int choice;
    cout << "Choose input method:" << endl;
    cout << "1. Tap positions" << endl;
    cout << "2. Coefficients" << endl;
    cout << "Enter choice: ";
    cin >> choice;
    int n;
    cout << "Enter number of flip-flops: ";
    cin >> n;
    string seed;
    cout << "Enter initial vector: ";
    cin >> seed;
    vector<int> state(n);
    for (int i = 0; i < n; i++) {
        state[i] = seed[i] - '0';
    }
    vector<int> coeffs(n, 0);
    if (choice == 1) {
        cout << "Enter tap positions: ";
        int tap;
        for (int i = 0; i < n; i++) {
            cin >> tap;
            if (tap < n) {
                coeffs[tap] = 1;
            }
        }
    } else {
        cout << "Enter coefficients: ";
        string coeffStr;
        cin >> coeffStr;
        for (int i = 0; i < n; i++) {
            coeffs[i] = coeffStr[i] - '0';
        }
    }
    cout << "\nStep | Current | Output | Feedback | Next" << endl;
    cout << "-------------------------------------------" << endl;
    vector<int> keystream;
    int totalSteps = pow(2, n) - 1;

    for (int step = 0; step < totalSteps; step++) {
        string currentStr = "";
        for (int i = 0; i < n; i++) {
            currentStr += to_string(state[i]);
        }
        int outputBit = state[n - 1];

        int feedback = 0;
        for (int i = 0; i < n; i++) {
            feedback = feedback ^ (state[i] & coeffs[i]);
        }
        vector<int> nextState(n);
        nextState[0] = feedback;
        for (int i = 1; i < n; i++) {
            nextState[i] = state[i - 1];
        }
        string nextStr = "";
        for (int i = 0; i < n; i++) {
            nextStr += to_string(nextState[i]);
        }
        cout << step << " | " << currentStr << " | "
             << outputBit << " | " << feedback << " | "
             << nextStr << endl;

        keystream.push_back(outputBit);
        state = nextState;
    }
    cout << "\n========================================" << endl;
    cout << "        GENERATED KEYSTREAM" << endl;
    cout << "========================================" << endl;

    cout << "\nKeystream bits: ";
    for (int bit : keystream) {
        cout << bit;
    }
    cout << endl;
    if (keystream.size() >= 8) {
        cout << "\nAs bytes (hex): ";
        for (size_t i = 0; i < keystream.size(); i += 8) {
            int byteValue = 0;
            for (int j = 0; j < 8 && i + j < keystream.size(); j++) {
                byteValue = (byteValue << 1) | keystream[i + j];
            }
            cout << byteValue << " ";
        }
        cout << endl;
    }
    return 0;
}