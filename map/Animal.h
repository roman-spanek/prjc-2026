#ifndef PRJC_2026_ANIMAL_H
#define PRJC_2026_ANIMAL_H
#include <iostream>
#include <string>

class Animal {
public:
    explicit Animal(std::string name);

    // Virtuální destruktor: zvířata mažeme přes ukazatel na Animal,
    // musí se tedy zavolat destruktor skutečného typu (Dog, Cat, ...).
    virtual ~Animal();

    // Zvířata se nekopírují (zabráníme slicingu i dvojitému smazání).
    Animal(const Animal&) = delete;
    Animal& operator=(const Animal&) = delete;

    const std::string& name() const { return name_; }

    virtual std::string kind() const = 0;   // čistě virtuální = rozhraní
    virtual std::string sound() const = 0;

private:
    std::string name_;
};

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
#endif //PRJC_2026_ANIMAL_H
