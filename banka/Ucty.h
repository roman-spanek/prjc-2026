//
// Created by roman on 12/01/2026.
//

#ifndef UCTY_H
#define UCTY_H

#include <stdexcept>
#include <string>

// Výjimka: na účtu není dost prostředků. Nese požadovanou a dostupnou částku.
class NedostatekProstredku : public std::runtime_error {
private:
    double m_pozadovano;
    double m_dostupno;
public:
    NedostatekProstredku(double pozadovano, double dostupno)
        : std::runtime_error("nedostatek prostredku"),
          m_pozadovano(pozadovano), m_dostupno(dostupno) {}

    double pozadovano() const { return m_pozadovano; }
    double dostupno() const { return m_dostupno; }
};

// Společný předek všech účtů. Je abstraktní, takže z něj nejde vytvořit objekt.
class Ucet {
private:
    std::string m_majitel;

protected:
    double m_zustatek;      // potomci ho potřebují měnit při měsíční uzávěrce

public:
    Ucet(const std::string& majitel, double zustatek);
    virtual ~Ucet() {}      // virtuální destruktor: delete přes ukazatel na Ucet smaže správný typ

    const std::string& majitel() const { return m_majitel; }
    double zustatek() const { return m_zustatek; }

    // Společné chování všech účtů, napsané jen jednou
    void vloz(double castka);
    void vyber(double castka);          // není virtuální, ale volá virtuální limit()

    // Čistě virtuální: každý druh účtu je musí dodat
    virtual double limit() const = 0;       // kolik lze právě teď vybrat
    virtual std::string typ() const = 0;    // druh účtu

    // Virtuální s výchozím chováním: potomci ho mohou přepsat
    virtual void mesicniUzaverka() = 0;
};

class BeznyUcet : public Ucet {
private:
    double m_precerpani;

public:
    BeznyUcet(const std::string& majitel, double zustatek, double precerpani);

    double limit() const override;
    std::string typ() const override;
    void mesicniUzaverka() override;
};

class SporiciUcet : public Ucet {
public:
    SporiciUcet(const std::string& majitel, double zustatek);

    double limit() const override;
    std::string typ() const override;
    void mesicniUzaverka() override;
};

#endif // UCTY_H
