#ifndef SLEVA_H
#define SLEVA_H

#include <string>

// Rozhraní slevy na zboží.
class Sleva {
public:
    virtual ~Sleva() = default;

    virtual std::string nazev() const = 0;
    virtual double aplikuj(double cena) const = 0;   // cena po slevě
};

// procentuální sleva
class SlevaProcenta : public Sleva {
private:
    double m_procenta;

public:
    explicit SlevaProcenta(double procenta);
    std::string nazev() const override;
    double aplikuj(double cena) const override;
};

// kupon na pevnou částku (cena neklesne pod nulu)
class SlevaKupon : public Sleva {
private:
    double m_castka;

public:
    explicit SlevaKupon(double castka);
    std::string nazev() const override;
    double aplikuj(double cena) const override;
};

#endif // SLEVA_H
