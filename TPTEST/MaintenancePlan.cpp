#include "headers/MaintenancePlan.h"

#include <algorithm>
#include <cstddef>
#include <iostream>


MaintenancePlan::MaintenancePlan() : name("default plan"), equipments() {}

MaintenancePlan::MaintenancePlan(const std::string &name) : name(name), equipments() {}

bool MaintenancePlan::addEquipments(Equipement *equipment) {
    if (equipment == nullptr || equipments.size() >= static_cast<std::size_t>(MAX_EQUIPMENTS)) {
        return false;
    }
    if (searchEquipmentById(equipment->getEquipementId()) != nullptr) {
        return false;
    }
    equipments.push_back(equipment);
    return true;
}

Equipement *MaintenancePlan::searchEquipmentById(const std::string &equipmentId) const {
    for (Equipement *equipment : equipments) {
        if (equipment->getEquipementId() == equipmentId) {
            return equipment;
        }
    }
    return nullptr;
}

bool MaintenancePlan::removeEquipmentById(const std::string &equipmentId) {
    for (std::size_t i = 0; i < equipments.size(); ++i) {
        if (equipments[i]->getEquipementId() == equipmentId) {
            equipments.erase(equipments.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

void MaintenancePlan::listEquipments() const {
    std::cout << "Maintenance plan " << name << ":" << std::endl;
    for (const Equipement *equipment : sortedEquipments()) {
        equipment->printInfo();
    }
}

double MaintenancePlan::averageOperatingHoursByType(const std::string &type) const {
    double total = 0.0;
    int count = 0;
    for (const Equipement *equipment : equipments) {
        if (equipment->getType() == type) {
            total += equipment->getOperatingHours();
            ++count;
        }
    }
    if (count == 0) {
        return 0.0;
    }
    return total / static_cast<double>(count);
}

std::vector<Equipement *> MaintenancePlan::dueBefore(const std::string &date) const {
    std::vector<Equipement *> due;
    for (Equipement *equipment : sortedEquipments()) {
        if (equipment->getNextMaintenanceDate() < date) {
            due.push_back(equipment);
        }
    }
    return due;
}

std::vector<Equipement *> MaintenancePlan::sortedEquipments() const {
    std::vector<Equipement *> sorted = equipments;
    std::stable_sort(sorted.begin(), sorted.end(),
                     [](const Equipement *a, const Equipement *b) { return *a < *b; });
    return sorted;
}

const std::string &MaintenancePlan::getName() const {
    return name;
}

void MaintenancePlan::setName(const std::string &name) {
    this->name = name;
}
