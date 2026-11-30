#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

void displayMenu() {
  std::cout << "================================\n"
            << "       DEVICE MANAGER\n"
            << "================================\n"

            << "1. Показать список устройств\n"
            << "2. Информация об устройстве\n"
            << "3. Включить устройство\n"
            << "4. Выключить устройство\n"
            << "5. Состояние всех устройств\n"

            << "0. Выход\n"

            << "================================\n"
            << "Выберите действие:\n";
}

class Device {
private:
  std::string name;
  std::string manufacturer;
  int serialNumber;
  bool isPowered;

public:
  Device(const std::string &name, const std::string &manufacturer,
         int serialNumber, bool isPowered)
      : name(name), manufacturer(manufacturer), serialNumber(serialNumber),
        isPowered(isPowered) {
    if (name.empty()) {
      throw std::invalid_argument("Ошибка: название не может быть пустым.");
    }

    if (manufacturer.empty()) {
      throw std::invalid_argument(
          "Ошибка: имя производителя не может быть пустым.");
    }

    if (serialNumber <= 0) {
      throw std::invalid_argument(
          "Ошибка: серийный номер должен быть больше нуля.");
    }
  }

  bool turnOn() {
    if (isPowered) {
      return false;
    }

    isPowered = true;
    return true;
  }

  bool turnOff() {
    if (!isPowered) {
      return false;
    }

    isPowered = false;
    return true;
  }

  const std::string &getName() const { return name; }

  const std::string &getManufacturer() const { return manufacturer; }

  int getSerialNumber() const { return serialNumber; }

  void displayPowerStatus() const {
    if (isPowered) {
      std::cout << "Состояние: включено\n";
    } else {
      std::cout << "Состояние: выключено\n";
    }
  }

  void displayBaseInfo() const {
    std::cout << "Название: " << name << '\n'
              << "Производитель: " << manufacturer << '\n'
              << "Серийный номер: " << serialNumber << '\n';
  }
};

class Computer : public Device {
private:
  std::string processor;
  int ram;

public:
  Computer(const std::string &name, const std::string &manufacturer,
           int serialNumber, bool isPowered, const std::string &processor,
           int ram)
      : Device(name, manufacturer, serialNumber, isPowered),
        processor(processor), ram(ram) {
    if (processor.empty()) {
      throw std::invalid_argument(
          "Ошибка: модель процессора не может быть пустой.");
    }

    if (ram <= 0) {
      throw std::invalid_argument(
          "Ошибка: объём оперативной памяти должен быть больше нуля.");
    }
  }

  const std::string &getProcessor() const { return processor; }

  int getRam() const { return ram; }
};

class Laptop : public Device {
private:
  std::string processor;
  int batteryCapacity;

public:
  Laptop(const std::string &name, const std::string &manufacturer,
         int serialNumber, bool isPowered, const std::string &processor,
         int batteryCapacity)
      : Device(name, manufacturer, serialNumber, isPowered),
        processor(processor), batteryCapacity(batteryCapacity) {}
};

void runApplication() {
  int choice = -1;

  while (choice != 0) {
    displayMenu();

    if (!(std::cin >> choice)) {
      std::cout << "Ошибка: необходимо ввести число.\n";

      if (std::cin.eof()) {
        break;
      }

      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

      continue;
    }

    std::cin >> std::ws;

    if (std::cin.peek() != '\n' && !std::cin.eof()) {
      std::cout << "Ошибка: введите только число.\n";

      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

      continue;
    }

    switch (choice) {
    case 1:

      break;

    case 2:

      break;

    case 3:

      break;

    case 4:

      break;

    case 5:

      break;

    case 0:
      std::cout << "Выход.";
      break;

    default:
      std::cout << "Ошибка: такого варианта нет.\n";
      break;
    }
  }
}

int main() {
  runApplication();
  return 0;
}