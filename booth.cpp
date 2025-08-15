#include <iostream>
#include <bitset>

using namespace std;

// Function to perform 2's complement of a 4-bit number
int twosComplement4(int value)
{
    return (~value + 1) & 0b1111;
}

int main()
{
    int M, Q;

    // Input multiplicand M (-8 to 7)
    do
    {
        cout << "Enter multiplicand (M) in decimal (-8 to 7): ";
        cin >> M;
        if (M < -8 || M > 7)
            cout << "Invalid input! Please enter a number between -8 and 7.\n";
    } while (M < -8 || M > 7);

    // Input multiplier Q (-8 to 7)
    do
    {
        cout << "Enter multiplier (Q) in decimal (-8 to 7): ";
        cin >> Q;
        if (Q < -8 || Q > 7)
            cout << "Invalid input! Please enter a number between -8 and 7.\n";
    } while (Q < -8 || Q > 7);

    // Convert to 4-bit two's complement if negative
    if (M < 0)
        M = (1 << 4) + M;
    if (Q < 0)
        Q = (1 << 4) + Q;

    int A = 0;
    int Q_1 = 0;
    int count = 4;

    cout << "\nInitial -> A: " << bitset<4>(A)
         << ", Q: " << bitset<4>(Q)
         << ", Q-1: " << Q_1
         << ", M: " << bitset<4>(M) << "\n";

    while (count > 0)
    {
        int Q0 = Q & 1;

        // Case 01: A = A + M
        if (Q0 == 0 && Q_1 == 1)
        {
            A = (A + M) & 0b1111;
            cout << "A = A + M: " << bitset<4>(A) << "\n";
        }

        // Case 10: A = A - M (A + 2's complement of M)
        else if (Q0 == 1 && Q_1 == 0)
        {
            int M_neg = twosComplement4(M);
            A = (A + M_neg) & 0b1111;
            cout << "A = A - M (using 2's complement): " << bitset<4>(A) << "\n";
        }

        // Arithmetic Right Shift of A-Q-Q_1
        int combined = (A << 5) | (Q << 1) | Q_1;
        int msb = (combined >> 8) & 1; // Preserve sign bit
        combined = (combined >> 1) | (msb << 8);

        A = (combined >> 5) & 0b1111;
        Q = (combined >> 1) & 0b1111;
        Q_1 = combined & 1;

        count--;

        cout << "After shift -> A: " << bitset<4>(A)
             << ", Q: " << bitset<4>(Q)
             << ", Q-1: " << Q_1
             << ", Count: " << count << "\n";
    }

    // Final product = A:Q
    int product = (A << 4) | Q;

    // Convert to signed 8-bit result
    int result;
    if (product & (1 << 7))
        result = product - (1 << 8);
    else
        result = product;

    cout << "\nFinal Binary Result: " << bitset<8>(product) << "\n";
    cout << "Final Decimal Result: " << result << "\n";

    return 0;
}
