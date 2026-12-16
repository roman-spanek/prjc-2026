#include <iostream>
#include <memory>
#include <vector>

#include "objednavka.h"

int main() {
    const Produkt klavesnice{"Klavesnice", 1200};
    const Produkt mys{"Mys", 400};
    const Produkt monitor{"Monitor", 5000};
    const Produkt kabel{"Kabel", 100};

    // Všechny objednávky jsou stejného typu, liší se jen složením.
    std::vector<Objednavka> objednavky;

    objednavky.emplace_back("Jana", std::make_unique<Posta>(), std::make_unique<Karta>());
    objednavky.back().pridejPolozku(klavesnice, 1);
    objednavky.back().pridejPolozku(mys, 2);
    objednavky.back().nastavSlevu(std::make_unique<SlevaProcenta>(10));

    objednavky.emplace_back("Petr", std::make_unique<Kuryr>(), std::make_unique<Dobirka>());
    objednavky.back().pridejPolozku(monitor, 1);
    objednavky.back().nastavSlevu(std::make_unique<SlevaKupon>(200));

    objednavky.emplace_back("Eva", std::make_unique<OsobniOdber>(), std::make_unique<Prevod>());
    objednavky.back().pridejPolozku(kabel, 3);

    objednavky.emplace_back("Karel", std::make_unique<Posta>(), std::make_unique<Dobirka>());
    objednavky.back().pridejPolozku(mys, 1);

    objednavky.emplace_back("Lucie", std::make_unique<Posta>(), std::make_unique<Prevod>());
    objednavky.back().pridejPolozku(monitor, 1);

    std::cout << "=== Objednavky ===\n";
    for (const Objednavka& o : objednavky) {
        o.vypis();
    }

    // Za běhu vyměníme součásti objednávky (Karel).
    std::cout << "\n=== Karel zmenil dopravu a platbu ===\n";
    objednavky[3].nastavDopravu(std::make_unique<OsobniOdber>());
    objednavky[3].nastavPlatbu(std::make_unique<Karta>());
    objednavky[3].vypis();

    // Bonus: nový způsob dopravy bez zásahu do třídy Objednavka.
    std::cout << "\n=== Bonus: Vydejni box ===\n";
    objednavky.emplace_back("Marie", std::make_unique<VydejniBox>(), std::make_unique<Prevod>());
    objednavky.back().pridejPolozku(kabel, 5);
    objednavky.back().vypis();

    return 0;
}
