// КУЗОВЛЕВ КИРИЛЛ ГРУППА: М3О-213БВ-24

#include <iostream>
#include <stdexcept>
using namespace std;

class dynArray
{
private:
    int *data;
    int size;

public:
    // Конструктор с размером
    dynArray(int arraySize)
    {
        size = arraySize;
        data = new int[size];
        for (int i = 0; i < size; i++)
        {
            data[i] = 0;
        }
    }

    // Деструктор
    ~dynArray()
    {
        delete[] data;
    }

    // Вывод массива
    void print()
    {
        for (int i = 0; i < size; i++)
        {
            cout << data[i] << " ";
        }
        cout << endl;
    }

    // Сеттер с проверками
    void setValue(int index, int value)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс выходит за границы массива!");
        }
        if (value < -100 || value > 100)
        {
            throw invalid_argument("Значение должно быть от -100 до 100!");
        }
        data[index] = value;
    }

    // Геттер с проверкой границ
    int getValue(int index)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Индекс выходит за границы массива!");
        }
        return data[index];
    }

    // Конструктор копирования
    dynArray(const dynArray &other)
    {
        size = other.size;
        data = new int[size];
        for (int i = 0; i < size; i++)
        {
            data[i] = other.data[i];
        }
    }

    // Ф-я добавления в конец массива
    void pushBack(int value)
    {
        if (value < -100 || value > 100)
        {
            throw invalid_argument("Значение должно быть от -100 до 100!");
        }

        int *newData = new int[size + 1];

        for (int i = 0; i < size; i++)
        {
            newData[i] = data[i];
        }

        newData[size] = value;

        delete[] data;
        data = newData;
        size = size + 1;
    }

    // Сложение массивов
    dynArray add(dynArray &other)
    {
        int maxSize;
        if (size > other.size)
        {
            maxSize = size;
        }
        else
        {
            maxSize = other.size;
        }

        dynArray result(maxSize);

        for (int i = 0; i < maxSize; i++)
        {
            int val1 = 0;
            int val2 = 0;

            if (i < size)
            {
                val1 = data[i];
            }
            if (i < other.size)
            {
                val2 = other.data[i];
            }

            result.data[i] = val1 + val2;
        }

        return result;
    }

    // Вычитание массивов
    dynArray subtract(dynArray &other)
    {
        int maxSize;
        if (size > other.size)
        {
            maxSize = size;
        }
        else
        {
            maxSize = other.size;
        }

        dynArray result(maxSize);

        for (int i = 0; i < maxSize; i++)
        {
            int val1 = 0;
            int val2 = 0;

            if (i < size)
            {
                val1 = data[i];
            }
            if (i < other.size)
            {
                val2 = other.data[i];
            }

            result.data[i] = val1 - val2;
        }

        return result;
    }

    // Получаем размер массива
    int getSize()
    {
        return size;
    }
};

int main()
{
    cout << "ЗАДАНИЕ 1" << endl;
    dynArray arr1(3);
    arr1.setValue(0, 10);
    arr1.setValue(1, -50);
    arr1.setValue(2, 100);
    cout << "Массив 1: ";
    arr1.print();

    // Проверка ошибок
    arr1.setValue(5, 10);  // Неправильный индекс out_of_range
    arr1.setValue(0, 150); // Неправильное значение invalid_argument

    cout << "Элемент [1]: " << arr1.getValue(1) << endl;
    arr1.getValue(5); // Неправильный индекс out_of_range

    cout << "ЗАДАНИЕ 2: Конструктор копирования " << endl;
    dynArray arr2 = arr1;
    cout << "Массив 2 (копия): ";
    arr2.print();

    cout << "ЗАДАНИЕ 3: Добавление в конец" << endl;
    cout << "Исходный массив: ";
    arr1.print();
    arr1.pushBack(75);
    arr1.pushBack(-25);
    cout << "После добавления: ";
    arr1.print();

    // Проверка ошибки
    arr1.pushBack(150); // Неправильное значение invalid_argument

    cout << "ЗАДАНИЕ 4: Операции с массивами" << endl;
    dynArray arr3(2);
    arr3.setValue(0, 5);
    arr3.setValue(1, 15);

    dynArray arr4(4);
    arr4.setValue(0, 10);
    arr4.setValue(1, 20);
    arr4.setValue(2, 30);
    arr4.setValue(3, 40);

    cout << "Массив 3: ";
    arr3.print();
    cout << "Массив 4: ";
    arr4.print();

    dynArray sum = arr3.add(arr4);
    cout << "Сложение: ";
    sum.print();

    dynArray diff = arr3.subtract(arr4);
    cout << "Вычитание: ";
    diff.print();

    return 0;
}