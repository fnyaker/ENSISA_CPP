#include "headers/energy_card.h"

#include <iostream>

EnergyCard::EnergyCard() : Card("Energy") {}

EnergyCard::EnergyCard(const std::string &energyType) : Card("Energy"), energyType(energyType) {}

void EnergyCard::displayInfo() const {
    std::cout << "Energy Card - Name: " << cardName << ", Energy type: " << energyType << std::endl;
}

const std::string &EnergyCard::getEnergyType() const {
    return energyType;
}
