//
// Created by roman on 12/16/2026.
//

#include "Animal.h"

Animal::Animal(std::string name) : name_(std::move(name)) {
    std::cout << "  + vznika zvire " << name_ << "\n";
}
Animal::~Animal() { std::cout << "  - zanika zvire " << name_ << "\n"; }