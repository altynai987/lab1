#include "FileManager.h"
#include "Utils.h"
#include "Logger.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <sstream>
#include <unordered_map>

FileManager::FileManager() : nextPipeId(1), nextKsId(1) {}

void FileManager::addPipe(const Pipe& p) {
    Pipe newPipe(nextPipeId++, p.getName(), p.getLength(), p.getDiameter(), p.getInRepair());
    pipes.emplace(newPipe.getId(), newPipe);
    Logger::logAction("Добавлена труба ID: " + std::to_string(newPipe.getId()));
}

void FileManager::addKS(const KS& k) {
    KS newKs(nextKsId++, k.getName(), k.getTotalShops(), k.getWorkingShops(), k.getStationClass());
    stations.emplace(newKs.getId(), newKs);
    Logger::logAction("Добавлена КС ID: " + std::to_string(newKs.getId()));
}

bool FileManager::togglePipeRepair(int id) {
    auto it = pipes.find(id);
    if (it != pipes.end()) {
        it->second.toggleRepair();
        Logger::logAction("Редактирование трубы ID: " + std::to_string(id));
        return true;
    }
    return false;
}

bool FileManager::editKsShop(int id, int action) {
    auto it = stations.find(id);
    if (it != stations.end()) {
        if (action == 1) it->second.changeWorkingShops(1);
        else if (action == 0) it->second.changeWorkingShops(-1);
        Logger::logAction("Редактирование КС ID: " + std::to_string(id));
        return true;
    }
    return false;
}

bool FileManager::deletePipe(int id) {
    if (pipes.erase(id)) {
        Logger::logAction("Удалена труба ID: " + std::to_string(id));
        return true;
    }
    return false;
}

bool FileManager::deleteKS(int id) {
    if (stations.find(id) == stations.end()) return false;

    for (auto& [pid, p] : pipes) {
        if (p.hasKsConnection(id)) {
            p.disconnect();
            Logger::logAction("Труба ID:" + std::to_string(pid) + " отвязана из-за удаления КС ID:" + std::to_string(id));
        }
    }
    stations.erase(id);
    Logger::logAction("Удалена КС ID: " + std::to_string(id));
    return true;
}

std::vector<int> FileManager::findPipes(const std::string& name, int repairStatus) const {
    std::vector<int> result;
    for (const auto& [id, p] : pipes) {
        bool nameMatch = name.empty() || toLower(p.getName()).find(toLower(name)) != std::string::npos;
        bool statusMatch = (repairStatus == 2) || (p.getInRepair() == (repairStatus == 1));
        if (nameMatch && statusMatch) result.push_back(id);
    }
    return result;
}

std::vector<int> FileManager::findStations(const std::string& name, double maxUnusedPercent) const {
    std::vector<int> result;
    for (const auto& [id, k] : stations) {
        bool nameMatch = name.empty() || toLower(k.getName()).find(toLower(name)) != std::string::npos;
        bool percentMatch = k.getUnusedPercent() <= maxUnusedPercent;
        if (nameMatch && percentMatch) result.push_back(id);
    }
    return result;
}

void FileManager::batchEditPipes(const std::vector<int>& ids, int action) {
    for (int id : ids) {
        if (action == 1) {
            auto it = pipes.find(id);
            if (it != pipes.end()) it->second.toggleRepair();
        }
        else if (action == 2) {
            pipes.erase(id);
        }
    }
    Logger::logAction("Пакетное редактирование труб (" + std::to_string(ids.size()) + " шт). Действие: " + std::to_string(action));
}

void FileManager::saveToFile(const std::string& filename) const {
    std::ofstream fout(filename);
    if (!fout.is_open()) { std::cerr << "Ошибка открытия файла!" << std::endl; return; }

    fout << pipes.size() << "\n";
    for (const auto& [id, p] : pipes) p.save(fout);

    fout << stations.size() << "\n";
    for (const auto& [id, k] : stations) k.save(fout);

    fout.close();
    Logger::logAction("Сохранение в файл: " + filename);
}

void FileManager::loadFromFile(const std::string& filename) {
    std::ifstream fin(filename);
    if (!fin.is_open()) { std::cerr << "Ошибка открытия файла!" << std::endl; return; }

    pipes.clear(); stations.clear();
    int pipeCount; fin >> pipeCount; fin.ignore(10000, '\n');
    for (int i = 0; i < pipeCount; ++i) {
        Pipe p; p.load(fin); pipes.emplace(p.getId(), p);
        if (p.getId() >= nextPipeId) nextPipeId = p.getId() + 1;
    }
    int ksCount; fin >> ksCount; fin.ignore(10000, '\n');
    for (int i = 0; i < ksCount; ++i) {
        KS k; k.load(fin); stations.emplace(k.getId(), k);
        if (k.getId() >= nextKsId) nextKsId = k.getId() + 1;
    }
    fin.close();
    Logger::logAction("Загрузка из файла: " + filename);
}

