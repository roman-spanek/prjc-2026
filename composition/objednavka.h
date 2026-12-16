#ifndef OBJEDNAVKA_H
#define OBJEDNAVKA_H

#include <memory>
#include <string>
#include <vector>

#include "doprava.h"
#include "platba.h"
#include "sleva.h"

struct Produkt {
    std::string nazev;
    double cena;
};

struct Polozka {
    Produkt produkt;
    int mnozstvi;
};

// Objednávka je jediná (nepolymorfní) třída. Různé chování získává KOMPOZICÍ:
// vlastní objekty pro dopravu, platbu a slevu a jejich výpočty jen využívá.
// Nemá potomky, varianty objednávek se nevytvářejí děděním.
//
// Vlastnictví: objednávka své součásti výhradně vlastní (std::unique_ptr) a smaže je
// automaticky (RAII). Díky tomu nepotřebuje destruktor, je přesouvatelná, ale ne
// kopírovatelná (pravidlo nuly).
class Objednavka {
private:
    std::string m_zakaznik;
    std::vector<Polozka> m_polozky;
    std::unique_ptr<Doprava> m_doprava;
    std::unique_ptr<Platba> m_platba;
    std::unique_ptr<Sleva> m_sleva;         // nullptr = bez slevy

public:
    Objednavka(std::string zakaznik, std::unique_ptr<Doprava> doprava,
               std::unique_ptr<Platba> platba);

    void pridejPolozku(const Produkt& produkt, int mnozstvi);

    // Součásti lze za běhu vyměnit (původní se smaže).
    void nastavDopravu(std::unique_ptr<Doprava> doprava);
    void nastavPlatbu(std::unique_ptr<Platba> platba);
    void nastavSlevu(std::unique_ptr<Sleva> sleva);

    double cenaZbozi() const;        // součet položek
    double cenaPoSleve() const;      // zboží po slevě
    double cenaDopravy() const;      // dopravné z ceny po slevě
    double poplatekPlatby() const;   // poplatek z (zboží po slevě + doprava)
    double cenaCelkem() const;

    void vypis() const;
};

#endif // OBJEDNAVKA_H
