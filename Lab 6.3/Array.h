#pragma once
#include <iostream>
#include <stdexcept>

// Клас винятків для ітератора
class NullIterator : public std::exception
{
public:
    const char* what() const noexcept override { return "Iterator points to null (or dummy Tail)!"; }
};

class Array
{
public:
    typedef int value_type;
    typedef size_t size_type;
    class iterator;

    // Конструктори, копіювання, присвоєння
    Array();
    Array(int first, int last); // Варіант 6: Межі індексів
    Array(const Array& r);
    ~Array();
    Array& operator=(const Array& r);

    // Ітератори
    iterator begin() { return head; }
    iterator end() { return tail; }
    iterator begin() const { return head; }
    iterator end() const { return tail; }

    // Розміри та межі
    bool empty() const { return (Head == Tail); }
    size_type size() const { return count; }
    int get_first_index() const { return first_index; }
    int get_last_index() const { return last_index; }

    // Доступ та модифікація (допоміжні для побудови)
    void push_back(const value_type& v);
    void clear();

    // Пошук заданого елемента (Варіант 6)
    iterator find(const value_type& a) const;

    // По-елементні операції з іншим масивом (списком)
    Array operator+(const Array& other) const;
    Array operator-(const Array& other) const;
    Array operator*(const Array& other) const;

    // По-елементні операції з цілим числом
    Array operator+(value_type scalar) const;
    Array operator-(value_type scalar) const;
    Array operator*(value_type scalar) const;
    Array operator/(value_type scalar) const;

    // Дружні функції вводу/виводу
    friend std::ostream& operator<<(std::ostream& out, const Array& a);

private:
    // Вузол списку
    struct Node
    {
        value_type item;
        Node* next;
        Node* prev;
        Node(const value_type& a) : item(a), next(nullptr), prev(nullptr) {}
        Node() : item(0), next(nullptr), prev(nullptr) {}
    };

    size_type count;
    Node* Head;      // Вказівник на перший елемент
    Node* Tail;      // Вказівник на фіктивний кінцевий елемент

    int first_index; // Початковий індекс
    int last_index;  // Кінцевий індекс

public:
    // Вкладений клас-ітератор
    class iterator
    {
        friend class Array;
        Node* elem;
    public:
        iterator() : elem(nullptr) {}
        iterator(Node* el) : elem(el) {}
        iterator(const iterator& it) : elem(it.elem) {}

        bool operator==(const iterator& it) const { return elem == it.elem; }
        bool operator!=(const iterator& it) const { return elem != it.elem; }

        iterator& operator++() { // вперед префіксна
            if (elem != nullptr) elem = elem->next;
            return *this;
        }
        iterator operator++(int) { // вперед постфіксна
            iterator tmp = *this; ++(*this); return tmp;
        }
        iterator& operator--() { // назад префіксна
            if (elem != nullptr) elem = elem->prev;
            return *this;
        }
        iterator operator--(int) { // назад постфіксна
            iterator tmp = *this; --(*this); return tmp;
        }

        // Вперед на n позицій
        iterator& operator+=(int n) {
            for (int i = 0; i < n && elem != nullptr; ++i)
                elem = elem->next;
            return *this;
        }
        // Назад на n позицій
        iterator& operator-=(int n) {
            for (int i = 0; i < n && elem != nullptr; ++i)
                elem = elem->prev;
            return *this;
        }

        value_type& operator*() {
            if (elem != nullptr && elem->next != nullptr) // Захист від розіменування Tail
                return elem->item;
            else
                throw NullIterator();
        }
    };

private:
    iterator head, tail;
};
