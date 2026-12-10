#include "headers/pokemon_card.h"

#include <iostream>

PokemonCard::PokemonCard() : Card("Anonymous Pokemon") {}

PokemonCard::PokemonCard(const std::string &name) : Card(name) {}

PokemonCard::PokemonCard(const std::string &name,
                         const std::string &type,
                         const std::string &family,
                         const int evolutionLevel,
                         const unsigned int maxHP,
                         int attack1Cost,
                         const std::string &attack1Description,
                         int attack1Damage,
                         int attack2Cost,
                         const std::string &attack2Description,
                         int attack2Damage)
    : Card(name),
      pokemonType(type),
      familyName(family),
      evolutionLevel(evolutionLevel),
      maxHP(maxHP),
      hp(maxHP) {
    attacks.emplace_back(attack1Cost, 0, attack1Description, attack1Damage);

    if (attack2Cost > 0 || !attack2Description.empty() || attack2Damage > 0) {
        attacks.emplace_back(attack2Cost, 0, attack2Description, attack2Damage);
    }
}

void PokemonCard::heal() {
    hp = maxHP;
}

void PokemonCard::attachEnergy() {
    for (auto &attack: attacks) {
        std::get<1>(attack) += 1;
    }
}

void PokemonCard::takeDamage(const int damage) {
    if (damage <= 0) {
        return;
    }

    const auto amount = static_cast<unsigned int>(damage);
    hp = (amount >= hp) ? 0 : hp - amount;
}

bool PokemonCard::isAlive() const {
    return hp > 0;
}

std::size_t PokemonCard::attackCount() const {
    return attacks.size();
}

const PokemonCard::Attack &PokemonCard::attackAt(const std::size_t index) const {
    return attacks.at(index);
}

void PokemonCard::displayInfo() const {
    std::cout << "Pokemon Card - Name: " << cardName
              << ", Type: " << pokemonType
              << ", Evolution Level: " << evolutionLevel
              << " of the family \"" << familyName
              << ", HP: " << hp << "\"" << std::endl;

    std::cout << "Attacks:" << std::endl;

    for (std::size_t i = 0; i < attacks.size(); ++i) {
        const auto &attack = attacks[i];

        std::cout << "Attack #" << i << ":" << std::endl;
        std::cout << "Attack cost: " << std::get<0>(attack) << std::endl;
        std::cout << "Attack current energy storage: " << std::get<1>(attack) << std::endl;
        std::cout << "Attack description: " << std::get<2>(attack) << std::endl;
        std::cout << "Attack damage: " << std::get<3>(attack) << std::endl;
    }
}
