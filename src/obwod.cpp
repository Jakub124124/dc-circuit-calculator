#include "obwod.hpp"
#include "blad_obwodu.hpp"
#include <utility>

Obwod::Obwod(Zrodlo zrodlo, std::unique_ptr<ElementObwodu> uklad)
    : zrodlo_(zrodlo), uklad_(std::move(uklad)) {
    if (!uklad_) {
        throw BladObwodu("Obwod musi zawierac uklad elementow");
    }
}

double Obwod::rezystancjaZastepcza() const {
    return uklad_->rezystancja();
}

double Obwod::pradCalkowity() const {
    return zrodlo_.napiecie() / rezystancjaZastepcza();
}

Wynik Obwod::oblicz() const {
    Wynik wynik;
    uklad_->rozdziel(zrodlo_.napiecie(), pradCalkowity(), wynik);
    return wynik;
}

const Zrodlo& Obwod::zrodlo() const {
    return zrodlo_;
}