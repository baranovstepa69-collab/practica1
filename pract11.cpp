#include <iostream>
#include <climits>
#include <clocale>
using namespace std;

int main() {
    setlocale( LC_ALL, "ru_RU.UTF-8" );
    int N;
    
    // Ввод размера массива
    cout << "Введите размер массива N: ";
    cin >> N;
    
    // Проверка корректности ввода
    if (N <= 0) {
        cout << "Размер массива должен быть положительным!" << endl;
        return 1;
    }
    
    int* A = new int[N];
    
    // Ввод элементов массива
    cout << "Введите элементы массива:" << endl;
    for (int i = 0; i < N; i++) {
        cout << "A[" << i << "] = ";
        cin >> A[i];
    }
    
    // Поиск индексов максимального и минимального элементов
    int maxIndex = 0, minIndex = 0;
    
    for (int i = 1; i < N; i++) {
        if (A[i] > A[maxIndex]) {
            maxIndex = i;
        }
        if (A[i] < A[minIndex]) {
            minIndex = i;
        }
    }
    
    // Определение границ диапазона
    int start = min(maxIndex, minIndex);
    int end = max(maxIndex, minIndex);
    
    // Подсчет суммы отрицательных элементов между max и min
    int sum = 0;
    for (int i = start + 1; i < end; i++) {
        if (A[i] < 0) {
            sum += A[i];
        }
    }
    
    // Вывод результатов
    cout << "\nМаксимальный элемент: A[" << maxIndex << "] = " << A[maxIndex] << endl;
    cout << "Минимальный элемент: A[" << minIndex << "] = " << A[minIndex] << endl;
    cout << "Диапазон между ними: с " << start+1 << " по " << end-1 << " индексы" << endl;
    cout << "Сумма отрицательных элементов между максимальным и минимальным: " << sum << endl;
    
    // Освобождение памяти
    delete[] A;
    
    return 0;
}