Pipe FileManager::getPipeById(int id) const {
    auto it = pipes.find(id);
    if (it != pipes.end()) return it->second;
    return Pipe();
}

KS FileManager::getKSById(int id) const {
    auto it = stations.find(id);
    if (it != stations.end()) return it->second;
    return KS();
}
void FileManager::addObject() {
    std::cout << "1 - Трубу, 2 - КС: ";
    int choice = GetCorrectNumber(1, 2);
    if (choice == 1) {
        Pipe p; p.input(); addPipe(p);
        std::cout << "Труба добавлена.\n";
    }
    else {
        KS k; k.input(); addKS(k);
        std::cout << "КС добавлена.\n";
    }
}

void FileManager::viewAll() const {
    std::cout << "\n=== ТРУБЫ ===\n";
    std::vector<int> pipeIds;
    for (const auto& [id, p] : pipes) pipeIds.push_back(id);
    std::sort(pipeIds.begin(), pipeIds.end());
    for (int id : pipeIds) std::cout << getPipeById(id);

    std::cout << "\n=== КС ===\n";
    std::vector<int> ksIds;
    for (const auto& [id, k] : stations) ksIds.push_back(id);
    std::sort(ksIds.begin(), ksIds.end());
    for (int id : ksIds) std::cout << getKSById(id);
}

void FileManager::editObject() {
    std::cout << "Что редактировать? 1 - Трубу, 2 - КС: ";
    int type = GetCorrectNumber(1, 2);
    std::cout << "Введите ID: ";
    int id = GetCorrectNumber(1, 10000);

    if (type == 1) {
        if (togglePipeRepair(id)) std::cout << "Статус трубы изменен.\n";
        else std::cout << "Труба не найдена.\n";
    }
    else {
        std::cout << "1 - Запустить цех, 0 - Остановить: ";
        int action = GetCorrectNumber(0, 1);
        if (editKsShop(id, action)) std::cout << "КС обновлена.\n";
        else std::cout << "КС не найдена.\n";
    }
}

void FileManager::searchAndDelete() {
    std::cout << "Что ищем? 1 - Трубы, 2 - КС: ";
    int type = GetCorrectNumber(1, 2);
    std::vector<int> ids;

    if (type == 1) {
        std::cout << "Как искать? 1 - По названию, 2 - По статусу ремонта: ";
        int searchType = GetCorrectNumber(1, 2);
        std::string name = ""; int status = 2;
        if (searchType == 1) {
            std::cout << "Введите название: "; std::getline(std::cin, name);
        }
        else {
            std::cout << "Статус (1-в ремонте, 0-работает): "; status = GetCorrectNumber(0, 1);
        }
        ids = findPipes(name, status);
    }
    else {
        std::cout << "Как искать? 1 - По названию, 2 - По проценту: ";
        int searchType = GetCorrectNumber(1, 2);
        std::string name = ""; double percent = 100.0;
        if (searchType == 1) {
            std::cout << "Введите название: "; std::getline(std::cin, name);
        }
        else {
            std::cout << "Макс. % (0-100): "; percent = GetCorrectNumber(0.0, 100.0);
        }
        ids = findStations(name, percent);
    }

    if (ids.empty()) { std::cout << "Ничего не найдено.\n"; return; }

    std::sort(ids.begin(), ids.end());
    std::cout << "\n=== НАЙДЕНО (" << ids.size() << " шт) ===\n";
    for (int id : ids) {
        if (type == 1) std::cout << getPipeById(id);
        else std::cout << getKSById(id);
    }

    std::cout << "\nЧто сделать?\n1 - Ничего\n2 - Удалить все\nВыбор: ";
    if (GetCorrectNumber(1, 2) == 2) {
        for (int id : ids) {
            if (type == 1) deletePipe(id);
            else deleteKS(id);
        }
        std::cout << "Удалено " << ids.size() << " объектов.\n";
    }
}

void FileManager::batchEdit() {
    std::cout << "Введите ID труб через пробел: ";
    std::string inputLine; std::getline(std::cin, inputLine);
    if (inputLine.empty()) return;

    std::vector<int> ids;
    std::stringstream ss(inputLine);
    int id;
    while (ss >> id) ids.push_back(id);

    if (ids.empty()) return;
    std::cout << "1 - Переключить ремонт, 2 - Удалить: ";
    int action = GetCorrectNumber(1, 2);
    batchEditPipes(ids, action);
    std::cout << "Готово.\n";
}

void FileManager::saveToFileMenu() const {
    std::cout << "Имя файла: ";
    std::string filename = getString();
    saveToFile(filename);
}

void FileManager::loadFromFileMenu() {
    std::cout << "Имя файла: ";
    std::string filename = getString();
    loadFromFile(filename);
}

