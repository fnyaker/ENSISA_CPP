#ifndef ENSISA_CPP_POKEMONTRADE_PLAYER_H
#define ENSISA_CPP_POKEMONTRADE_PLAYER_H
#include <string>
#include <vector>

#include "card.h"
#include "pokemon_card.h"


class Player {
public:
    Player();
    explicit Player(const std::string &playerName);
    ~Player();

    Player(const Player &) = delete;
    Player &operator=(const Player &) = delete;

    void addCardToBench(Card *card);

    void activatePokemonCard(int benchIndex);
    void attachEnergyCard(int energyBenchIndex, int actionIndex);

    void displayBench() const;
    void displayAction() const;

    void attack(int attackerIndex, int attackIndex, const Player &opponent, int targetIndex) const;
    void useTrainer(int benchIndex);

    const std::string &getName() const;

protected:
    std::string playerName;
    std::vector<Card *> benchCards;
    std::vector<PokemonCard *> actionCards;
    std::vector<Card *> discardPile;
};


#endif
