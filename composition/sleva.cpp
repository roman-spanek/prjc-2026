#include "sleva.h"

#include <algorithm>
#include <sstream>

// ---------- SlevaProcenta ----------

SlevaProcenta::SlevaProcenta(double procenta) : m_procenta(procenta) {}

std::string SlevaProcenta::nazev() const {
    std::ostringstream os;
    os << "Sleva " << m_procenta << " %";
    return os.str();
}

double SlevaProcenta::aplikuj(double cena) const {
    return cena - cena * m_procenta / 100.0;
}

// ---------- SlevaKupon ----------

SlevaKupon::SlevaKupon(double castka) : m_castka(castka) {}

std::string SlevaKupon::nazev() const {
    std::ostringstream os;
    os << "Kupon " << m_castka << " Kc";
    return os.str();
}

double SlevaKupon::aplikuj(double cena) const {
    return std::max(0.0, cena - m_castka);
}
