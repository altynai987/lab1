#include "Pipe.h"
#include "Utils.h"
#include <iomanip>

void Pipe::input() {
    std::cout << "Введите название трубы: ";
    name = getString();

    std::cout << "Введите длину трубы (км): ";
    length = GetCorrectNumber(0.1, 10000.0);

    std::cout << "Введите диаметр трубы: ";
    diameter = GetCorrectNumber(500, 1400);
    while (diameter != 500 && diameter != 700 && diameter != 1000 && diameter != 1400) {
        std::cout << "Неверный диаметр. Введите 500, 700, 1000 или 1400: ";
        diameter = GetCorrectNumber(500, 1400);
    }

    inRepair = false;
    sourceKsId = -1;
    targetKsId = -1;
}

void Pipe::save(std::ostream& out) const {
    out << id << "\n"
        << name << "\n"
        << length << "\n"
        << diameter << "\n"
        << (inRepair ? 1 : 0) << "\n"
        << sourceKsId << "\n"
        << targetKsId << "\n";
}

void Pipe::load(std::istream& in) {
    std::string idStr, lenStr, diamStr, repairStr, srcStr, tgtStr;

    std::getline(in, idStr);
    std::getline(in, name);
    std::getline(in, lenStr);
    std::getline(in, diamStr);
    std::getline(in, repairStr);
    std::getline(in, srcStr);
    std::getline(in, tgtStr);

    if (idStr.empty() || name.empty() || lenStr.empty() || diamStr.empty() || repairStr.empty()) {
        return;
    }

    id = std::stoi(idStr);
    length = std::stod(lenStr);
    diameter = std::stoi(diamStr);
    inRepair = (repairStr == "1");
    sourceKsId = srcStr.empty() ? -1 : std::stoi(srcStr);
    targetKsId = tgtStr.empty() ? -1 : std::stoi(tgtStr);
}

std::ostream& operator<<(std::ostream& out, const Pipe& p) {
    out << "\nТруба " << std::endl;
    out << "ID: " << p.id << std::endl;
    out << "Название: " << p.name << std::endl;
    out << "Длина: " << p.length << " км" << std::endl;
    out << "Диаметр: " << p.diameter << " мм" << std::endl;
    out << "Статус: " << (p.inRepair ? "В ремонте" : "Работает") << std::endl;
    if (p.isConnected()) {
        out << "Связь: КС " << p.sourceKsId << " -> КС " << p.targetKsId << std::endl;
    }
    else {
        out << "Связь: Свободна" << std::endl;
    }
    return out;
}