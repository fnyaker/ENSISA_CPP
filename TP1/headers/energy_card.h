#ifndef ENSISA_CPP_POKEMONTRADE_ENERGYCARD_H
#define ENSISA_CPP_POKEMONTRADE_ENERGYCARD_H
#include <string>

#include "card.h"

class EnergyCard : public Card {
public:
    EnergyCard();
    explicit EnergyCard(const std::string &energyType);

    void displayInfo() const override;

    const std::string &getEnergyType() const;

protected:
    std::string energyType;
};


#endif
