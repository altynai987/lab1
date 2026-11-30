#pragma once
#include <iostream>
#include <string>

class KS {
private:
    int id;
    std::string name;
    int totalShops;
    int workingShops;
    int stationClass;

public:
    KS() : id(0), totalShops(0), workingShops(0), stationClass(0) {}

    KS(int id, const std::string& name, int totalShops, int workingShops, int stationClass)
        : id(id), name(name), totalShops(totalShops), workingShops(workingShops), stationClass(stationClass) {
    }

    int getId() const { return id; }
    std::string getName() const { return name; }
    int getTotalShops() const { return totalShops; }
    int getWorkingShops() const { return workingShops; }
    int getStationClass() const { return stationClass; }

    void changeWorkingShops(int delta) {
        int newWorking = workingShops + delta;
        if (newWorking >= 0 && newWorking <= totalShops) {
            workingShops = newWorking;
        }
    }

    double getUnusedPercent() const {
        if (totalShops == 0) return 0.0;
        return 100.0 * (totalShops - workingShops) / totalShops;
    }

    void input();
    void save(std::ostream& out) const;
    void load(std::istream& in);
    friend std::ostream& operator<<(std::ostream& out, const KS& k);

};