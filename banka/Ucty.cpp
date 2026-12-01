//
// Created by roman on 12/01/2026.
//

#include "Ucty.h"

const double POPLATEK = 50.0;   // měsíční poplatek běžného účtu
const double UROK = 0.01;       // měsíční úrok spořicího účtu (1 %)

// ---------- Ucet ----------

Ucet::Ucet(const std::string& majitel, double zustatek)
    : m_majitel(majitel), m_zustatek(zustatek) {
    if (zustatek < 0) {
        throw std::invalid_argument("zustatek nesmi byt zaporny");
    }
}

void Ucet::vloz(double castka) {
    if (castka <= 0) {
        throw std::invalid_argument("castka musi byt kladna");
    }
    m_zustatek += castka;
}

void Ucet::vyber(double castka) {
    if (castka <= 0) {
        throw std::invalid_argument("castka musi byt kladna");
    }
    if (castka > limit()) {
        throw NedostatekProstredku(castka, limit());
    }
    m_zustatek -= castka;
}

// ---------- BeznyUcet ----------

BeznyUcet::BeznyUcet(const std::string& majitel, double zustatek, double precerpani)
    : Ucet(majitel, zustatek), m_precerpani(precerpani) {
    if (precerpani < 0) {
        throw std::invalid_argument("precerpani nesmi byt zaporne");
    }
}

double BeznyUcet::limit() const {
    return m_zustatek + m_precerpani;
}

std::string BeznyUcet::typ() const {
    return "Bezny ucet";
}

void BeznyUcet::mesicniUzaverka() {
    m_zustatek -= POPLATEK;
}

// ---------- SporiciUcet ----------

SporiciUcet::SporiciUcet(const std::string& majitel, double zustatek)
    : Ucet(majitel, zustatek) {}

double SporiciUcet::limit() const {
    return m_zustatek;
}

std::string SporiciUcet::typ() const {
    return "Sporici ucet";
}

void SporiciUcet::mesicniUzaverka() {
    m_zustatek += m_zustatek * UROK;
}