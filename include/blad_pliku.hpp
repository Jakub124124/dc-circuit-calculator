//
// Created by jakub on 3.12.2026.
//

#ifndef DCCIRCUITCALCULATOR_BLAD_PLIKU_HPP
#define DCCIRCUITCALCULATOR_BLAD_PLIKU_HPP

#include <string>
#include "blad_obwodu.hpp"

class BladPliku : public BladObwodu {
public:
    explicit BladPliku(const std::string& komunikat)
        : BladObwodu(komunikat) {}
};

#endif //DCCIRCUITCALCULATOR_BLAD_PLIKU_HPP