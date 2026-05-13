#include "Array.h"

// Конструктор за умовчанням (порожній список із фіктивним елементом)
Array::Array() : count(0), first_index(0), last_index(-1)
{
    Head = new Node();
    Tail = Head;
    Tail->next = Tail->prev = nullptr;
    head = iterator(Head);
    tail = iterator(Tail);
}

// Конструктор з межами індексів
Array::Array(int first, int last) : Array()
{
    if (first > last) throw std::invalid_argument("First index cannot be greater than last.");
    first_index = first;
    last_index = last;

    // Ініціалізуємо нулями
    for (int i = first; i <= last; ++i) {
        push_back(0);
    }
}

// Конструктор копіювання
Array::Array(const Array& r) : Array()
{
    first_index = r.first_index;
    last_index = r.last_index;
    for (iterator it = r.begin(); it != r.end(); ++it) {
        push_back(*it);
    }
}

// Деструктор
Array::~Array()
{
    clear();
    delete Tail; // Видаляємо фіктивний елемент
}

// Операція присвоєння
Array& Array::operator=(const Array& r)
{
    if (this != &r) {
        clear();
        first_index = r.first_index;
        last_index = r.last_index;
        for (iterator it = r.begin(); it != r.end(); ++it) {
            push_back(*it);
        }
    }
    return *this;
}

// Додавання в кінець (перед фіктивним Tail)
void Array::push_back(const value_type& v)
{
    Node* p = new Node(v);
    if (empty()) {
        p->next = Tail;
        Tail->prev = p;
        Head = p;
    }
    else {
        Node* lastReal = Tail->prev;
        lastReal->next = p;
        p->prev = lastReal;
        p->next = Tail;
        Tail->prev = p;
    }
    head = iterator(Head);
    tail = iterator(Tail);
    ++count;
}

// Очищення
void Array::clear()
{
    Node* current = Head;
    while (current != Tail) {
        Node* next_node = current->next;
        delete current;
        current = next_node;
    }
    Head = Tail;
    Tail->prev = nullptr;
    count = 0;
    head = iterator(Head);
}

// Пошук
Array::iterator Array::find(const value_type& a) const
{
    for (iterator it = begin(); it != end(); ++it) {
        if (*it == a) return it;
    }
    return end();
}

// ================= ОПЕРАЦІЇ З МАСИВОМ =================

Array Array::operator+(const Array& other) const
{
    if (count != other.count) throw std::invalid_argument("Size mismatch!");
    Array result(first_index, last_index);
    iterator it1 = begin(), it2 = other.begin(), itR = result.begin();
    while (it1 != end()) {
        *itR = (*it1) + (*it2);
        ++it1; ++it2; ++itR;
    }
    return result;
}

Array Array::operator-(const Array& other) const
{
    if (count != other.count) throw std::invalid_argument("Size mismatch!");
    Array result(first_index, last_index);
    iterator it1 = begin(), it2 = other.begin(), itR = result.begin();
    while (it1 != end()) {
        *itR = (*it1) - (*it2);
        ++it1; ++it2; ++itR;
    }
    return result;
}

Array Array::operator*(const Array& other) const
{
    if (count != other.count) throw std::invalid_argument("Size mismatch!");
    Array result(first_index, last_index);
    iterator it1 = begin(), it2 = other.begin(), itR = result.begin();
    while (it1 != end()) {
        *itR = (*it1) * (*it2);
        ++it1; ++it2; ++itR;
    }
    return result;
}

// ================= ОПЕРАЦІЇ З ЧИСЛОМ =================

Array Array::operator+(value_type scalar) const
{
    Array result(first_index, last_index);
    iterator it1 = begin(), itR = result.begin();
    while (it1 != end()) {
        *itR = (*it1) + scalar;
        ++it1; ++itR;
    }
    return result;
}

Array Array::operator-(value_type scalar) const
{
    return (*this) + (-scalar);
}

Array Array::operator*(value_type scalar) const
{
    Array result(first_index, last_index);
    iterator it1 = begin(), itR = result.begin();
    while (it1 != end()) {
        *itR = (*it1) * scalar;
        ++it1; ++itR;
    }
    return result;
}

Array Array::operator/(value_type scalar) const
{
    if (scalar == 0) throw std::invalid_argument("Division by zero!");
    Array result(first_index, last_index);
    iterator it1 = begin(), itR = result.begin();
    while (it1 != end()) {
        *itR = (*it1) / scalar;
        ++it1; ++itR;
    }
    return result;
}

// Вивід
std::ostream& operator<<(std::ostream& out, const Array& a)
{
    out << "Array(List) [" << a.first_index << ".." << a.last_index << "]: ";
    for (Array::iterator it = a.begin(); it != a.end(); ++it) {
        out << *it << " ";
    }
    return out;
}