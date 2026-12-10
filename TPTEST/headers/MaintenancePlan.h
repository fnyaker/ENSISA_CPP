#ifndef ENSISA_CPP_TPTEST_MAINTENANCEPLAN_H
#define ENSISA_CPP_TPTEST_MAINTENANCEPLAN_H

#include <string>
#include <vector>

#include "Equipement.h"


class MaintenancePlan {
public:
    static constexpr int MAX_EQUIPMENTS = 10;

    MaintenancePlan();

    explicit MaintenancePlan(const std::string &name);

    bool addEquipments(Equipement *equipment);

    Equipement *searchEquipmentById(const std::string &equipmentId) const;

    bool removeEquipmentById(const std::string &equipmentId);

    void listEquipments() const;

    double averageOperatingHoursByType(const std::string &type) const;

    std::vector<Equipement *> dueBefore(const std::string &date) const;

    const std::string &getName() const;

    void setName(const std::string &name);

private:
    std::vector<Equipement *> sortedEquipments() const;

    std::string name;
    std::vector<Equipement *> equipments;
};


#endif
