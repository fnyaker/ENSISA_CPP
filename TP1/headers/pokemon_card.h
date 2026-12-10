#ifndef ENSISA_CPP_POKEMONTRADE_POKEMONCARD_H
#define ENSISA_CPP_POKEMONTRADE_POKEMONCARD_H
#include <cstddef>
#include <tuple>
#include <vector>

#include "card.h"


class PokemonCard : public Card {
public:
    using Attack = std::tuple<int, int, std::string, int>;

    static constexpr int MAX_ATTACKS = 3;

    PokemonCard();
    explicit PokemonCard(const std::string &name);
    PokemonCard(const std::string &name,
                const std::string &type,
                const std::string &family,
                int evolutionLevel,
                unsigned int maxHP,
                int attack1Cost,
                const std::string &attack1Description,
                int attack1Damage,
                int attack2Cost = 0,
                const std::string &attack2Description = "",
                int attack2Damage = 0);

    void displayInfo() const override;

    void heal();

    void attachEnergy();

    void takeDamage(int damage);
    bool isAlive() const;

    std::size_t attackCount() const;
    const Attack &attackAt(std::size_t index) const;

protected:
    std::string pokemonType;
    std::string familyName;
    int evolutionLevel = 0;
    unsigned int maxHP = 0;
    unsigned int hp = 0;
    std::vector<Attack> attacks;
};

#endif
