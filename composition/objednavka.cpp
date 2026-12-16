#include "objednavka.h"

#include <iomanip>
#include <iostream>
#include <utility>

Objednavka::Objednavka(std::string zakaznik, std::unique_ptr<Doprava> doprava,
                       std::unique_ptr<Platba> platba)
    : m_zakaznik(std::move(zakaznik)),
      m_doprava(std::move(doprava)),
      m_platba(std::move(platba)) {}

void Objednavka::pridejPolozku(const Produkt& produkt, int mnozstvi) {
    m_polozky.push_back({produkt, mnozstvi});
}

void Objednavka::nastavDopravu(std::unique_ptr<Doprava> doprava) {
    m_doprava = std::move(doprava);
}

void Objednavka::nastavPlatbu(std::unique_ptr<Platba> platba) {
    m_platba = std::move(platba);
}

void Objednavka::nastavSlevu(std::unique_ptr<Sleva> sleva) {
    m_sleva = std::move(sleva);
}

double Objednavka::cenaZbozi() const {
    double soucet = 0;
    for (const Polozka& p : m_polozky) {
        soucet += p.produkt.cena * p.mnozstvi;
    }
    return soucet;
}

// Žádné zjišťování druhu: každá součást se postará sama (polymorfismus).
double Objednavka::cenaPoSleve() const {
    double cena = cenaZbozi();
    if (m_sleva) {
        return m_sleva->aplikuj(cena);
    }
    return cena;
}

double Objednavka::cenaDopravy() const {
    return m_doprava->cena(cenaPoSleve());
}

double Objednavka::poplatekPlatby() const {
    return m_platba->poplatek(cenaPoSleve() + cenaDopravy());
}

double Objednavka::cenaCelkem() const {
    return cenaPoSleve() + cenaDopravy() + poplatekPlatby();
}

void Objednavka::vypis() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << m_zakaznik << "\n"
              << "  zbozi:   " << cenaZbozi() << " Kc\n"
              << "  sleva:   " << (m_sleva ? m_sleva->nazev() : "bez slevy")
              << " (zbozi po sleve " << cenaPoSleve() << " Kc)\n"
              << "  doprava: " << m_doprava->nazev() << " " << cenaDopravy() << " Kc\n"
              << "  platba:  " << m_platba->nazev() << " (poplatek " << poplatekPlatby() << " Kc)\n"
              << "  celkem:  " << cenaCelkem() << " Kc\n";
}
