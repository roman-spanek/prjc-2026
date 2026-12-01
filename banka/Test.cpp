//
// Created by roman on 12/01/2026.
//
#include <iostream>
#include <stdexcept>
#include <vector>

#include "Ucty.h"


//Implementujte funkci zkusVybrat v testovacím programu níže. Zavolá ucet.vyber(castka) a při úspěchu vypíše majitele, vybranou částku a nový zůstatek. Zachytává výjimky v tomto pořadí:
//NedostatekProstredku – vypište požadovanou a dostupnou částku.
//std::invalid_argument – vypište, že je částka neplatná.
//std::exception – obecná záloha.
void zkusVybrat1(Ucet& ucet, double castka) {
    // TODO
}

void vypisUcty1(const std::vector<Ucet*>& ucty) {
    for (const Ucet* u : ucty) {
        std::cout << u->typ() << " " << u->majitel()
                  << ": zustatek " << u->zustatek()
                  << ", limit " << u->limit() << "\n";
    }
}
int main1() {
    std::vector<Ucet*> ucty;

    ucty.push_back(new BeznyUcet("Daniela", 1000.0, 500.0));
    ucty.push_back(new SporiciUcet("Petr", 2000.0));

    // neplatny ucet: konstruktor vyhodi vyjimku
    try {
        ucty.push_back(new SporiciUcet("Karel", -100.0));
    } catch (const std::invalid_argument& e) {
        std::cout << "Ucet nelze vytvorit: " << e.what() << "\n";
    }

    vypisUcty1(ucty);

    std::cout << "\n--- vybery ---\n";
    zkusVybrat1(*ucty[0], 1300.0);
    zkusVybrat1(*ucty[0], 300.0);
    zkusVybrat1(*ucty[1], 2500.0);
    zkusVybrat1(*ucty[1], -10.0);
    zkusVybrat1(*ucty[1], 500.0);

    std::cout << "\n--- vklad a uzaverka ---\n";
    ucty[0]->vloz(400.0);
    for (Ucet* u : ucty) {
        u->mesicniUzaverka();
    }
    vypisUcty1(ucty);

    for (Ucet* u : ucty) {
        delete u;
    }
    return 0;
}
