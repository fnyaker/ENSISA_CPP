#include "headers/Equipement.h"

#include <iostream>
#include <stdexcept>


Equipement::Equipement()
    : equipementId("eqp-0000"),
      model("unknown"),
      site("usine"),
      nextMaintenanceDate("2027-01-01"),
      commissioningYear(2000),
      operatingHours(0.0),
      failureRatePerYear(0.0),
      isUnderWarranty(false) {}

Equipement::Equipement(const std::string &equipementId, const std::string &model, const std::string &site,
                       const std::string &nextMaintenanceDate, int commissioningYear, double operatingHours,
                       double failureRatePerYear, bool isUnderWarranty)
    : equipementId(equipementId),
      model(model),
      site(site),
      nextMaintenanceDate(nextMaintenanceDate),
      commissioningYear(commissioningYear),
      operatingHours(operatingHours),
      failureRatePerYear(failureRatePerYear),
      isUnderWarranty(isUnderWarranty) {}

Equipement::Equipement(const Equipement &other)
    : equipementId(other.equipementId),
      model(other.model),
      site(other.site),
      nextMaintenanceDate(other.nextMaintenanceDate),
      commissioningYear(other.commissioningYear),
      operatingHours(other.operatingHours),
      failureRatePerYear(other.failureRatePerYear),
      isUnderWarranty(other.isUnderWarranty),
      history(other.history) {}

Equipement::~Equipement() = default;

bool Equipement::inspect() const {
    if (isUnderWarranty) {
        std::cout << "Equipement " << equipementId << " is under warranty\n";
        return true;
    }
    std::cout << "Inspecting " << equipementId << " after " << operatingHours << " h\n";
    return false;
}

void Equipement::printInfo() const {
    std::cout << "Equipement - Id: " << equipementId
              << ", Model : " << model
              << ", Site : " << site
              << ", Next maintenance : " << nextMaintenanceDate
              << ", Commissioned in : " << commissioningYear
              << ", Operating hours : " << operatingHours
              << ", Failure rate: " << failureRatePerYear << " per year"
              << ", "
              << (isUnderWarranty ? "This equipment is under warranty" : "This equipment is out of warranty");
    printAdditionalInfo();
    std::cout << "\n";
}

bool Equipement::operator<(const Equipement &other) const {
    return nextMaintenanceDate < other.nextMaintenanceDate;
}

void Equipement::addIntervention(Intervention *intervention) {
    if (intervention != nullptr) {
        history.push_back(*intervention);
    }
}

const Intervention &Equipement::operator[](const std::size_t index) const {
    if (index >= history.size()) {
        throw std::out_of_range("Equipement::operator[]: index out of range");
    }
    return history[index];
}

double Equipement::totalDowntime() const {
    double total = 0.0;
    for (const Intervention &intervention : history) {
        total += intervention.getDurationHours();
    }
    return total;
}

const Intervention &Equipement::lastIntervention() const {
    if (history.empty()) {
        throw std::out_of_range("Equipement::lastIntervention: history is empty");
    }
    const Intervention *mostRecent = &history[0];
    for (const Intervention &intervention : history) {
        if (!(intervention < *mostRecent)) {
            mostRecent = &intervention;
        }
    }
    return *mostRecent;
}

const std::string &Equipement::getEquipementId() const {
    return equipementId;
}

const std::string &Equipement::getModel() const {
    return model;
}

const std::string &Equipement::getSite() const {
    return site;
}

const std::string &Equipement::getNextMaintenanceDate() const {
    return nextMaintenanceDate;
}

int Equipement::getCommissioningYear() const {
    return commissioningYear;
}

double Equipement::getOperatingHours() const {
    return operatingHours;
}

double Equipement::getFailureRatePerYear() const {
    return failureRatePerYear;
}

bool Equipement::getIsUnderWarranty() const {
    return isUnderWarranty;
}

void Equipement::setEquipementId(const std::string &equipementId) {
    this->equipementId = equipementId;
}

void Equipement::setModel(const std::string &model) {
    this->model = model;
}

void Equipement::setSite(const std::string &site) {
    this->site = site;
}

void Equipement::setNextMaintenanceDate(const std::string &nextMaintenanceDate) {
    this->nextMaintenanceDate = nextMaintenanceDate;
}

void Equipement::setCommissioningYear(int commissioningYear) {
    this->commissioningYear = commissioningYear;
}

void Equipement::setOperatingHours(double operatingHours) {
    this->operatingHours = operatingHours;
}

void Equipement::setFailureRatePerYear(double failureRatePerYear) {
    this->failureRatePerYear = failureRatePerYear;
}

void Equipement::setIsUnderWarranty(bool isUnderWarranty) {
    this->isUnderWarranty = isUnderWarranty;
}

void Equipement::printAdditionalInfo() const {}
