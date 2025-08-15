#include <iostream>
#include <bitset>
#include <cmath>
using namespace std;

int main()
{
    int dividend, divisor;

    // Take user input
    cout << "Enter Dividend (Q): ";
    cin >> dividend;

    cout << "Enter Divisor (M): ";
    cin >> divisor;

    // Determine the number of bits required to represent the dividend
    int n = (int)log2(dividend) + 1;

    int A = 0;
    int Q = dividend;
    int M = divisor;

    cout << "\nInitial values:\n";
    cout << "A = " << A << ", Q = " << Q << ", M = " << M << ", n = " << n << endl;

    for (int step = 0; step < n; ++step)
    {
        cout << "\nStep " << step + 1 << ":" << endl;

        // Shift A and Q left together
        A = (A << 1) | ((Q >> (n - 1)) & 1);
        Q = (Q << 1) & ((1 << n) - 1); // Keep Q within n bits

        cout << "After shift left: A = " << A << ", Q = " << Q << endl;

        // A = A - M
        A = A - M;
        cout << "After A = A - M: A = " << A << endl;

        if (A < 0)
        {
            // Unsuccessful step: Q0 = 0 and restore A
            Q = Q & (~1); // Set LSB to 0
            A = A + M;    // Restore A
            cout << "A < 0 --> Restore A = A + M: A = " << A << ", Q0 = 0" << endl;
        }
        else
        {
            // Successful step: Q0 = 1
            Q = Q | 1; // Set LSB to 1
            cout << "A >= 0 --> Q0 = 1: Q = " << Q << endl;
        }
    }

    // Final result
    cout << "\nFinal Result:" << endl;
    cout << "Quotient (Q): " << Q << " (" << bitset<8>(Q) << ")" << endl;
    cout << "Remainder (A): " << A << " (" << bitset<8>(A) << ")" << endl;

    return 0;
}
