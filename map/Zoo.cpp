//
// Created by roman on 12/16/2026.
//

#include "Zoo.h"
Zoo::Zoo() { std::cout << "Zoo otevreno\n"; }

// Destruktor nemusi nic mazat: mapa zniči své prvky a každý unique_ptr
// pri zaniku smaže své zvire.
Zoo::~Zoo() { std::cout << "Zoo se zavira\n"; }

// Predani unique_ptr hodnotou = zoo prebira vlastnictvi zvirete.
void Zoo::add(std::unique_ptr<Animal> animal) {
    const std::string key = animal->name();  // jméno si opiseme predem
    // try_emplace nic neprepise, pokud klič už existuje.
    auto [it, inserted] = animals_.try_emplace(key, std::move(animal));
    if (inserted) {
        std::cout << "Pridano: " << it->first << "\n";
    } else {
        // "animal" zůstal u nas a zanikne na konci této funkce.
        std::cout << "Jmeno " << key << " uz existuje, nové zvire se zrusi\n";
    }
}

bool Zoo::remove(const std::string& name) {
    const bool removed = animals_.erase(name) > 0;
    if (!removed) std::cout << "Zvire " << name << " v zoo neni\n";
    return removed;
}

void Zoo::speak(const std::string& name) const {
    // find hleda, aniž by cokoli do mapy vložil.
    // (operator[] by u neexistujiciho kliče vložil prazdný unique_ptr!)
    auto it = animals_.find(name);
    if (it == animals_.end()) {
        std::cout << "Zvire " << name << " v zoo neni\n";
        return;
    }
    print(*it->second);   // polymorfni volani pres Animal&
}

void Zoo::make_all_speak() const {
    std::cout << "Zvirata v zoo (" << animals_.size() << "):\n";
    // Mapa je serazena podle kliče, takže vypisujeme abecedně.
    for (const auto& [name, animal] : animals_) {
        print(*animal);
    }
}

void Zoo::print(const Animal& a) {
    std::cout << "  " << a.name() << " (" << a.kind() << "): " << a.sound() << "\n";
}