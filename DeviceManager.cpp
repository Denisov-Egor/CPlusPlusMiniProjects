#include <iostream>
#include <sstream>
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

            << "================================\n";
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
        processor(processor), batteryCapacity(batteryCapacity) {
    if (processor.empty()) {
      throw std::invalid_argument(
          "Ошибка: модель процессора не может быть пустой.");
    }

    if (batteryCapacity <= 0) {
      throw std::invalid_argument(
          "Ошибка: ёмкость аккумулятора должна быть больше нуля.");
    }
  }

  const std::string &getProcessor() const { return processor; }

  int getBatteryCapacity() const { return batteryCapacity; }
};

class Smartphone : public Device {
private:
  int ram;
  int cameraResolution;

public:
  Smartphone(const std::string &name, const std::string &manufacturer,
             int serialNumber, bool isPowered, int ram, int cameraResolution)
      : Device(name, manufacturer, serialNumber, isPowered), ram(ram),
        cameraResolution(cameraResolution) {
    if (ram <= 0) {
      throw std::invalid_argument(
          "Ошибка: объём оперативной памяти должен быть больше нуля.");
    }

    if (cameraResolution <= 0) {
      throw std::invalid_argument(
          "Ошибка: разрешение камеры должно быть больше нуля.");
    }
  }

  int getRam() const { return ram; }

  int getCameraResolution() const { return cameraResolution; }
};

int readInt(const std::string &prompt) {
  while (true) {
    std::cout << prompt;

    std::string line;

    if (!std::getline(std::cin, line)) {
      throw std::runtime_error("Ввод завершён.");
    }

    std::istringstream input(line);

    int value;
    char extra;

    if (input >> value && !(input >> extra)) {
      return value;
    }

    std::cout << "Ошибка: необходимо ввести целое число.\n";
  }
}

int readPositiveInt(const std::string &prompt) {
  while (true) {
    int value = readInt(prompt);

    if (value > 0) {
      return value;
    }

    std::cout << "Ошибка: число должно быть больше нуля.\n";
  }
}

std::string readRequiredString(const std::string &prompt) {
  while (true) {
    std::cout << prompt;

    std::string value;

    if (!std::getline(std::cin, value)) {
      throw std::runtime_error("Ввод завершён.");
    }

    if (value.find_first_not_of(" \t\r\n") != std::string::npos) {
      return value;
    }

    std::cout << "Ошибка: строка не может быть пустой.\n";
  }
}

Computer createComputer() {
  std::cout << "\n=== Создание компьютера ===\n";

  std::string name = readRequiredString("Введите название: ");
  std::string manufacturer = readRequiredString("Введите производителя: ");
  int serialNumber = readPositiveInt("Введите серийный номер: ");
  std::string processor = readRequiredString("Введите процессор: ");
  int ram = readPositiveInt("Введите объём оперативной памяти (ГБ): ");

  return Computer(name, manufacturer, serialNumber, false, processor, ram);
}

Laptop createLaptop() {
  std::cout << "\n=== Создание ноутбука ===\n";

  std::string name = readRequiredString("Введите название: ");
  std::string manufacturer = readRequiredString("Введите производителя: ");
  int serialNumber = readPositiveInt("Введите серийный номер: ");
  std::string processor = readRequiredString("Введите процессор: ");
  int batteryCapacity =
      readPositiveInt("Введите ёмкость аккумулятора (мА·ч): ");

  return Laptop(name, manufacturer, serialNumber, false, processor,
                batteryCapacity);
}

Smartphone createSmartphone() {
  std::cout << "\n=== Создание смартфона ===\n";

  std::string name = readRequiredString("Введите название: ");
  std::string manufacturer = readRequiredString("Введите производителя: ");
  int serialNumber = readPositiveInt("Введите серийный номер: ");
  int ram = readPositiveInt("Введите объём оперативной памяти (ГБ): ");
  int cameraResolution = readPositiveInt("Введите разрешение камеры (Мп): ");

  return Smartphone(name, manufacturer, serialNumber, false, ram,
                    cameraResolution);
}

void displayDevices(const Computer &computer, const Laptop &laptop,
                    const Smartphone &smartphone) {
  std::cout << "\n========== Список устройств ==========\n\n";

  std::cout << "1. " << computer.getName() << '\n'
            << "   Серийный номер: " << computer.getSerialNumber() << "\n\n";

  std::cout << "2. " << laptop.getName() << '\n'
            << "   Серийный номер: " << laptop.getSerialNumber() << "\n\n";

  std::cout << "3. " << smartphone.getName() << '\n'
            << "   Серийный номер: " << smartphone.getSerialNumber() << '\n';
}

