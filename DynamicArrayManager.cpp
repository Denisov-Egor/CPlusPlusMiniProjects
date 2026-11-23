#include <iostream>

class DynamicArray{
private:
  int* data;
  int size;
public:
  DynamicArray(int size){
    if (size < 0) {
      size = 0;
    }

    this->size = size;
    data = new int[size] {};
  }

  ~DynamicArray(){
    delete [] data;
  }

  DynamicArray(const DynamicArray &other){
    size = other.size;
    data = new int[size];

    for (int i = 0; i < size; i++){
      data[i] = other.data[i];
    }
  }

  DynamicArray &operator=(const DynamicArray &other){
    if (this == &other) {
      return *this;
    }

    int *newData = new int[other.size];
    
    for (int i = 0; i < other.size; i++) {
      newData[i] = other.data[i];
    }

    delete [] data;

    data = newData;
    size = other.size;

    return *this;
  }

  void set(int index, int value){
    if (index < 0 || index >= size)
    {
      return;
    }
    
    data[index] = value;
  }

  int get(int index) const{
    if (index < 0 || index >= size) {
      return 0;
    }
    
    return data[index];
  }

  int getSize() const{
    return size;
  }

  bool isEmpty() const{
    return size == 0;
  }

  void print() const{
    for (int i = 0; i < size; i++) {
      std::cout << data[i] << ' ';
    }

    std::cout << '\n';
  }
};

void runApplication() {
  std::cout << "=== Dynamic Array Manager ===\n\n";

  std::cout << "1. Создание массива:\n";

  DynamicArray first(5);

  for (int i = 0; i < first.getSize(); i++) {
    first.set(i, (i + 1) * 10);
  }

  std::cout << "first: ";
  first.print();

  std::cout << "\n2. Копирующий конструктор:\n";

  DynamicArray second(first);
  second.set(0, 999);

  std::cout << "first:  ";
  first.print();

  std::cout << "second: ";
  second.print();

  std::cout << "\n3. Оператор присваивания:\n";

  DynamicArray third(3);
  third = first;
  third.set(1, 888);

  std::cout << "first: ";
  first.print();

  std::cout << "third: ";
  third.print();

  std::cout << "\n4. Самоприсваивание:\n";

  first = first;

  std::cout << "first: ";
  first.print();

  std::cout << "\n5. Пустой массив:\n";

  DynamicArray empty(0);

  std::cout << "Размер: " << empty.getSize() << '\n';
  std::cout << "Пустой: " << (empty.isEmpty() ? "Да" : "Нет") << '\n';
}

int main() {
  runApplication();

  return 0;
}