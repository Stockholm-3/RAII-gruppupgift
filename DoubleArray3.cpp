#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

class DoubleArray
{
private:
    double *data;
    std::size_t size;

public:
    DoubleArray(std::size_t s) : data(new double[s]), size(s)
    {
        std::cout << "Constructor allocated\r\n";
    }
    ~DoubleArray()
    {
        std::cout << "Deleted DoubleArray\r\n";
        delete[] data;
    }
    
    DoubleArray(const DoubleArray &other)
        : data(new double[other.size]), size(other.size)
    {
        std::cout << "Copy constructor\r\n";
        std::copy(other.data, other.data + other.size, this->data);
    }
    
    DoubleArray &operator=(const DoubleArray &other)
    {
        std::cout << "Copy assignment\r\n";
        if (this == &other)
            return *this;
        delete[] data;
        size = other.size;
        data = new double[size];
        std::copy(other.data, other.data + size, this->data);
        return *this;
    }
    
    DoubleArray(DoubleArray &&other) noexcept
        : data(other.data), size(other.size)
    {
        std::cout << "Move constructor\r\n";
        other.data = nullptr;
        other.size = 0;
    }
    
    DoubleArray &operator=(DoubleArray &&other) noexcept
    {
        std::cout << "Move assignment\r\n";
        if (this == &other)
            return *this;
        delete[] data;
        data = other.data;
        size = other.size;
        other.data = nullptr;
        other.size = 0;
        return *this;
    }
    double &operator[](std::size_t index)
    {
        if (index >= this->size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }
    std::size_t getSize() const { return this->size; }
};

int main()
{
    DoubleArray arr(3);
    arr[0] = 1.1;
    arr[1] = 2.2;
    arr[2] = 3.3;

    std::cout << "\n-- Move constructor --\n";
    DoubleArray arr2(std::move(arr));

    std::cout << "arr2 elements:\r\n";
    for (std::size_t i = 0; i < arr2.getSize(); ++i)
        std::cout << "arr2[" << i << "] = " << arr2[i] << "\r\n";

    std::cout << "arr size after move: " << arr.getSize() << "\r\n";

    std::cout << "\n-- Move assignment --\n";
    DoubleArray arr3(2);
    arr3[0] = 9.9;
    arr3[1] = 8.8;

    arr3 = std::move(arr2);

    std::cout << "arr3 elements after move assignment:\r\n";
    for (std::size_t i = 0; i < arr3.getSize(); ++i)
        std::cout << "arr3[" << i << "] = " << arr3[i] << "\r\n";

    std::cout << "arr2 size after move: " << arr2.getSize() << "\r\n";

    return 0;
}