int readDeviceNumber() { return readInt("Введите номер устройства: "); }

void displayDeviceInfo(const Computer &computer, const Laptop &laptop,
                       const Smartphone &smartphone) {
  int deviceNumber;

  displayDevices(computer, laptop, smartphone);

  deviceNumber = readDeviceNumber();

  switch (deviceNumber) {
  case 1:
    std::cout << "\n========== Информация об устройстве ==========\n";
    computer.displayBaseInfo();
    std::cout << "Процессор: " << computer.getProcessor() << '\n'
              << "Оперативная память: " << computer.getRam() << " ГБ\n";
    computer.displayPowerStatus();
    break;

  case 2:
    std::cout << "\n========== Информация об устройстве ==========\n";
    laptop.displayBaseInfo();
    std::cout << "Процессор: " << laptop.getProcessor() << '\n'
              << "Ёмкость аккумулятора: " << laptop.getBatteryCapacity()
              << " мА·ч\n";
    laptop.displayPowerStatus();
    break;

  case 3:
    std::cout << "\n========== Информация об устройстве ==========\n";
    smartphone.displayBaseInfo();
    std::cout << "Оперативная память: " << smartphone.getRam() << " ГБ\n"
              << "Разрешение камеры: " << smartphone.getCameraResolution()
              << " Мп\n";
    smartphone.displayPowerStatus();
    break;

  default:
    std::cout << "Ошибка: устройства с таким номером нет.\n";
    break;
  }
}

void turnOnDevice(Computer &computer, Laptop &laptop, Smartphone &smartphone) {
  int deviceNumber;
  bool result = false;

  displayDevices(computer, laptop, smartphone);

  std::cout << "\nВыберите устройство для включения: ";
  deviceNumber = readDeviceNumber();

  switch (deviceNumber) {
  case 1:
    result = computer.turnOn();
    break;

  case 2:
    result = laptop.turnOn();
    break;

  case 3:
    result = smartphone.turnOn();
    break;

  default:
    std::cout << "Ошибка: устройства с таким номером нет.\n";
    return;
  }

  if (result) {
    std::cout << "Устройство успешно включено.\n";
  } else {
    std::cout << "Устройство уже включено.\n";
  }
}

void turnOffDevice(Computer &computer, Laptop &laptop, Smartphone &smartphone) {
  int deviceNumber;
  bool result = false;

  displayDevices(computer, laptop, smartphone);

  std::cout << "\nВыберите устройство для выключения: ";
  deviceNumber = readDeviceNumber();

  switch (deviceNumber) {
  case 1:
    result = computer.turnOff();
    break;

  case 2:
    result = laptop.turnOff();
    break;

  case 3:
    result = smartphone.turnOff();
    break;

  default:
    std::cout << "Ошибка: устройства с таким номером нет.\n";
    return;
  }

  if (result) {
    std::cout << "Устройство успешно выключено.\n";
  } else {
    std::cout << "Устройство уже выключено.\n";
  }
}

void displayAllPowerStatuses(const Computer &computer, const Laptop &laptop,
                             const Smartphone &smartphone) {
  std::cout << "\n========== Состояние устройств ==========\n\n";

  std::cout << computer.getName() << '\n';
  computer.displayPowerStatus();

  std::cout << '\n' << laptop.getName() << '\n';
  laptop.displayPowerStatus();

  std::cout << '\n' << smartphone.getName() << '\n';
  smartphone.displayPowerStatus();
}

void runApplication() {
  Computer computer = createComputer();
  Laptop laptop = createLaptop();
  Smartphone smartphone = createSmartphone();

  int choice = -1;

  while (choice != 0) {
    displayMenu();

    choice = readInt("Выберите действие: ");

    switch (choice) {
    case 1:
      displayDevices(computer, laptop, smartphone);
      break;

    case 2:
      displayDeviceInfo(computer, laptop, smartphone);
      break;

    case 3:
      turnOnDevice(computer, laptop, smartphone);
      break;

    case 4:
      turnOffDevice(computer, laptop, smartphone);
      break;

    case 5:
      displayAllPowerStatuses(computer, laptop, smartphone);
      break;

    case 0:
      std::cout << "Выход.\n";
      break;

    default:
      std::cout << "Ошибка: такого варианта нет.\n";
      break;
    }
  }
}

int main() {
  try {
    runApplication();
  } catch (const std::exception &error) {
    std::cerr << "\nОшибка: " << error.what() << '\n';
    return 1;
  }

  return 0;
}