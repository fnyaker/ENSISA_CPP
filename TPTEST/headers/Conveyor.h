#ifndef ENSISA_CPP_TPTEST_CONVEYOR_H
#define ENSISA_CPP_TPTEST_CONVEYOR_H

#include <string>

#include "Equipement.h"


class Conveyor : public Equipement {
public:
    Conveyor();

    Conveyor(const std::string &equipementId, const std::string &model, const std::string &site,
             const std::string &nextMaintenanceDate, int commissioningYear, double operatingHours,
             double failureRatePerYear, bool isUnderWarranty, int beltLengthM);

    ~Conveyor() override;

    std::string getType() const override;

    int getBeltLengthM() const;
    void setBeltLengthM(int beltLengthM);

protected:
    void printAdditionalInfo() const override;

private:
    int beltLengthM;
};


#endif
