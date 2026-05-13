#include "Array.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h> 

using namespace std;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned)time(NULL));

    try
    {
        // 1. Ініціалізація класу Array (який тепер працює як список)
        cout << "--- 1. Створення масиву (списку) з межами [-3 .. 3] ---" << endl;
        Array arr1(-3, 3);

        // Заповнення випадковими числами за допомогою ітератора (замість [])
        for (Array::iterator it = arr1.begin(); it != arr1.end(); ++it) {
            *it = rand() % 20 - 10;
        }
        cout << "arr1:\n" << arr1 << endl;
        cout << "Кількість елементів: " << arr1.size() << endl;

        // 2. Навігація ітератором на n позицій
        cout << "\n--- 2. Навігація ітератором ---" << endl;
        Array::iterator step_it = arr1.begin();
        step_it += 4; // Перестрибнути вперед на 4 позиції
        cout << "Елемент, зсунутий на 4 позиції від початку: " << *step_it << endl;

        // 3. Операції з числом
        cout << "\n--- 3. Математичні операції з числом ---" << endl;
        Array arr2 = arr1 * 10;
        cout << "arr2 (arr1 * 10):\n" << arr2 << endl;

        Array arr3 = arr1 + 5;
        cout << "arr3 (arr1 + 5):\n" << arr3 << endl;

        // 4. По-елементні операції з масивами
        cout << "\n--- 4. Операції між двома контейнерами ---" << endl;
        Array arr_sum = arr1 + arr2;
        cout << "arr_sum (arr1 + arr2):\n" << arr_sum << endl;

        // 5. Пошук заданого елемента
        cout << "\n--- 5. Пошук елемента ---" << endl;
        Array::iterator first_elem_it = arr1.begin();
        int search_val = *first_elem_it;
        cout << "Шукаємо значення: " << search_val << endl;

        Array::iterator found = arr1.find(search_val);
        if (found != arr1.end()) {
            cout << "Елемент знайдено!" << endl;
        }
        else {
            cout << "Елемент не знайдено!" << endl;
        }

        // Перевірка виняткових ситуацій (спроба розіменувати end())
        cout << "\n--- 6. Обробка винятків ---" << endl;
        try {
            Array::iterator end_it = arr1.end();
            cout << *end_it << endl; // Повинно викинути NullIterator
        }
        catch (const NullIterator& e) {
            cout << "Спіймано виняток ітератора: " << e.what() << endl;
        }

    }
    catch (const exception& e)
    {
        cout << "Критична помилка: " << e.what() << endl;
    }

    system("pause");
    return 0;
}