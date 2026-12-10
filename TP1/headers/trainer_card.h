#ifndef ENSISA_CPP_POKEMONTRADE_TRAINERCARD_H
#define ENSISA_CPP_POKEMONTRADE_TRAINERCARD_H
#include <string>
#include <vector>

#include "card.h"

class PokemonCard;

class TrainerCard : public Card {
public:
    TrainerCard();
    explicit TrainerCard(const std::string &trainerName, const std::string &trainerEffect = "");

    void displayInfo() const override;

    void applyEffect(const std::vector<PokemonCard *> &pokemons) const;

    const std::string &getEffect() const;

protected:
    std::string trainerEffect;
};


#endif
