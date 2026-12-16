#ifndef PLATBA_H
#define PLATBA_H

#include <string>

// Rozhraní způsobu platby.
class Platba {
public:
    virtual ~Platba() = default;

    virtual std::string nazev() const = 0;
    virtual double poplatek(double castka) const = 0;   // poplatek z placené částky
};

// 2 % z placené částky
class Karta : public Platba {
public:
    std::string nazev() const override;
    double poplatek(double castka) const override;
};

// pevný poplatek 40 Kč
class Dobirka : public Platba {
public:
    std::string nazev() const override;
    double poplatek(double castka) const override;
};

// bez poplatku
class Prevod : public Platba {
public:
    std::string nazev() const override;
    double poplatek(double castka) const override;
};

#endif // PLATBA_H