void FileManager::showLog() const {
    std::cout << "Введите имя лог-файла: ";
    std::string filename; std::getline(std::cin, filename);
    std::ifstream fin(filename);
    if (!fin.is_open()) { std::cout << "Не удалось открыть файл.\n"; return; }
    std::cout << "\n=== ЛОГ ===\n";
    std::string line;
    while (std::getline(fin, line)) std::cout << line << "\n";
    std::cout << "=== КОНЕЦ ===\n";
}
void FileManager::connectPipeToKS() {
    std::cout << "Введите ID КС входа: ";
    int srcId = GetCorrectNumber(1, 10000);
    std::cout << "Введите ID КС выхода: ";
    int tgtId = GetCorrectNumber(1, 10000);

    if (srcId == tgtId) {
        std::cout << "Нельзя соединить КС саму с собой\n";
        return;
    }

    if (stations.find(srcId) == stations.end() || stations.find(tgtId) == stations.end()) {
        std::cout << "Одна из КС не найдена\n"; return;
    }

    std::cout << "Введите диаметр: ";
    int diam = GetCorrectNumber(500, 1400);
    if (diam != 500 && diam != 700 && diam != 1000 && diam != 1400) {
        std::cout << "Неверный диаметр\n"; return;
    }

    for (auto& [id, p] : pipes) {
        if (!p.isConnected() && p.getDiameter() == diam) {
            p.connect(srcId, tgtId);
            std::cout << "КС соединены трубой ID: " << id << "\n";
            Logger::logAction("Соединение КС " + std::to_string(srcId) + " и " + std::to_string(tgtId));
            return;
        }
    }

    std::cout << "Свободной трубы нет. Создать новую? (1-да, 0-нет): ";
    if (GetCorrectNumber(0, 1) == 1) {
        std::cout << "Введите название новой трубы: ";
        std::string newName = getString();

        std::cout << "Введите длину новой трубы: ";
        double len = GetCorrectNumber(0.1, 10000.0);

        Pipe p(nextPipeId++, newName, len, diam, false);
        p.connect(srcId, tgtId);
        pipes.emplace(p.getId(), p);

        std::cout << "Создана и соединена труба ID: " << p.getId() << "\n";
        Logger::logAction("Создана и соединена труба ID: " + std::to_string(p.getId()));
    }
}

void FileManager::disconnectPipe() {
    std::cout << "Введите ID трубы для разрыва связи: ";
    int id = GetCorrectNumber(1, 10000);
    auto it = pipes.find(id);
    if (it != pipes.end()) {
        if (it->second.isConnected()) {
            it->second.disconnect();
            std::cout << "Связь удалена. Труба свободна.\n";
            Logger::logAction("Удалена связь трубы ID: " + std::to_string(id));
        }
        else {
            std::cout << "Труба и так не подключена.\n";
        }
    }
    else {
        std::cout << "Труба не найдена.\n";
    }
}

void FileManager::topologicalSort() {
    std::vector<int> allKs;
    for (const auto& [id, ks] : stations) allKs.push_back(id);
    std::sort(allKs.begin(), allKs.end());

    std::unordered_map<int, std::vector<int>> adj;
    std::unordered_map<int, int> indegree;
    for (int id : allKs) indegree[id] = 0;

    for (const auto& [id, p] : pipes) {
        if (p.isConnected()) {
            adj[p.getSourceKsId()].push_back(p.getTargetKsId());
            indegree[p.getTargetKsId()]++;
        }
    }

    std::vector<int> toProcess;
    for (int id : allKs) {
        if (indegree[id] == 0) toProcess.push_back(id);
    }

    std::vector<int> sorted;

    while (!toProcess.empty()) {
        int u = toProcess.front();
        toProcess.erase(toProcess.begin());
        sorted.push_back(u);

        for (int v : adj[u]) {
            indegree[v]--;
            if (indegree[v] == 0) {
                toProcess.push_back(v);
            }
        }

        std::sort(toProcess.begin(), toProcess.end());
    }

    if (sorted.size() != allKs.size()) {
        std::cout << "В графе есть цикл! Сортировка невозможна.\n";
    }
    else {
        std::cout << "Порядок газа: ";
        for (int id : sorted) std::cout << "КС " << id << " -> ";
        std::cout << "КОНЕЦ\n";
    }
}

void FileManager::viewConnections() const {
    std::cout << "\nСвязи\n";
    bool hasConnections = false;
    for (const auto& [id, p] : pipes) {
        if (p.isConnected()) {
            hasConnections = true;
            std::cout << "Труба ID: " << id
                << " (диаметр " << p.getDiameter() << " мм) "
                << "соединяет КС " << p.getSourceKsId()
                << " -> КС " << p.getTargetKsId() << "\n";
        }
    }
    if (!hasConnections) {
        std::cout << "Связей пока нет. Все трубы свободны.\n";
    }
}