//
// Created by jakub on 5.12.2026.
//

#ifndef DCCIRCUITCALCULATOR_OBWOD_HPP
#define DCCIRCUITCALCULATOR_OBWOD_HPP

#include <memory>
#include "element_obwodu.hpp"
#include "wynik.hpp"
#include "zrodlo.hpp"

class Obwod {
public:
    Obwod(Zrodlo zrodlo, std::unique_ptr<ElementObwodu> uklad);

    double rezystancjaZastepcza() const;
    double pradCalkowity() const;
    Wynik oblicz() const;
    const Zrodlo& zrodlo() const;

private:
    Zrodlo zrodlo_;
    std::unique_ptr<ElementObwodu> uklad_;
};

#endif //DCCIRCUITCALCULATOR_OBWOD_HPP