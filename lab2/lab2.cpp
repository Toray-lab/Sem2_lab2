#include <iostream>
#include<algorithm>

template <class T>
class vector
{
private:
    size_t size;
    size_t capacity;
    T *data;
public:
    vector() {
        size = 0;
        capacity = 0;
    }
    //Конструктор копирования
    vector(const T& str) {
        size = str.size();
        capacity = str.capacity();
        data = new T[size];
        std::copy(str.data, str.data + size, data);
    }
    vector(size_t lenght, const T& val) {
        size = lenght;
        capacity = lenght;
        data = new T[lenght];
        for (int i = 0; i < size; i++) data[i] = val;
    }
    vector(size_t lenght, const T* arr) {
        size = lenght;
        capacity = lenght;
        data = new T[lenght];
        std::copy(arr, arr + size, data);
    }
    ~vector() {
        if (capacity > 0) delete[] data;
    }
    //оператор присваивания
    vector& operator=(const vector& str) {
        if (this != &str) {
            size = str.size;
            if (this->capacity <= str.capacity) std::copy(str.data,str.data+size,data);
            else {
                delete[] data;
                capacity = str.capacity;
                data = new T[capacity];
                std::copy(str.data, str.data + size, data);
            }
        }
        return *this;
    }
    T operator[] (size_t index) const {
        return data[index];
    }
    T& operator[](size_t index) {
        return data[index];
    }
    T at(size_t index) {
        if (index >= size) throw std::out_of_range("index out of range");
        return data[index];
    }
    T front(size_t index) {
        if (size == 0) throw std::out_of_range("index out of range");
        return data[0];
    }
    T back() {
        if (size == 0) throw std::out_of_range("back out of range");
        return data[size - 1];
    }
    T* dataOp() const {
        if (capacity == 0) throw std::out_of_range("data out of range");
        return data;
    }

    bool empty() const  {
        return size == 0;
    }
    size_t sizeOp() const {
        return size;
    }

    void reserve(size_t newCapacity) {
        if (newCapacity <= capacity) throw std::out_of_range("capacity out of range");
        T* newData = new T[newCapacity];
        std::copy(data, data + size, newData);
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    size_t capacityOp() const {
        return capacity;
    }

    void clear() {
        size=0;
    }

    void push_back(const T& value) {
        if (size < capacity){ data[size] = value; size++;}
        else {
            if (capacity==0) capacity = 1;
            else capacity *= 2;
            T* new_data = new T[capacity];
            std::copy(data, data + size, new_data);
            new_data[size] = value;
            size++;
            delete[] data;
            data = new_data;
        }
    }

    void pop_back() {
        if (size == 0) throw std::out_of_range("pop_back out of range");
        size--;
    }
    void swap(vector& str) {
        T* temp = data;
        size_t temp_size = size;
        size_t temp_capacity = capacity;
        data = str.data;
        size = str.size;
        capacity = str.capacity;
        str.data = temp;
        str.size = temp_size;
        str.capacity = temp_capacity;
    }
};
