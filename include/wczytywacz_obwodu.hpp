//
// Created by jakub on 3.12.2026.
//

#ifndef DCCIRCUITCALCULATOR_WCZYTYWACZ_OBWODU_HPP
#define DCCIRCUITCALCULATOR_WCZYTYWACZ_OBWODU_HPP

#include <string>
#include "obwod.hpp"

class WczytywaczObwodu {
public:
    static Obwod zTekstu(const std::string& tekst);
    static Obwod zPliku(const std::string& sciezka);
};

#endif //DCCIRCUITCALCULATOR_WCZYTYWACZ_OBWODU_HPP