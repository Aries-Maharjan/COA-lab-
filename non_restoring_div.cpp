#include <iostream>
#include <cmath>
#include <bitset>
using namespace std;

int main()
{
    int dividend, divisor;

    // Input from user
    cout << "Enter Dividend (Q): ";
    cin >> dividend;

    cout << "Enter Divisor (M): ";
    cin >> divisor;

    // Calculate number of bits required
    int n = (int)log2(dividend) + 1;

    // Initialize registers
    int A = 0;
    int Q = dividend;
    int M = divisor;

    string operation = "sub"; // start with subtraction

    cout << "\nInitial Values:\n";
    cout << "A = " << A << ", Q = " << Q << ", M = " << M << ", n = " << n << endl;

    for (int step = 0; step < n; ++step)
    {
        cout << "\nStep " << step + 1 << ":" << endl;

        // Shift A and Q left together (like A:Q << 1)
        A = (A << 1) | ((Q >> (n - 1)) & 1);
        Q = (Q << 1) & ((1 << n) - 1); // keep Q within n bits

        cout << "After shift left: A = " << A << ", Q = " << Q << endl;

        // Perform subtraction or addition
        if (operation == "sub")
        {
            A = A - M;
            cout << "Operation: A = A - M --> A = " << A << endl;
        }
        else
        {
            A = A + M;
            cout << "Operation: A = A + M --> A = " << A << endl;
        }

        // Decide next operation and set Q0 bit
        if (A < 0)
        {
            Q = Q & ~1; // Set Q0 = 0
            operation = "add";
            cout << "A < 0 --> Q0 = 0, Next Operation = ADD" << endl;
        }
        else
        {
            Q = Q | 1; // Set Q0 = 1
            operation = "sub";
            cout << "A >= 0 --> Q0 = 1, Next Operation = SUB" << endl;
        }
    }

    // Final correction if A is negative
    if (A < 0)
    {
        A = A + M;
        cout << "\nFinal correction (A was negative): A = A + M → A = " << A << endl;
    }

    // Final Result
    cout << "\nFinal Result:" << endl;
    cout << "Quotient (Q): " << Q << " (" << bitset<8>(Q) << ")" << endl;
    cout << "Remainder (A): " << A << " (" << bitset<8>(A) << ")" << endl;

    return 0;
}
