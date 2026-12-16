#include "Zoo.h"
#include <iostream>
#include "Animal.h"
#include <memory>

int main() {
    {
        Zoo zoo;

        zoo.add(std::make_unique<Dog>("Rex"));
        zoo.add(std::make_unique<Cat>("Micka"));
        zoo.add(std::make_unique<Cow>("Bessie"));
        zoo.add(std::make_unique<Dog>("Rex"));  // duplicita -> zvíře se rovnou zruší

        std::cout << "\n";
        zoo.make_all_speak();
        zoo.speak("Micka");
        zoo.speak("Neznamy");

        std::cout << "\nOdstranujeme Rexe:\n";
        zoo.remove("Rex");
        zoo.make_all_speak();

        std::cout << "\nKonec bloku, zoo zanikne:\n";
        // Pořadí, v jakém mapa ničí své prvky, standard nedefinuje.
        // Nespoléhejte na něj.
    }
    std::cout << "Konec programu\n";
    return 0;
}
