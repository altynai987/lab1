#pragma once
#include <iostream>
#include <string>

class Pipe {
private:
    int id;
    std::string name;
    double length;
    int diameter;
    bool inRepair;
    int sourceKsId;
    int targetKsId;

public:
    Pipe() : id(0), length(0), diameter(0), inRepair(false), sourceKsId(-1), targetKsId(-1) {}

    Pipe(int id, const std::string& name, double length, int diameter, bool inRepair)
        : id(id), name(name), length(length), diameter(diameter), inRepair(inRepair), sourceKsId(-1), targetKsId(-1) {
    }

    int getId() const { return id; }
    std::string getName() const { return name; }
    bool getInRepair() const { return inRepair; }
    double getLength() const { return length; }
    int getDiameter() const { return diameter; }

    int getSourceKsId() const { return sourceKsId; }
    int getTargetKsId() const { return targetKsId; }
    bool isConnected() const { return sourceKsId != -1 && targetKsId != -1; }
    bool hasKsConnection(int ksId) const { return sourceKsId == ksId || targetKsId == ksId; }

    void connect(int src, int tgt) { sourceKsId = src; targetKsId = tgt; }
    void disconnect() { sourceKsId = -1; targetKsId = -1; }
    void toggleRepair() { inRepair = !inRepair; }

    void input();
    void save(std::ostream& out) const;
    void load(std::istream& in);

    friend std::ostream& operator<<(std::ostream& out, const Pipe& p);
};