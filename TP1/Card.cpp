#include "headers/card.h"

Card::Card() : cardName("Anonymous Card") {}
Card::Card(const std::string &name) : cardName(name) {}

Card::~Card() = default;

const std::string &Card::getName() const {
    return cardName;
}
