#include <iomanip>
#include <iostream>
#include <string>

#include "blad_obwodu.hpp"
#include "wczytywacz_obwodu.hpp"

namespace {

    void wypiszWyniki(const Obwod& obwod, const Wynik& wynik) {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Napiecie zrodla:       " << obwod.zrodlo().napiecie() << " V\n";
        std::cout << "Rezystancja zastepcza: " << obwod.rezystancjaZastepcza() << " Ohm\n";
        std::cout << "Prad calkowity:        " << obwod.pradCalkowity() * 1000.0 << " mA\n\n";

        std::cout << std::left << std::setw(10) << "Element"
                  << std::right << std::setw(10) << "R [Ohm]"
                  << std::setw(10) << "U [V]"
                  << std::setw(12) << "I [mA]"
                  << std::setw(12) << "P [mW]" << "\n";

        for (const auto& p : wynik.pomiary()) {
            std::cout << std::left << std::setw(10) << p.id
                      << std::right << std::setw(10) << p.rezystancja
                      << std::setw(10) << p.napiecie
                      << std::setw(12) << p.prad * 1000.0
                      << std::setw(12) << p.moc() * 1000.0 << "\n";
        }
    }

}  // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Uzycie: kalkulator <plik.json>\n";
        return 1;
    }

    try {
        const Obwod obwod = WczytywaczObwodu::zPliku(argv[1]);
        const Wynik wynik = obwod.oblicz();
        wypiszWyniki(obwod, wynik);
        return 0;
    } catch (const BladObwodu& e) {
        std::cerr << "Blad: " << e.what() << "\n";
        return 2;
    } catch (const std::exception& e) {
        std::cerr << "Nieoczekiwany blad: " << e.what() << "\n";
        return 3;
    }
}