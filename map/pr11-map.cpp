// =============================================================================
//  Jednoducha ukazka: std::map + polymorfismus + RAII
// =============================================================================
//
//  Uloha: zoo eviduje zvirata podle jmena.
//
//  Co ukazujeme:
//   1. Polymorfismus - abstraktni trida Animal, potomci Dog, Cat, Cow
//   2. std::map      - jmeno -> zvire (klice jsou serazene, hledani je rychle)
//   3. RAII          - mapa drzi std::unique_ptr<Animal>; zvire zanika samo,
//                      kdyz ho z mapy smazeme nebo kdyz zanikne cele zoo.
//                      V programu neni jedine "delete".
//
//  Preklad:  g++ -std=c++17 -Wall -Wextra -pedantic -o zoo zoo_map_demo.cpp
// =============================================================================

#include <iostream>
#include <map>
#include <memory>
#include <string>

// -----------------------------------------------------------------------------
//  Zakladni trida: spolecne rozhrani vsech zvirat
// -----------------------------------------------------------------------------
class Animal {
public:
    explicit Animal(std::string name) : name_(std::move(name)) {
        std::cout << "  + vznika zvire " << name_ << "\n";
    }

    // Virtualni destruktor: zvirata mazeme pres ukazatel na Animal,
    // musi se tedy zavolat destruktor skutecneho typu (Dog, Cat, ...).
    virtual ~Animal() { std::cout << "  - zanika zvire " << name_ << "\n"; }

    // Zvirata se nekopiruji (zabranime slicingu i dvojitemu smazani).
    Animal(const Animal&) = delete;
    Animal& operator=(const Animal&) = delete;

    const std::string& name() const { return name_; }

    virtual std::string kind() const = 0;   // ciste virtualni = rozhrani
    virtual std::string sound() const = 0;

private:
    std::string name_;
};

// -----------------------------------------------------------------------------
//  Potomci: kazdy odpovida po svem (polymorfismus)
// -----------------------------------------------------------------------------
class Dog final : public Animal {
public:
    explicit Dog(std::string name) : Animal(std::move(name)) {}
    std::string kind() const override { return "pes"; }
    std::string sound() const override { return "Haf!"; }
};

class Cat final : public Animal {
public:
    explicit Cat(std::string name) : Animal(std::move(name)) {}
    std::string kind() const override { return "kocka"; }
    std::string sound() const override { return "Mnau!"; }
};

class Cow final : public Animal {
public:
    explicit Cow(std::string name) : Animal(std::move(name)) {}
    std::string kind() const override { return "krava"; }
    std::string sound() const override { return "Buuu!"; }
};

// -----------------------------------------------------------------------------
//  Zoo: "ma" mapu zvirat (kompozice)
// -----------------------------------------------------------------------------
class Zoo {
public:
    Zoo() { std::cout << "Zoo otevreno\n"; }

    // Destruktor nemusi nic mazat: mapa znici sve prvky a kazdy unique_ptr
    // pri zaniku smaze sve zvire.
    ~Zoo() { std::cout << "Zoo se zavira\n"; }

    // Predani unique_ptr hodnotou = zoo prebira vlastnictvi zvirete.
    void add(std::unique_ptr<Animal> animal) {
        const std::string key = animal->name();  // jmeno si opiseme predem
        // try_emplace nic neprepise, pokud klic uz existuje.
        auto [it, inserted] = animals_.try_emplace(key, std::move(animal));
        if (inserted) {
            std::cout << "Pridano: " << it->first << "\n";
        } else {
            // "animal" zustal u nas a zanikne na konci teto funkce.
            std::cout << "Jmeno " << key << " uz existuje, nove zvire se zrusi\n";
        }
    }

    // erase smaze prvek z mapy -> zanikne unique_ptr -> zanikne zvire.
    bool remove(const std::string& name) {
        const bool removed = animals_.erase(name) > 0;
        if (!removed) std::cout << "Zvire " << name << " v zoo neni\n";
        return removed;
    }

    void speak(const std::string& name) const {
        // find hleda, aniz by cokoli do mapy vlozil.
        // (operator[] by u neexistujiciho klice vlozil prazdny unique_ptr!)
        auto it = animals_.find(name);
        if (it == animals_.end()) {
            std::cout << "Zvire " << name << " v zoo neni\n";
            return;
        }
        print(*it->second);   // polymorfni volani pres Animal&
    }

    void make_all_speak() const {
        std::cout << "Zvirata v zoo (" << animals_.size() << "):\n";
        // Mapa je serazena podle klice, takze vypisujeme abecedne.
        for (const auto& [name, animal] : animals_) {
            print(*animal);
        }
    }

private:
    static void print(const Animal& a) {
        std::cout << "  " << a.name() << " (" << a.kind() << "): " << a.sound() << "\n";
    }

    std::map<std::string, std::unique_ptr<Animal>> animals_;
};

// -----------------------------------------------------------------------------
int main_map() {
    {
        Zoo zoo;

        zoo.add(std::make_unique<Dog>("Rex"));
        zoo.add(std::make_unique<Cat>("Micka"));
        zoo.add(std::make_unique<Cow>("Bessie"));
        zoo.add(std::make_unique<Dog>("Rex"));  // duplicita -> zvire se rovnou zrusi

        std::cout << "\n";
        zoo.make_all_speak();
        zoo.speak("Micka");
        zoo.speak("Neznamy");

        std::cout << "\nOdstranujeme Rexe:\n";
        zoo.remove("Rex");
        zoo.make_all_speak();

        std::cout << "\nKonec bloku, zoo zanikne:\n";
        // Poradi, v jakem mapa nici sve prvky, standard nedefinuje.
        // Nespolehejte na nej.
    }
    std::cout << "Konec programu\n";
    return 0;
}