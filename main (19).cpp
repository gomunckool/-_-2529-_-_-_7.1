#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void Create(int** S, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** S, const int rowCount, const int colCount);
void Sort(int** S, const int rowCount, const int colCount);
void Change(int** S, const int row1, const int row2, const int colCount);
void Calc(int** S, const int rowCount, const int colCount, int& sum, int& k);

int main()
{
    srand((unsigned)time(NULL));

    int Low = 9;
    int High = 61;
    int rowCount = 7;
    int colCount = 6;

    int **S = new int*[rowCount];
    for (int i = 0; i < rowCount; i++)
        S[i] = new int[colCount];

    Create(S, rowCount, colCount, Low, High);
    cout << "Початкова матриця S:";
    Print(S, rowCount, colCount);

    Sort(S, rowCount, colCount);
    cout << "Матриця після сортування:";
    Print(S, rowCount, colCount);

    int sum = 0;
    int k = 0;
    Calc(S, rowCount, colCount, sum, k);

    cout << "Сума елементів (sum) = " << sum << endl;
    cout << "Кількість елементів (k) = " << k << endl;
    cout << "Матриця після модифікації (заміна на 0):";
    Print(S, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] S[i];
    delete[] S;

    return 0;
}

void Create(int** S, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            S[i][j] = Low + rand() % (High - Low + 1);
}

void Print(int** S, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << S[i][j];
        cout << endl;
    }
    cout << endl;
}

void Sort(int** S, const int rowCount, const int colCount)
{
    for (int i0 = 0; i0 < rowCount - 1; i0++)
    {
        for (int i1 = 0; i1 < rowCount - i0 - 1; i1++)
        {
            if ((S[i1][0] > S[i1 + 1][0]) || 
                (S[i1][0] == S[i1 + 1][0] && S[i1][1] < S[i1 + 1][1]) || 
                (S[i1][0] == S[i1 + 1][0] && S[i1][1] == S[i1 + 1][1] && S[i1][2] < S[i1 + 1][2]))
            {
                Change(S, i1, i1 + 1, colCount);
            }
        }
    }
}

void Change(int** S, const int row1, const int row2, const int colCount)
{
    int tmp;
    for (int j = 0; j < colCount; j++)
    {
        tmp = S[row1][j];
        S[row1][j] = S[row2][j];
        S[row2][j] = tmp;
    }
}

void Calc(int** S, const int rowCount, const int colCount, int& sum, int& k)
{
    sum = 0;
    k = 0;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            if (!(S[i][j] % 2 != 0 && (i + j) % 7 == 0))
            {
                sum += S[i][j];
                k++;
                S[i][j] = 0; 
            }
        }
    }
}
