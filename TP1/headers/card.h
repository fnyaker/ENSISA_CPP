#ifndef ENSISA_CPP_POKEMONTRADE_CARD_H
#define ENSISA_CPP_POKEMONTRADE_CARD_H
#include <string>


class Card {
public:
    Card();
    explicit Card(const std::string &name);

    virtual ~Card();
    virtual void displayInfo() const = 0;

    [[nodiscard]] const std::string &getName() const;

protected:
    std::string cardName;
};


#endif
