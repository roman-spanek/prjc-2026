#ifndef DOPRAVA_H
#define DOPRAVA_H

#include <string>

// Rozhraní způsobu dopravy. Objednávka ho má jako svou součást (kompozice)
// a nezajímá ji, o jaký konkrétní druh jde.
class Doprava {
public:
    virtual ~Doprava() = default;

    virtual std::string nazev() const = 0;
    virtual double cena(double hodnotaZbozi) const = 0;   // dopravné pro danou hodnotu zboží
};

// 99 Kč, od 2000 Kč (včetně) zdarma
class Posta : public Doprava {
public:
    std::string nazev() const override;
    double cena(double hodnotaZbozi) const override;
};

// vždy 149 Kč
class Kuryr : public Doprava {
public:
    std::string nazev() const override;
    double cena(double hodnotaZbozi) const override;
};

// zdarma
class OsobniOdber : public Doprava {
public:
    std::string nazev() const override;
    double cena(double hodnotaZbozi) const override;
};

// Rozšíření (bonus): přidání nového způsobu dopravy nevyžaduje změnu třídy Objednavka.
// vždy 49 Kč
class VydejniBox : public Doprava {
public:
    std::string nazev() const override;
    double cena(double hodnotaZbozi) const override;
};

#endif // DOPRAVA_H
