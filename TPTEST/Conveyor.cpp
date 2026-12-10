#include "headers/Conveyor.h"

#include <iostream>


Conveyor::Conveyor() : Equipement(), beltLengthM(10) {
    model = "joliconvoyeur";
}

Conveyor::Conveyor(const std::string &equipementId, const std::string &model, const std::string &site,
                   const std::string &nextMaintenanceDate, int commissioningYear, double operatingHours,
                   double failureRatePerYear, bool isUnderWarranty, int beltLengthM)
    : Equipement(equipementId, model, site, nextMaintenanceDate, commissioningYear, operatingHours,
                 failureRatePerYear, isUnderWarranty),
      beltLengthM(beltLengthM) {}

Conveyor::~Conveyor() = default;

std::string Conveyor::getType() const {
    return "Conveyor";
}

int Conveyor::getBeltLengthM() const {
    return beltLengthM;
}

void Conveyor::setBeltLengthM(int beltLengthM) {
    this->beltLengthM = beltLengthM;
}

void Conveyor::printAdditionalInfo() const {
    std::cout << ", length : " << beltLengthM << " Meters";
}
