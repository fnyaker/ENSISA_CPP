#include "headers/UncatalogedEquipement.h"


UncatalogedEquipement::UncatalogedEquipement() : Equipement() {}

UncatalogedEquipement::UncatalogedEquipement(const std::string &equipementId, const std::string &model,
                                             const std::string &site, const std::string &nextMaintenanceDate,
                                             int commissioningYear, double operatingHours,
                                             double failureRatePerYear, bool isUnderWarranty)
    : Equipement(equipementId, model, site, nextMaintenanceDate, commissioningYear, operatingHours,
                 failureRatePerYear, isUnderWarranty) {}

UncatalogedEquipement::~UncatalogedEquipement() = default;

std::string UncatalogedEquipement::getType() const {
    return "Unknown";
}
