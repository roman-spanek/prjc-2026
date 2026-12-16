#include "platba.h"

namespace {
const double KARTA_PROCENTA = 2.0;
const double DOBIRKA_POPLATEK = 40.0;
}

// ---------- Karta ----------
std::string Karta::nazev() const { return "Karta"; }
double Karta::poplatek(double castka) const { return castka * KARTA_PROCENTA / 100.0; }

// ---------- Dobirka ----------
std::string Dobirka::nazev() const { return "Dobirka"; }
double Dobirka::poplatek(double) const { return DOBIRKA_POPLATEK; }

// ---------- Prevod ----------
std::string Prevod::nazev() const { return "Bankovni prevod"; }
double Prevod::poplatek(double) const { return 0; }
