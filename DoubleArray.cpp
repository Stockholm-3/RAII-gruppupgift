#include <iostream>
#include <cstddef>
#include <algorithm>
#include <stdexcept>

class DoubleArray {
  private:
    std::size_t size;
    double *data;

  public:
    DoubleArray(std::size_t s): size(s) { 
        std::cout << "Constructors is allocated" << "\r\n";
         data = new double[size]; 
    }
    ~DoubleArray() {
        std::cout << "Deleted DoubleArray" << "\r\n";
        delete[] data;
    }
    double &operator[](std::size_t index) {
        if (index >= this->size) {
            throw std::out_of_range("Epic fail");
        }
        return data[index];
    }
    std::size_t getSize() const{
        return this->size;
    }
};

int main() { 
    DoubleArray arr(5);

    arr[0] = 1.1;
    arr[1] = 2.2;
    arr[2] = 3.3;
    arr[3] = 4.4;
    arr[4] = 5.5;

    std::cout << "Array elements: \r\n";
    for(std::size_t i = 0; i < arr.getSize(); ++i){
        std::cout <<"arr["<< i<<"] = " << arr[i] << "\r\n";
    }
    return 0;
}