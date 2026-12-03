//
// Created by roman on 12/03/2026.
//
#include "Composition.h"
#include <iostream>
#include <ostream>

AnimalComposition::AnimalComposition(std::string _name, std::unique_ptr<Speach> _speach):
name(std::move(_name)), speach(std::move(_speach)) {
    //changing from std::unique_ptr<Speach> _speach to std::shared_ptr<Speach> _speach
    //you will need to use std::moveand just copy as speach(_speach)
}

void AnimalComposition::do_speak() const {
    std::cout << name << " makes: " << speach->do_speak() << std::endl;
}

const std::string DogSpeach::do_speak() const {
    return "Haf!";
}

const std::string CatSpeach::do_speak() const {
    return "Mnau!";
}
