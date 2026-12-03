//
// Created by roman on 12/03/2026.
//
#include <vector>

#include "Composition.h"
#include "Inheritance.h"

int main() {

    //inheritance
    Animal * dog = new Dog("Alik");
    Animal * cat = new Cat("Micka");

    std::vector<Animal *> zoo;
    zoo.push_back(dog);
    zoo.push_back(cat);

    for (Animal* animal : zoo) {
        animal->speak();
    }

    //composition
    AnimalComposition dogComp("Alik",std::make_unique<DogSpeach>());
    dogComp.do_speak();
    // Polymorphism works the same as with raw pointers. Objects can also be stored
    // in a vector (they are moved, never copied) and nothing is deleted manually.
    std::vector<AnimalComposition> zooComp;
    zooComp.emplace_back("Alik", std::make_unique<DogSpeach>());
    zooComp.emplace_back("Mourek", std::make_unique<CatSpeach>());
    zooComp.push_back(std::move(dogComp));

    for (const AnimalComposition& animal : zooComp) {
        animal.do_speak();
    }
    return 0;
}
/*
 std::move is only a cast that turns a named variable (an lvalue) into an rvalue, which tells the compiler that this object may be emptied. The actual transfer is done by the move constructor of the target type. Here are the three places it appears in the example.
1. speach(std::move(speach)): required
The parameter speach has a name, so the compiler treats it as an lvalue and would try to copy it. unique_ptr can't be copied, so without std::move you get a compile error. With it, ownership of the Speach object transfers to the member and the parameter is left empty (nullptr).
2. name(std::move(name)): not needed, only an optimization
Without it the code still works, because the string is simply copied instead of moved:
With std::move, the string's internal buffer is taken over. That is cheap, and the parameter is left empty.
Without it, the characters are copied into the member. That is correct but may allocate memory.
This is the "pass by value, then move" idiom. If the caller passes a temporary ("Rex"), it is moved into the parameter and then into the member. If the caller passes an existing string, it is copied once and then moved. Without std::move in the initializer list, you would copy twice.
For short names like "Rex" there is practically no difference, because short strings are stored inside the string object and no heap buffer is involved. For teaching, you can write name(name) or take a const std::string& and copy. Both are correct.
3. zoo.push_back(std::move(dog)): required
It is needed for the same reason as in point 1, because AnimalComposition cannot be copied. After this call, dog is in a valid but unspecified state. Its speach pointer is nullptr, so calling dog.do_speak() would crash. Treat a moved-from object as finished and only destroy it or assign to it.
One trap in the constructor: the parameter name hides the member name. After the initializer list, name in the constructor body would mean the moved-from parameter, not the member. The body in the example is empty, so it is safe. If you add code there, use different parameter names or this->name

push_back takes a finished object. If you only have constructor arguments, you must first build a temporary and the vector then moves it in. emplace_back takes the constructor arguments and builds the element directly inside the vector's memory
*/