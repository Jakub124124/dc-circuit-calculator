#include "zrodlo.hpp"
#include "blad_obwodu.hpp"
#include <cmath>

Zrodlo::Zrodlo(double napiecie) : napiecie_(napiecie) {
    if (!std::isfinite(napiecie_) || napiecie_ <= 0.0) {
        throw BladObwodu("Napiecie zrodla musi byc dodatnie");
    }
}

double Zrodlo::napiecie() const { return napiecie_; }