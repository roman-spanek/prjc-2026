#include "doprava.h"

namespace {
const double POSTA_CENA = 99.0;
const double POSTA_ZDARMA_OD = 2000.0;
const double KURYR_CENA = 149.0;
const double VYDEJNI_BOX_CENA = 49.0;
}

// ---------- Posta ----------
std::string Posta::nazev() const { return "Posta"; }

double Posta::cena(double hodnotaZbozi) const {
    if (hodnotaZbozi >= POSTA_ZDARMA_OD) {
        return 0;
    }
    return POSTA_CENA;
}

// ---------- Kuryr ----------
std::string Kuryr::nazev() const { return "Kuryr"; }
double Kuryr::cena(double) const { return KURYR_CENA; }

// ---------- OsobniOdber ----------
std::string OsobniOdber::nazev() const { return "Osobni odber"; }
double OsobniOdber::cena(double) const { return 0; }

// ---------- VydejniBox ----------
std::string VydejniBox::nazev() const { return "Vydejni box"; }
double VydejniBox::cena(double) const { return VYDEJNI_BOX_CENA; }
