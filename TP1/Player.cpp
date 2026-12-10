#include "headers/player.h"

#include <iostream>

#include "headers/energy_card.h"
#include "headers/trainer_card.h"

Player::Player() : playerName("Anonymous Player") {}

Player::Player(const std::string &playerName) : playerName(playerName) {}

Player::~Player() {
    for (const auto *card: benchCards) {
        delete card;
    }
    for (const auto *pokemon: actionCards) {
        delete pokemon;
    }
    for (const auto *card: discardPile) {
        delete card;
    }
}

const std::string &Player::getName() const {
    return playerName;
}

void Player::addCardToBench(Card *card) {
    if (card != nullptr) {
        benchCards.push_back(card);
    }
}

void Player::activatePokemonCard(const int benchIndex) {
    if (benchIndex < 0 || benchIndex >= static_cast<int>(benchCards.size())) {
        return;
    }

    auto *pokemon = dynamic_cast<PokemonCard *>(benchCards[benchIndex]);
    if (pokemon == nullptr) {
        return;
    }

    std::cout << playerName << " is activating a Pokemon Card: " << pokemon->getName() << std::endl;

    benchCards.erase(benchCards.begin() + benchIndex);
    actionCards.push_back(pokemon);
}

void Player::attachEnergyCard(const int energyBenchIndex, const int actionIndex) {
    if (energyBenchIndex < 0 || energyBenchIndex >= static_cast<int>(benchCards.size())) {
        return;
    }
    if (actionIndex < 0 || actionIndex >= static_cast<int>(actionCards.size())) {
        return;
    }

    auto *energy = dynamic_cast<EnergyCard *>(benchCards[energyBenchIndex]);
    if (energy == nullptr) {
        return;
    }

    PokemonCard *pokemon = actionCards[actionIndex];
    pokemon->attachEnergy();

    std::cout << playerName << " is attaching Energy Card of type " << energy->getEnergyType()
              << " to the Pokemon " << pokemon->getName() << std::endl;

    benchCards.erase(benchCards.begin() + energyBenchIndex);
    discardPile.push_back(energy);
}

void Player::displayBench() const {
    std::cout << "Bench cards for Player " << playerName << ":" << std::endl;

    for (const auto *card: benchCards) {
        if (card != nullptr) {
            card->displayInfo();
        }
    }
}

void Player::displayAction() const {
    std::cout << "Action cards for Player " << playerName << ":" << std::endl;

    for (const auto *pokemon: actionCards) {
        if (pokemon != nullptr) {
            pokemon->displayInfo();
        }
    }
}

void Player::attack(const int attackerIndex, const int attackIndex, const Player &opponent, const int targetIndex) const {
    if (attackerIndex < 0 || attackerIndex >= static_cast<int>(actionCards.size())) {
        return;
    }
    if (targetIndex < 0 || targetIndex >= static_cast<int>(opponent.actionCards.size())) {
        return;
    }

    const PokemonCard *attacker = actionCards[attackerIndex];
    PokemonCard *target = opponent.actionCards[targetIndex];

    if (attacker->attackCount() < PokemonCard::MAX_ATTACKS) {
        std::cout << "Only " << attacker->attackCount() << " attacks exist." << std::endl;
    }

    if (attackIndex < 0 || attackIndex >= static_cast<int>(attacker->attackCount())) {
        return;
    }

    const auto &attack = attacker->attackAt(attackIndex);
    const int damage = std::get<3>(attack);

    std::cout << playerName << " attacking " << opponent.playerName
              << "'s Pokemon " << target->getName()
              << " with the Pokemon " << attacker->getName()
              << " with its attack: " << std::get<2>(attack) << std::endl;

    std::cout << "Reducing " << damage << " from " << opponent.playerName
              << "'s Pokemon's HP" << std::endl;

    target->takeDamage(damage);

    if (target->isAlive()) {
        std::cout << "Pokemon " << target->getName() << " is still alive" << std::endl;
    } else {
        std::cout << "Pokemon " << target->getName() << " has fainted" << std::endl;
    }
}

void Player::useTrainer(const int benchIndex) {
    if (benchIndex < 0 || benchIndex >= static_cast<int>(benchCards.size())) {
        return;
    }

    auto *trainer = dynamic_cast<TrainerCard *>(benchCards[benchIndex]);
    if (trainer == nullptr) {
        return;
    }

    std::cout << playerName << " is using the Trainer Card to \"" << trainer->getEffect() << "\"" << std::endl;

    trainer->applyEffect(actionCards);

    benchCards.erase(benchCards.begin() + benchIndex);
    discardPile.push_back(trainer);
}
