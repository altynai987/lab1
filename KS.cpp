#include "KS.h"
#include "Utils.h"
#include <iomanip>

void KS::input() {
    std::cout << "Введите название КС: ";
    name = getString();

    std::cout << "Введите всего цехов: ";
    totalShops = GetCorrectNumber(1, 100);

    std::cout << "Введите цехов в работе (0.." << totalShops << "): ";
    workingShops = GetCorrectNumber(0, totalShops);

    std::cout << "Введите класс станции: ";
    stationClass = GetCorrectNumber(1, 100000);
}


void KS::save(std::ostream& out) const {
    out << id << "\n"
        << name << "\n"
        << totalShops << "\n"
        << workingShops << "\n"
        << stationClass << "\n";
}

void KS::load(std::istream& in) {
    std::string idStr, totalStr, workStr, classStr;

    std::getline(in, idStr);
    std::getline(in, name);
    std::getline(in, totalStr);
    std::getline(in, workStr);
    std::getline(in, classStr);

    if (idStr.empty() || name.empty() || totalStr.empty() || workStr.empty() || classStr.empty()) {
        return;
    }

    id = std::stoi(idStr);
    totalShops = std::stoi(totalStr);
    workingShops = std::stoi(workStr);
    stationClass = std::stoi(classStr);
}
std::ostream& operator<<(std::ostream& out, const KS& k) {
    out << "\nКомпрессорная станция" << std::endl;
    out << "ID: " << k.id << std::endl;
    out << "Название: " << k.name << std::endl;
    out << "Всего цехов: " << k.totalShops << std::endl;
    out << "В работе: " << k.workingShops << std::endl;
    out << "Класс: " << k.stationClass << std::endl;
    out << "Процент незадействованных цехов: " << std::fixed << std::setprecision(1) << k.getUnusedPercent() << "%" << std::endl;
    return out;
}