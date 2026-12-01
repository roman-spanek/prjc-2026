#include <iostream>
#include <stdexcept>
#include <vector>

#include "Ucty.h"

// Pokusí se vybrat peníze. Chyby zachytí, vypíše je a program pokračuje.
void zkusVybrat(Ucet& ucet, double castka) {
    try {
        ucet.vyber(castka);
        std::cout << ucet.majitel() << ": vybrano " << castka
                  << ", zustatek " << ucet.zustatek() << "\n";
    } catch (const NedostatekProstredku& e) {       // nejspecifičtější výjimka první
        std::cout << ucet.majitel() << ": " << e.what()
                  << " (pozadovano " << e.pozadovano()
                  << ", dostupno " << e.dostupno() << ")\n";
    } catch (const std::invalid_argument& e) {
        std::cout << ucet.majitel() << ": neplatna castka (" << e.what() << ")\n";
    } catch (const std::exception& e) {             // obecná záloha až nakonec
        std::cout << ucet.majitel() << ": neocekavana chyba (" << e.what() << ")\n";
    }catch (...) {

    }
}

// Stejný kód pro všechny druhy účtů
void vypisUcty(const std::vector<Ucet*>& ucty) {
    for (const Ucet* u : ucty) {
        std::cout << u->typ() << " " << u->majitel()
                  << ": zustatek " << u->zustatek()
                  << ", limit " << u->limit() << "\n";
    }
}

int main() {
    std::vector<Ucet*> ucty;                 // ukazatele, aby fungoval polymorfismus

    // 1-2) založení účtů
    ucty.push_back(new BeznyUcet("Daniela", 1000.0, 500.0));
    ucty.push_back(new SporiciUcet("Petr", 2000.0));

    // 3) neplatný účet: konstruktor vyhodí výjimku, objekt nevznikne
    try {
        ucty.push_back(new SporiciUcet("Karel", -100.0));
    } catch (const std::invalid_argument& e) {
        std::cout << "Ucet nelze vytvorit: " << e.what() << "\n";
    }

    // 4) výpis
    vypisUcty(ucty);

    // 5-9) výběry, některé selžou
    std::cout << "\n--- vybery ---\n";
    zkusVybrat(*ucty[0], 1300.0);
    zkusVybrat(*ucty[0], 300.0);
    zkusVybrat(*ucty[1], 2500.0);
    zkusVybrat(*ucty[1], -10.0);
    zkusVybrat(*ucty[1], 500.0);

    // 10-12) vklad, uzávěrka všech účtů a výpis
    std::cout << "\n--- vklad a uzaverka ---\n";
    ucty[0]->vloz(400.0);
    for (Ucet* u : ucty) {
        u->mesicniUzaverka();                // každý druh účtu naloží po svém
    }
    vypisUcty(ucty);

    // úklid
    for (Ucet* u : ucty) {
        delete u;
    }
    return 0;
}