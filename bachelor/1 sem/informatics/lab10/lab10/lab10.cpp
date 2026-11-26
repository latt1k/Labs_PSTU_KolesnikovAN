#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

int main() {
    srand(time(0));//для рандома

    setlocale(LC_ALL, "Russian");

    int rows, cols;
    cout << "Введите количество строк: ";
    cin >> rows;
    cout << "Введите количество столбцов: ";
    cin >> cols;

    //формируем массив с new
    int** arr = new int* [rows];
    for (int i = 0; i < rows; i++) {
        arr[i] = new int[cols];
    }

    //Заполняем массив (случайными числами)
    cout << "\nИсходный массив:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            arr[i][j] = rand() % 100; //от 0 до 99
            cout << setw(4) << arr[i][j] << " ";
        }
        cout << endl;
    }

    //Добавляем столбец с заданным номером
    int pos;
    cout << "\nВведите номер столбца (от 0 до " << cols << "), который нужно добавить: ";
    cin >> pos;

    //Проверка корректности ввода
    if (pos < 0 || pos > cols) {
        cout << "Ошибка: неверный номер столбца!" << endl;
        // Освобождение памяти перед выходом
        for (int i = 0; i < rows; i++) delete[] arr[i];
        delete[] arr;
        return 1;
    }

    //Создаем новый массив с размером cols + 1
    int** newArr = new int* [rows];
    for (int i = 0; i < rows; i++) {
        newArr[i] = new int[cols + 1];
    }

    //Копируем данные и вставляем новый столбец
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols + 1; j++) {
            if (j < pos) {
                //Копируем элементы до нового столбца
                newArr[i][j] = arr[i][j];
            }
            else if (j == pos) {
                //Заполняем новый столбец (например -1)
                newArr[i][j] = -1;
            }
            else {
                //Копируем остальные элементы со сдвигом вправо
                newArr[i][j] = arr[i][j - 1];
            }
        }
    }

    //печатаем массив-результат
    cout << "\nМассив после добавления столбца №" << pos << ":" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols + 1; j++) {
            cout << setw(4) << newArr[i][j] << " ";
        }
        cout << endl;
    }

    //Удаляем динамические массивы (операция delete)
    //Сначала старый
    for (int i = 0; i < rows; i++) {
        delete[] arr[i];
    }
    delete[] arr;

    //Затем новый
    for (int i = 0; i < rows; i++) {
        delete[] newArr[i];
    }
    delete[] newArr;

    return 0;
}