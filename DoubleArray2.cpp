#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

class DoubleArray
{
private:
    double *data;
    std::size_t size;

public:
    DoubleArray(std::size_t s) : size(s)
    {
        std::cout << "Constructors is allocated" << "\r\n";
        data = new double[size];
    }
    ~DoubleArray()
    {
        std::cout << "Deleted DoubleArray" << "\r\n";
        delete[] data;
    }
    DoubleArray(const DoubleArray &other)
        : data(new double[other.size]), size(other.size)
    {
        std::copy(other.data, other.data + other.size, this->data);
    }
    DoubleArray &operator=(const DoubleArray &other)
    {
        std::cout << "Deep Copy\r\n";

        if (this == &other)
        {
            return *this;
        }

        delete[] data;
        size = other.size;
        data = new double[size];
        std::copy(other.data, other.data + size, this->data);
        return *this;
    }
    double &operator[](std::size_t index)
    {
        if (index >= this->size)
        {
            throw std::out_of_range("Epic fail");
        }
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

    DoubleArray arr2(arr);

    arr2[0] = 99.9;

    std::cout << "Array elements: \r\n";
    for (std::size_t i = 0; i < arr.getSize(); ++i)
    {
        std::cout << "arr[" << i << "] = " << arr[i] << "\r\n";
    }
    std::cout << "arr2[0]=" << arr2[0] << "\r\n";

    DoubleArray arr3(2);
    arr3 = arr;

    std::cout << "arr 3 elements\r\n";
    for (std::size_t i = 0; i < arr3.getSize(); ++i)
    {
        std::cout << "arr3[" << i << "]" << arr3[i] << "\r\n";
    }
    return 0;
}
