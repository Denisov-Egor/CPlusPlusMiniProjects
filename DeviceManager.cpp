#include <iostream>
#include <string>

void displayMenu()
{
  std::cout
      << "================================\n"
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

class Device
{
private:
  std::string name;
  std::string manufacturer;
  int serialNumber;
  bool isPowered;

public:
};

void runApplication()
{
  int choice = -1;

  while (choice != 0)
  {
    displayMenu();

    std::cin >> choice;

    switch (choice)
    {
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

int main()
{
  runApplication();
  return 0;
}