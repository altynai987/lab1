#include <iostream>
#include <windows.h>
#include "Utils.h"
#include "Logger.h"
#include "FileManager.h"

void showMenu() {
    std::cout << "\n МЕНЮ \n";
    std::cout << "1. Добавить объект\n";
    std::cout << "2. Просмотреть все объекты\n";
    std::cout << "3. Редактировать объект\n";
    std::cout << "4. Поиск и удаление\n";
    std::cout << "5. Пакетное редактирование\n";
    std::cout << "6. Соединить КС трубой\n";
    std::cout << "7. Удалить связь\n";
    std::cout << "8. Топологическая сортировка\n";
    std::cout << "9. Просмотр связей\n";
    std::cout << "10. Сохранить в файл\n";
    std::cout << "11. Загрузить из файла\n";
    std::cout << "12. Показать лог\n";
    std::cout << "0. Выход\n";
    std::cout << "Выбор: ";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");
    Logger::init();

    FileManager manager;

    while (true) {
        showMenu();
        int choice = GetCorrectNumber(0, 12);

        switch (choice) {
        case 1: manager.addObject(); break;
        case 2: manager.viewAll(); break;
        case 3: manager.editObject(); break;
        case 4: manager.searchAndDelete(); break;
        case 5: manager.batchEdit(); break;
        case 6: manager.connectPipeToKS(); break;
        case 7: manager.disconnectPipe(); break;
        case 8: manager.topologicalSort(); break;
        case 9: manager.viewConnections(); break;
        case 10: manager.saveToFileMenu(); break;
        case 11: manager.loadFromFileMenu(); break;
        case 12: manager.showLog(); break;
        case 0: Logger::shutdown(); return 0;
        }
    }
}