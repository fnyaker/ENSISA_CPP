#include "headers/Compressor.h"

#include <iostream>


Compressor::Compressor() : Equipement(), stageCount(1) {
    model = "jolicompresseur";
}

Compressor::Compressor(const std::string &equipementId, const std::string &model, const std::string &site,
                       const std::string &nextMaintenanceDate, int commissioningYear, double operatingHours,
                       double failureRatePerYear, bool isUnderWarranty, int stageCount)
    : Equipement(equipementId, model, site, nextMaintenanceDate, commissioningYear, operatingHours,
                 failureRatePerYear, isUnderWarranty),
      stageCount(stageCount) {}

Compressor::~Compressor() = default;

std::string Compressor::getType() const {
    return "Compressor";
}

int Compressor::getStageCount() const {
    return stageCount;
}

void Compressor::setStageCount(int stageCount) {
    this->stageCount = stageCount;
}

void Compressor::printAdditionalInfo() const {
    std::cout << ", Stages : " << stageCount;
}
