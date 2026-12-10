#include "headers/Intervention.h"

#include <ostream>


Intervention::Intervention()
    : date("2027-01-01"),
      technician("unknown"),
      durationHours(0.0),
      isCurative(false) {}

Intervention::Intervention(const std::string &date, const std::string &technician, double durationHours,
                           bool isCurative)
    : date(date),
      technician(technician),
      durationHours(durationHours),
      isCurative(isCurative) {}

bool Intervention::operator<(const Intervention &other) const {
    return date < other.date;
}

const std::string &Intervention::getDate() const {
    return date;
}

const std::string &Intervention::getTechnician() const {
    return technician;
}

double Intervention::getDurationHours() const {
    return durationHours;
}

bool Intervention::getIsCurative() const {
    return isCurative;
}

std::ostream &operator<<(std::ostream &os, const Intervention &intervention) {
    os << "[" << intervention.getDate() << "] " << intervention.getTechnician() << " - "
       << intervention.getDurationHours() << "h ("
       << (intervention.getIsCurative() ? "curative" : "preventive") << ")";
    return os;
}
