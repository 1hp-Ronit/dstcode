#include <iostream>
using namespace std;

// helper to display the matrix repr

void displayTriplet(int t[][3])
{
    int total_values = t[0][2];

    for (int i = 0; i <= total_values; i++)
    {
        cout << t[i][0] << "\t" << t[i][1] << "\t" << t[i][2];
        if (i == 0)
            cout << "<- header elements";
        cout << "\n";
    }
    cout << "\n";
}

// Transpose

void transpose(int A[][3], int result[][3])
{
    int rows = A[0][0];
    int columns = A[0][1];
    int vals = A[0][2];

    // swaps rows and columns in header

    result[0][0] = columns;
    result[0][1] = rows;
    result[0][2] = vals;

    // current row in result table
    int k = 1;
    for (int col = 0; col < columns; col++)
    {
        for (int i = 1; i <= vals; i++)
        {
            if (A[i][1] == col)
            {
                result[k][0] = A[i][1];
                result[k][1] = A[i][0];
                result[k][2] = A[i][2];
                k++;
            }
        }
    }
}

// Addition of matrices

void addMatrices(int A[][3], int B[][3], int result[][3])
{
    if (A[0][0] != B[0][0] || A[0][1] != B[0][1])
    {
        cout << "Dimensions donot match! Cant perform addition";
        return;
    }

    result[0][0] = A[0][0];
    result[0][1] = A[0][1];

    int i = 1;
    int j = 1;
    int k = 1;

    int termsA = A[0][2];
    int termsB = B[0][2];

    while (i <= termsA && j <= termsB)
    {
        if (A[i][0] < B[j][0] || A[i][0] == B[j][0] && A[i][1] < B[j][1])
        {
            result[k][0] = A[i][0];
            result[k][1] = A[i][1];
            result[k][2] = A[i][2];
            i++;
            k++;
        }
        else if (A[i][0] > B[j][0] || A[i][0] == B[j][0] && A[i][1] > B[j][1])
        {
            result[k][0] = B[j][0];
            result[k][1] = B[j][1];
            result[k][2] = B[j][2];
            j++;
            k++;
        }
        else
        {
            int sum = A[i][2] + B[j][2];
            if (sum != 0)
            {
                result[k][0] = A[i][0];
                result[k][1] = A[i][1];
                result[k][2] = sum;
                k++;
            }
            i++;
            j++;
        }
       
        result[0][2] = k - 1;
    }
     while (i <= termsA)
        {
            result[k][0] = A[i][0];
            result[k][1] = A[i][1];
            result[k][2] = A[i][2];
            i++;
            k++;
        }

        // Copy any leftover rows from B
        while (j <= termsB)
        {
            result[k][0] = B[j][0];
            result[k][1] = B[j][1];
            result[k][2] = B[j][2];
            j++;
            k++;
        }
}

int main() {
    // Matrix A (4x4 with 4 non-zero elements)
    int A[20][3] = {
        {4, 4, 4}, // Header
        {0, 2, 5},
        {1, 0, 8},
        {2, 3, 3},
        {3, 1, 6}
    };

    // Matrix B (4x4 with 3 non-zero elements)
    int B[20][3] = {
        {4, 4, 3}, // Header
        {0, 2, 10}, // Overlaps with A at (0,2)
        {1, 2, 4},
        {3, 1, 2}   // Overlaps with A at (3,1)
    };

    int transResult[20][3];
    int sumResult[20][3];

    cout << "--- Matrix A (Triplet) ---\n";
    displayTriplet(A);

    cout << "--- Matrix B (Triplet) ---\n";
    displayTriplet(B);

    cout << "--- Transpose of Matrix A ---\n";
    transpose(A, transResult);
    displayTriplet(transResult);

    cout << "--- Addition (A + B) ---\n";
    addMatrices(A, B, sumResult);
    displayTriplet(sumResult);

    return 0;
}