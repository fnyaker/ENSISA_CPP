#ifndef ENSISA_CPP_TPTEST_PUMP_H
#define ENSISA_CPP_TPTEST_PUMP_H

#include <string>

#include "Equipement.h"


class Pump : public Equipement {
public:
    Pump();

    Pump(const std::string &equipementId, const std::string &model, const std::string &site,
         const std::string &nextMaintenanceDate, int commissioningYear, double operatingHours,
         double failureRatePerYear, bool isUnderWarranty, int impellerCount);

    ~Pump() override;

    std::string getType() const override;

    int getImpellerCount() const;
    void setImpellerCount(int impellerCount);

protected:
    void printAdditionalInfo() const override;

private:
    int impellerCount;
};


#endif
