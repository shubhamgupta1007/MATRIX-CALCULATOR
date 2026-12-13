/*
 * INPUT FILE FORMAT (input.txt):
 * rowsA columnsA
 * elements of matrix A (row by row)
 * rowsB columnsB
 * elements of matrix B (row by row)
 */

#include <iostream>
#include <fstream>
using namespace std;

#define MAX 10

// Function to read matrix from file
void readMatrix(ifstream &fin, int A[MAX][MAX], int &r, int &c)
{
    fin >> r >> c;

    for(int i = 0; i < r; i++)
    {
        for(int j = 0; j < c; j++)
        {
            fin >> A[i][j];
        }
    }
}

// Function to display matrix
void display(int A[MAX][MAX], int r, int c)
{
    for(int i = 0; i < r; i++)
    {
        for(int j = 0; j < c; j++)
        {
            cout << A[i][j] << "\t";
        }
        cout << endl;
    }
}

// Function to save result in file
void saveResult(int R[MAX][MAX], int r, int c, string operation)
{
    ofstream fout("output.txt", ios::app);

    fout << "\nOperation: " << operation << endl;

    for(int i = 0; i < r; i++)
    {
        for(int j = 0; j < c; j++)
        {
            fout << R[i][j] << "\t";
        }
        fout << endl;
    }

    fout.close();
}

// Matrix Addition
void addition(int A[MAX][MAX], int B[MAX][MAX],
              int R[MAX][MAX], int r, int c)
{
    for(int i = 0; i < r; i++)
    {
        for(int j = 0; j < c; j++)
        {
            R[i][j] = A[i][j] + B[i][j];
        }
    }
}

// Matrix Subtraction
void subtraction(int A[MAX][MAX], int B[MAX][MAX],
                 int R[MAX][MAX], int r, int c)
{
    for(int i = 0; i < r; i++)
    {
        for(int j = 0; j < c; j++)
        {
            R[i][j] = A[i][j] - B[i][j];
        }
    }
}

// Matrix Multiplication
void multiplication(int A[MAX][MAX], int B[MAX][MAX],
                    int R[MAX][MAX], int r1, int c1, int c2)
{
    for(int i = 0; i < r1; i++)
    {
        for(int j = 0; j < c2; j++)
        {
            R[i][j] = 0;

            for(int k = 0; k < c1; k++)
            {
                R[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Matrix Transpose
void transpose(int A[MAX][MAX], int R[MAX][MAX], int r, int c)
{
    for(int i = 0; i < r; i++)
    {
        for(int j = 0; j < c; j++)
        {
            R[j][i] = A[i][j];
        }
    }
}

int main()
{
    int A[MAX][MAX], B[MAX][MAX], R[MAX][MAX];
    int r1, c1, r2, c2;
    int choice, matrixChoice;

    // Reading matrices from input file
    ifstream fin("input.txt");

    if(!fin)
    {
        cout << "Input file not found!";
        return 0;
    }

    readMatrix(fin, A, r1, c1);
    readMatrix(fin, B, r2, c2);

    fin.close();

    cout << "\nFirst Matrix:\n";
    display(A, r1, c1);

    cout << "\nSecond Matrix:\n";
    display(B, r2, c2);

    // Clearing previous output file
    ofstream clearFile("output.txt");
    clearFile << "MATRIX CALCULATOR RESULTS\n";
    clearFile.close();

    do
    {
        cout << "\n===== MATRIX CALCULATOR =====\n";
        cout << "1. Addition\n";
        cout << "2. Subtraction\n";
        cout << "3. Multiplication\n";
        cout << "4. Transpose\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                if(r1 == r2 && c1 == c2)
                {
                    addition(A, B, R, r1, c1);

                    cout << "\nAddition Result:\n";
                    display(R, r1, c1);

                    saveResult(R, r1, c1, "Addition");
                }
                else
                {
                    cout << "Addition not possible!";
                }
                break;

            case 2:
                if(r1 == r2 && c1 == c2)
                {
                    subtraction(A, B, R, r1, c1);

                    cout << "\nSubtraction Result:\n";
                    display(R, r1, c1);

                    saveResult(R, r1, c1, "Subtraction");
                }
                else
                {
                    cout << "Subtraction not possible!";
                }
                break;

            case 3:
                if(c1 == r2)
                {
                    multiplication(A, B, R, r1, c1, c2);

                    cout << "\nMultiplication Result:\n";
                    display(R, r1, c2);

                    saveResult(R, r1, c2, "Multiplication");
                }
                else
                {
                    cout << "Multiplication not possible!";
                }
                break;

            case 4:
                cout << "Select Matrix (1 for A, 2 for B): ";
                cin >> matrixChoice;

                if(matrixChoice == 1)
                {
                    transpose(A, R, r1, c1);

                    cout << "\nTranspose of Matrix A:\n";
                    display(R, c1, r1);

                    saveResult(R, c1, r1, "Transpose of A");
                }
                else if(matrixChoice == 2)
                {
                    transpose(B, R, r2, c2);

                    cout << "\nTranspose of Matrix B:\n";
                    display(R, c2, r2);

                    saveResult(R, c2, r2, "Transpose of B");
                }
                else
                {
                    cout << "Invalid matrix choice!";
                }
                break;

            case 5:
                cout << "Thank you for using Matrix Calculator!";
                break;

            default:
                cout << "Invalid choice!";
        }

    } while(choice != 5);

    cout << "\nResults saved in output.txt";

    return 0;
}
