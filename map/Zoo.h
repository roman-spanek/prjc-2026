//
// Created by roman on 12/16/2026.
//

#ifndef PRJC_2026_ZOO_H
#define PRJC_2026_ZOO_H
#include <iostream>
#include <memory>
#include <map>
#include "Animal.h"

class Zoo {
public:
    Zoo();

    // Destruktor nemusí nic mazat: mapa zničí své prvky a každý unique_ptr
    // při zániku smaže své zvíře.
    ~Zoo();

    // Předání unique_ptr hodnotou = zoo přebírá vlastnictví zvířete.
    void add(std::unique_ptr<Animal> animal);

    // erase smaže prvek z mapy -> zanikne unique_ptr -> zanikne zvíře.
    bool remove(const std::string& name);

    void speak(const std::string& name) const;
    void make_all_speak() const;

private:
    static void print(const Animal& a);
    std::map<std::string, std::unique_ptr<Animal>> animals_;
};
#endif //PRJC_2026_ZOO_H
