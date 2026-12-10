#ifndef ENSISA_CPP_TPTEST_EQUIPEMENT_H
#define ENSISA_CPP_TPTEST_EQUIPEMENT_H

#include <cstddef>
#include <string>
#include <vector>

#include "Intervention.h"


class Equipement {
public:
    Equipement();

    Equipement(const std::string &equipementId, const std::string &model, const std::string &site,
               const std::string &nextMaintenanceDate, int commissioningYear, double operatingHours,
               double failureRatePerYear, bool isUnderWarranty);

    Equipement(const Equipement &other);

    virtual ~Equipement();

    virtual std::string getType() const = 0;

    bool inspect() const;

    void printInfo() const;

    bool operator<(const Equipement &other) const;

    void addIntervention(Intervention *intervention);

    const Intervention &operator[](std::size_t index) const;

    double totalDowntime() const;

    const Intervention &lastIntervention() const;

    const std::string &getEquipementId() const;
    const std::string &getModel() const;
    const std::string &getSite() const;
    const std::string &getNextMaintenanceDate() const;
    int getCommissioningYear() const;
    double getOperatingHours() const;
    double getFailureRatePerYear() const;
    bool getIsUnderWarranty() const;

    void setEquipementId(const std::string &equipementId);
    void setModel(const std::string &model);
    void setSite(const std::string &site);
    void setNextMaintenanceDate(const std::string &nextMaintenanceDate);
    void setCommissioningYear(int commissioningYear);
    void setOperatingHours(double operatingHours);
    void setFailureRatePerYear(double failureRatePerYear);
    void setIsUnderWarranty(bool isUnderWarranty);

protected:
    virtual void printAdditionalInfo() const;

    std::string equipementId;
    std::string model;
    std::string site;
    std::string nextMaintenanceDate;
    int commissioningYear;
    double operatingHours;
    double failureRatePerYear;
    bool isUnderWarranty;
    std::vector<Intervention> history;
};


#endif
