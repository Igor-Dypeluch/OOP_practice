#ifndef PR_1_VECTOR_H
#define PR_1_VECTOR_H

#include "iostream"
using namespace std;

template <typename T>
class Vector
{
private:
    T* array;
    int size;
    int capacity;

public:
    Vector()
    {
        size = 0;
        capacity = 10;
        array = new T[capacity];
    }

    ~Vector() {
        delete[] array;
    }

    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;

    int getSize() const { return size; }
    int getCapasity() const { return capacity; }

    void push_back(T element)
    {
        if (size == capacity) {
            capacity *= 2;

            T* newArray = new T[capacity];

            for (int i = 0; i < size; i++)
            {
                newArray[i] = array[i];
            }

            delete[] array;
            array = newArray;
        }
        array[size] = element;
        size++;
    }

    void pop_back()
    {
        if (size > 0)
            size--;
    }

    T at(int index) const
    {
        if (index < 0 || index >= size)
            cout<< "Не вірний індекс\n";

        return array[index];
    }

    T operator[](int index)
    {
        return at(index);
    }
};


#endif //PR_1_VECTOR_H
