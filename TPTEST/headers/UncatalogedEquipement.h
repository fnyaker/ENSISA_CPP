#ifndef ENSISA_CPP_TPTEST_UNCATALOGEDEQUIPEMENT_H
#define ENSISA_CPP_TPTEST_UNCATALOGEDEQUIPEMENT_H

#include <string>

#include "Equipement.h"


class UncatalogedEquipement : public Equipement {
public:
    UncatalogedEquipement();

    UncatalogedEquipement(const std::string &equipementId, const std::string &model, const std::string &site,
                          const std::string &nextMaintenanceDate, int commissioningYear, double operatingHours,
                          double failureRatePerYear, bool isUnderWarranty);

    ~UncatalogedEquipement() override;

    std::string getType() const override;
};


#endif
