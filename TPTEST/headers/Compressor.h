#ifndef ENSISA_CPP_TPTEST_COMPRESSOR_H
#define ENSISA_CPP_TPTEST_COMPRESSOR_H

#include <string>

#include "Equipement.h"


class Compressor : public Equipement {
public:
    Compressor();

    Compressor(const std::string &equipementId, const std::string &model, const std::string &site,
               const std::string &nextMaintenanceDate, int commissioningYear, double operatingHours,
               double failureRatePerYear, bool isUnderWarranty, int stageCount);

    ~Compressor() override;

    std::string getType() const override;

    int getStageCount() const;
    void setStageCount(int stageCount);

protected:
    void printAdditionalInfo() const override;

private:
    int stageCount;
};


#endif
