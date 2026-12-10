#ifndef ENSISA_CPP_TPTEST_INTERVENTION_H
#define ENSISA_CPP_TPTEST_INTERVENTION_H

#include <iosfwd>
#include <string>


class Intervention {
public:
    Intervention();

    Intervention(const std::string &date, const std::string &technician, double durationHours, bool isCurative);

    bool operator<(const Intervention &other) const;

    const std::string &getDate() const;
    const std::string &getTechnician() const;
    double getDurationHours() const;
    bool getIsCurative() const;

private:
    std::string date;
    std::string technician;
    double durationHours;
    bool isCurative;
};

std::ostream &operator<<(std::ostream &os, const Intervention &intervention);


#endif
