#include "headers/trainer_card.h"

#include <iostream>

#include "headers/pokemon_card.h"

namespace {
    constexpr auto HEAL_ALL_EFFECT = "heal all your action pokemon";
}

TrainerCard::TrainerCard() : Card("Anonymous Trainer") {}

TrainerCard::TrainerCard(const std::string &trainerName, const std::string &trainerEffect)
    : Card(trainerName), trainerEffect(trainerEffect) {}

void TrainerCard::displayInfo() const {
    std::cout << "Trainer Card - Name: " << cardName << ", Effect: " << trainerEffect << std::endl;
}

void TrainerCard::applyEffect(const std::vector<PokemonCard *> &pokemons) const {
    if (trainerEffect != HEAL_ALL_EFFECT) {
        return;
    }

    for (auto *pokemon: pokemons) {
        if (pokemon != nullptr) {
            pokemon->heal();
        }
    }
}

const std::string &TrainerCard::getEffect() const {
    return trainerEffect;
}
