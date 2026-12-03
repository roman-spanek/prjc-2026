//
// Created by roman on 12/03/2026.
//

#include "Inheritance.h"

#include <iostream>
Animal::Animal(std::string _name): name(_name){};

Dog::Dog(std::string _name): Animal(_name){};
Cat::Cat(std::string _name): Animal(_name){};

void Cat::speak() const {
    std::cout << "mnau" <<std::endl;
}

void Dog::speak() const {
    std::cout << "haf"<<std::endl;
}