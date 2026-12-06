#include "wczytywacz_obwodu.hpp"
#include "blad_pliku.hpp"
#include "rezystor.hpp"
#include "polaczenie_szeregowe.hpp"
#include "polaczenie_rownolegle.hpp"
#include "zrodlo.hpp"

#include <nlohmann/json.hpp>
#include <fstream>
#include <memory>
#include <set>
#include <sstream>
#include <utility>

namespace {

using json = nlohmann::json;

const json& wymagane(const json& j, const std::string& klucz) {
    if (!j.is_object() || !j.contains(klucz)) {
        throw BladPliku("Brak wymaganego pola: " + klucz);
    }
    return j.at(klucz);
}

double liczba(const json& j, const std::string& klucz) {
    const json& wartosc = wymagane(j, klucz);
    if (!wartosc.is_number()) {
        throw BladPliku("Pole '" + klucz + "' musi byc liczba");
    }
    return wartosc.get<double>();
}

std::string tekst(const json& j, const std::string& klucz) {
    const json& wartosc = wymagane(j, klucz);
    if (!wartosc.is_string()) {
        throw BladPliku("Pole '" + klucz + "' musi byc tekstem");
    }
    return wartosc.get<std::string>();
}

std::unique_ptr<ElementObwodu> zbuduj(const json& j, std::set<std::string>& uzyte_id) {
    const std::string typ = tekst(j, "typ");

    if (typ == "rezystor") {
        const std::string id = tekst(j, "id");
        if (!uzyte_id.insert(id).second) {
            throw BladPliku("Powtorzony identyfikator elementu: " + id);
        }
        return std::make_unique<Rezystor>(id, liczba(j, "wartosc"));
    }

    if (typ == "szereg" || typ == "rownolegle") {
        const json& lista = wymagane(j, "elementy");
        if (!lista.is_array()) {
            throw BladPliku("Pole 'elementy' musi byc lista");
        }
        if (lista.empty()) {
            throw BladPliku("Polaczenie '" + typ + "' nie zawiera elementow");
        }
        if (typ == "szereg") {
            auto polaczenie = std::make_unique<PolaczenieSzeregowe>();
            for (const auto& element : lista) {
                polaczenie->dodaj(zbuduj(element, uzyte_id));
            }
            return polaczenie;
        }
        auto polaczenie = std::make_unique<PolaczenieRownolegle>();
        for (const auto& element : lista) {
            polaczenie->dodaj(zbuduj(element, uzyte_id));
        }
        return polaczenie;
    }

    throw BladPliku("Nieznany typ elementu: " + typ);
}

}  // namespace

Obwod WczytywaczObwodu::zTekstu(const std::string& tresc) {
    try {
        const json dane = json::parse(tresc);
        const Zrodlo zrodlo(liczba(wymagane(dane, "zrodlo"), "napiecie"));
        std::set<std::string> uzyte_id;
        auto uklad = zbuduj(wymagane(dane, "uklad"), uzyte_id);
        return Obwod(zrodlo, std::move(uklad));
    } catch (const json::exception& e) {
        throw BladPliku(std::string("Niepoprawny JSON: ") + e.what());
    }
}

Obwod WczytywaczObwodu::zPliku(const std::string& sciezka) {
    std::ifstream plik(sciezka);
    if (!plik) {
        throw BladPliku("Nie mozna otworzyc pliku: " + sciezka);
    }
    std::ostringstream bufor;
    bufor << plik.rdbuf();
    return zTekstu(bufor.str());
}