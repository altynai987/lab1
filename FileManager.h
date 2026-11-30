#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include "Pipe.h"
#include "KS.h"

class FileManager {
private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, KS> stations;
    int nextPipeId = 1;
    int nextKsId = 1;

    void addPipe(const Pipe& p);
    void addKS(const KS& k);
    bool togglePipeRepair(int id);
    bool editKsShop(int id, int action);
    bool deletePipe(int id);
    bool deleteKS(int id);
    std::vector<int> findPipes(const std::string& name, int repairStatus) const;
    std::vector<int> findStations(const std::string& name, double maxUnusedPercent) const;
    void batchEditPipes(const std::vector<int>& ids, int action);
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    Pipe getPipeById(int id) const;
    KS getKSById(int id) const;

public:
    FileManager();

    void addObject();
    void viewAll() const;
    void editObject();
    void searchAndDelete();
    void batchEdit();
    void saveToFileMenu() const;
    void loadFromFileMenu();
    void showLog() const;

    void connectPipeToKS();
    void disconnectPipe();
    void topologicalSort();
    void viewConnections() const;
};