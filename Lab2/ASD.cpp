
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int MAX = 100;

int comparisons = 0;
int movements = 0;

// Знаходження найбільшого елемента
int getMax(int C[], int n) {
    int max = C[0];

    for (int i = 1; i < n; i++) {
        comparisons++;

        if (C[i] > max) {
            max = C[i];
        }
    }

    return max;
}

// Порозрядне сортування
void RadixSort(int C[], int n) {
    int B[MAX * MAX];
    int count[10];

    int max = getMax(C, n);

    // exp визначає розряд: 1 - одиниці, 10 - десятки...
    for (int exp = 1; max / exp > 0; exp *= 10) {

        // Обнуляємо лічильники цифр
        for (int i = 0; i < 10; i++) {
            count[i] = 0;
        }

        // Підраховуємо кількість кожної цифри
        for (int i = 0; i < n; i++) {
            int digit = (C[i] / exp) % 10;
            count[digit]++;
        }

        // Обчислюємо позиції елементів
        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }

        // Розміщуємо елементи у тимчасовому масиві
        for (int i = n - 1; i >= 0; i--) {
            int digit = (C[i] / exp) % 10;

            B[count[digit] - 1] = C[i];
            count[digit]--;

            movements++;
        }

        // Повертаємо відсортовані елементи
        for (int i = 0; i < n; i++) {
            C[i] = B[i];
            movements++;
        }
    }
}

// Перетворення матриці у масив за спіраллю
void SpiralToArray(int A[MAX][MAX], int C[],
    int m, int n) {

    int top = 0, bottom = m - 1;
    int left = 0, right = n - 1;
    int k = 0;

    while (top <= bottom && left <= right) {

        for (int i = top; i <= bottom; i++)
            C[k++] = A[i][left];
        left++;

        for (int j = left; j <= right; j++)
            C[k++] = A[bottom][j];
        bottom--;

        if (left <= right) {
            for (int i = bottom; i >= top; i--)
                C[k++] = A[i][right];
            right--;
        }

        if (top <= bottom) {
            for (int j = right; j >= left; j--)
                C[k++] = A[top][j];
            top++;
        }
    }
}

// Повернення масиву у матрицю
void ArrayToSpiral(int A[MAX][MAX], int C[],
    int m, int n) {

    int top = 0, bottom = m - 1;
    int left = 0, right = n - 1;
    int k = 0;

    while (top <= bottom && left <= right) {

        for (int i = top; i <= bottom; i++)
            A[i][left] = C[k++];
        left++;

        for (int j = left; j <= right; j++)
            A[bottom][j] = C[k++];
        bottom--;

        if (left <= right) {
            for (int i = bottom; i >= top; i--)
                A[i][right] = C[k++];
            right--;
        }

        if (top <= bottom) {
            for (int j = right; j >= left; j--)
                A[top][j] = C[k++];
            top++;
        }
    }
}

// Виведення матриці
void PrintMatrix(int A[MAX][MAX], int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cout << A[i][j] << "\t";
        }
        cout << endl;
    }
}

int main() {
    srand(time(0));

    int A[MAX][MAX];
    int C[MAX * MAX];

    int m, n;

    cout << "Enter number of rows: ";
    cin >> m;

    cout << "Enter number of columns: ";
    cin >> n;

    if (m <= 0 || n <= 0 || m > MAX || n > MAX) {
        cout << "Incorrect matrix size!";
        return 0;
    }

    // Заповнення матриці випадковими числами
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = rand() % 100;
        }
    }

    cout << "\nOriginal matrix:\n";
    PrintMatrix(A, m, n);

    // Запис початкової матриці у файл
    ofstream file1("original.txt");

    file1 << "Original matrix:\n";

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            file1 << A[i][j] << "\t";
        }
        file1 << endl;
    }

    file1.close();

    // Перетворення матриці у масив
    SpiralToArray(A, C, m, n);

    // Сортування масиву
    int size = m * n;
    RadixSort(C, size);

    // Повернення відсортованих значень у матрицю
    ArrayToSpiral(A, C, m, n);

    cout << "\nSorted matrix:\n";
    PrintMatrix(A, m, n);

    cout << "\nComparisons: " << comparisons << endl;
    cout << "Movements: " << movements << endl;

    // Запис результату у файл
    ofstream file2("sorted.txt");

    file2 << "Sorted matrix:\n";

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            file2 << A[i][j] << "\t";
        }
        file2 << endl;
    }

    file2 << "\nComparisons: " << comparisons;
    file2 << "\nMovements: " << movements;

    file2.close();

    return 0;
}
