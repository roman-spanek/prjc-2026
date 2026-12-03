//
// Created by roman on 12/03/2026.
//

#ifndef PRJC_2026_INHERITANCE_H
#define PRJC_2026_INHERITANCE_H
#include <string>

class Animal {
protected:
    std::string name;
public:
    Animal(std::string _name);
    virtual void speak() const = 0;
    const std::string getName() const;
};

class Cat : public Animal {
public:
    Cat(const std::string _name);
    void speak() const;
};
class Dog : public Animal {
public:
    Dog(const std::string _name);
    void speak() const;
};
#endif //PRJC_2026_INHERITANCE_H
