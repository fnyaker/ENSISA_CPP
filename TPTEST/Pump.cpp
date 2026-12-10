#include "headers/Pump.h"

#include <iostream>


Pump::Pump()
    : Equipement("eqp-0031", "KSB-200", "Atelier Nord", "2027-03-14", 2019, 19200.0, 4.0, false),
      impellerCount(2) {}

Pump::Pump(const std::string &equipementId, const std::string &model, const std::string &site,
           const std::string &nextMaintenanceDate, int commissioningYear, double operatingHours,
           double failureRatePerYear, bool isUnderWarranty, int impellerCount)
    : Equipement(equipementId, model, site, nextMaintenanceDate, commissioningYear, operatingHours,
                 failureRatePerYear, isUnderWarranty),
      impellerCount(impellerCount) {}

Pump::~Pump() = default;

std::string Pump::getType() const {
    return "Pump";
}

int Pump::getImpellerCount() const {
    return impellerCount;
}

void Pump::setImpellerCount(int impellerCount) {
    this->impellerCount = impellerCount;
}

void Pump::printAdditionalInfo() const {
    std::cout << ", Impellers : " << impellerCount;
}
