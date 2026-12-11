#include <iostream>
#include <memory>
#include <string>

class Device {
private:
  std::string name_;
  bool isOn_ = false;

public:
  explicit Device(const std::string &name) : name_(name) {}

  virtual ~Device() = default;

  const std::string &getName() const { return name_; }

  bool isOn() const { return isOn_; }

  void turnOn() {
    if (isOn_) {
      std::cout << name_ << " уже включено.\n";
      return;
    }

    isOn_ = true;
    std::cout << name_ << " включено.\n";
  }

  void turnOff() {
    if (!isOn_) {
      std::cout << name_ << " уже выключено.\n";
      return;
    }

    isOn_ = false;
    std::cout << name_ << " выключено.\n";
  }

  virtual void getInfo() const = 0;
};

class Computer : public Device {
public:
  Computer() : Device("Компьютер") {}

  void getInfo() const override {
    std::cout << "Тип: компьютер\n";
    std::cout << "Состояние: " << (isOn() ? "Включен" : "Выключен")
              << '\n';
  }
};

class Smartphone : public Device {
public:
  Smartphone() : Device("Смартфон") {}

  void getInfo() const override {
    std::cout << "Тип: смартфон\n";
    std::cout << "Состояние: " << (isOn() ? "Включен" : "Выключен")
              << '\n';
  }
};

class Printer : public Device {
public:
  Printer() : Device("Принтер") {}

  void getInfo() const override {
    std::cout << "Тип: принтер\n";
    std::cout << "Состояние: " << (isOn() ? "Включен" : "Выключен")
              << '\n';
  }
};

std::unique_ptr<Device> createDevice(int choice) {
  switch (choice) {
  case 1:
    return std::make_unique<Computer>();

  case 2:
    return std::make_unique<Smartphone>();

  case 3:
    return std::make_unique<Printer>();

  default:
    return nullptr;
  }
}

void manageDevice(Device &device) {
  int choice = 0;

  while (true) {
    std::cout << "\n=== УПРАВЛЕНИЕ УСТРОЙСТВОМ ===\n"
              << "Устройство: " << device.getName() << '\n'
              << "1. Включить\n"
              << "2. Выключить\n"
              << "3. Информация\n"
              << "0. Назад\n"
              << "\nВыберите действие: ";

    if (!(std::cin >> choice)) {
      std::cout << "Ошибка: некорректный ввод.\n";
      return;
    }

    switch (choice) {
    case 1:
      device.turnOn();
      break;

    case 2:
      device.turnOff();
      break;

    case 3:
      device.getInfo();
      break;

    case 0:
      return;

    default:
      std::cout << "Ошибка: неизвестная команда.\n";
    }
  }
}

void runApplication() {
  int choice = 0;

  std::cout << "=== DEVICE MANAGEMENT SYSTEM ===\n\n"
            << "1. Компьютер\n"
            << "2. Смартфон\n"
            << "3. Принтер\n"
            << "\nВыберите устройство: ";

  if (!(std::cin >> choice)) {
    std::cout << "Ошибка: некорректный ввод.\n";
    return;
  }

  std::unique_ptr<Device> device = createDevice(choice);

  if (device == nullptr) {
    std::cout << "Ошибка: неизвестное устройство.\n";
    return;
  }

  manageDevice(*device);
}

int main() {
  runApplication();
  return 0;
}