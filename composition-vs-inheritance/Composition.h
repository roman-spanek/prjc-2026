//
// Created by roman on 12/03/2026.
//

#ifndef PRJC_2026_COMPOSITION_H
#define PRJC_2026_COMPOSITION_H
#include <memory>
#include <string>
class Speach;

class AnimalComposition {
    std::string name;
    std::unique_ptr<Speach> speach;
public:
    AnimalComposition(std::string _name, std::unique_ptr<Speach> _speach);
    void do_speak() const;
    std::string get_name() const;
};

class Speach {
public:
    virtual const std::string do_speak() const = 0;
    virtual ~Speach() = default;
    //unique_ptr deletes the object through a Speach*, so virtual ~Speach() = default; is required
};

class DogSpeach : public Speach {
public:
    const std::string do_speak() const;
};

class CatSpeach : public Speach {
public:
    const std::string do_speak() const;
};
#endif //PRJC_2026_COMPOSITION_H
