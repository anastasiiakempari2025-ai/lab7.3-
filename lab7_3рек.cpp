#include <iostream>
#include <iomanip>
using namespace std;

// --- Введення та друк ---
void InputMatrix(int** a, int rows, int cols, int i = 0, int j = 0) {
    if (i == rows) return;
    if (j == cols) { InputMatrix(a, rows, cols, i + 1, 0); return; }
    cout << "a[" << i << "][" << j << "] = "; cin >> a[i][j];
    InputMatrix(a, rows, cols, i, j + 1);
}

void PrintMatrix(int** a, int rows, int cols, int i = 0, int j = 0) {
    if (i == rows) return;
    if (j == cols) { cout << endl; PrintMatrix(a, rows, cols, i + 1, 0); return; }
    cout << setw(4) << a[i][j];
    PrintMatrix(a, rows, cols, i, j + 1);
}

// --- Завдання 1: кількість додатних елементів у стовпцях із нулями ---
int CountPosInColumn(int** a, int rows, int col, int i = 0) {
    if (i == rows) return 0;
    return (a[i][col] > 0 ? 1 : 0) + CountPosInColumn(a, rows, col, i + 1);
}

bool Part1_Count(int** a, int rows, int cols, int& count, int j = 0) {
    if (j == cols) return count > 0;
    bool hasZero = false;
    for (int i = 0; i < rows; i++) if (a[i][j] == 0) { hasZero = true; break; }
    if (hasZero) count += CountPosInColumn(a, rows, j);
    return Part1_Count(a, rows, cols, count, j + 1);
}

// --- Завдання 2: сідлові точки ---
bool IsMaxInRow(int** a, int row, int col, int cols, int j = 0) {
    if (j == cols) return true;
    if (a[row][j] > a[row][col]) return false;
    return IsMaxInRow(a, row, col, cols, j + 1);
}

bool IsMinInCol(int** a, int row, int col, int rows, int i = 0) {
    if (i == rows) return true;
    if (a[i][col] < a[row][col]) return false;
    return IsMinInCol(a, row, col, rows, i + 1);
}

void Part2_SaddlePoint(int** a, int rows, int cols, int i = 0, int j = 0, int& No = *(new int(0))) {
    if (i == rows) return;
    if (j == cols) { Part2_SaddlePoint(a, rows, cols, i + 1, 0, No); return; }
    if (IsMaxInRow(a, i, j, cols) && IsMinInCol(a, i, j, rows)) cout << setw(4) << ++No << setw(6) << i << setw(6) << j << endl;
    Part2_SaddlePoint(a, rows, cols, i, j + 1, No);
}

// --- Перевірка рядків і стовпців на нулі для ущільнення ---
bool IsRowZero(int* row, int cols, int j = 0) {
    if (j == cols) return true;
    if (row[j] != 0) return false;
    return IsRowZero(row, cols, j + 1);
}

bool IsColZero(int** a, int rows, int col, int i = 0) {
    if (i == rows) return true;
    if (a[i][col] != 0) return false;
    return IsColZero(a, rows, col, i + 1);
}

// --- Ущільнення матриці ---
void CompressMatrix(int**& a, int& rows, int& cols) {
    int newRows = 0;
    for (int i = 0; i < rows; i++) if (!IsRowZero(a[i], cols)) newRows++;
    int newCols = 0;
    for (int j = 0; j < cols; j++) if (!IsColZero(a, rows, j)) newCols++;

    int** b = new int* [newRows];
    for (int i = 0; i < newRows; i++) b[i] = new int[newCols];

    int r = 0;
    for (int i = 0; i < rows; i++) {
        if (IsRowZero(a[i], cols)) continue;
        int c = 0;
        for (int j = 0; j < cols; j++) {
            if (IsColZero(a, rows, j)) continue;
            b[r][c++] = a[i][j];
        }
        r++;
    }

    for (int i = 0; i < rows; i++) delete[] a[i];
    delete[] a;
    a = b;
    rows = newRows;
    cols = newCols;
}

// --- Головна функція ---
int main() {
    int rows, cols;
    cout << "rowCount = "; cin >> rows;
    cout << "colCount = "; cin >> cols;

    int** a = new int* [rows];
    for (int i = 0; i < rows; i++) a[i] = new int[cols];

    InputMatrix(a, rows, cols);
    PrintMatrix(a, rows, cols);

    int count = 0;
    if (Part1_Count(a, rows, cols, count)) cout << "Positive elements in columns with zeros: " << count << endl;
    else cout << "No zeros in the matrix" << endl;

    cout << endl << "Saddle points:" << endl;
    cout << setw(4) << "No" << setw(6) << "Row" << setw(6) << "Col" << endl;
    int No = 0;
    Part2_SaddlePoint(a, rows, cols, 0, 0, No);

    CompressMatrix(a, rows, cols);
    cout << endl << "Compressed matrix:" << endl;
    PrintMatrix(a, rows, cols);

    for (int i = 0; i < rows; i++) delete[] a[i];
    delete[] a;
    return 0;
}

