#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <string>
#include "wczytywacz_obwodu.hpp"
#include "blad_pliku.hpp"
#include "blad_obwodu.hpp"

namespace {
const std::string POPRAWNY = R"json({
  "zrodlo": { "napiecie": 12 },
  "uklad": {
    "typ": "szereg",
    "elementy": [
      { "typ": "rezystor", "id": "R1", "wartosc": 100 },
      { "typ": "rownolegle", "elementy": [
        { "typ": "rezystor", "id": "R2", "wartosc": 200 },
        { "typ": "rezystor", "id": "R3", "wartosc": 300 }
      ]}
    ]
  }
})json";
}  // namespace

TEST(Wczytywacz, PoprawnyObwod) {
    Obwod o = WczytywaczObwodu::zTekstu(POPRAWNY);
    EXPECT_NEAR(o.rezystancjaZastepcza(), 220.0, 1e-9);
    EXPECT_NEAR(o.zrodlo().napiecie(), 12.0, 1e-9);

    Wynik w = o.oblicz();
    EXPECT_EQ(w.pomiary().size(), 3u);
    EXPECT_NEAR(w.pomiar("R2").napiecie, 6.5454545454, 1e-6);
}

TEST(Wczytywacz, PojedynczyRezystor) {
    Obwod o = WczytywaczObwodu::zTekstu(R"json({
        "zrodlo": { "napiecie": 5 },
        "uklad": { "typ": "rezystor", "id": "R1", "wartosc": 50 }
    })json");
    EXPECT_NEAR(o.pradCalkowity(), 0.1, 1e-9);
}

TEST(Wczytywacz, ZepsutyJsonToBladPliku) {
    EXPECT_THROW(WczytywaczObwodu::zTekstu("{ to nie jest json"), BladPliku);
}

TEST(Wczytywacz, BrakZrodlaToBladPliku) {
    EXPECT_THROW(WczytywaczObwodu::zTekstu(R"json({
        "uklad": { "typ": "rezystor", "id": "R1", "wartosc": 50 }
    })json"), BladPliku);
}

TEST(Wczytywacz, BrakUkladuToBladPliku) {
    EXPECT_THROW(WczytywaczObwodu::zTekstu(R"json({ "zrodlo": { "napiecie": 5 } })json"),
                 BladPliku);
}

TEST(Wczytywacz, NieznanyTypToBladPliku) {
    EXPECT_THROW(WczytywaczObwodu::zTekstu(R"json({
        "zrodlo": { "napiecie": 5 },
        "uklad": { "typ": "cewka", "id": "L1", "wartosc": 50 }
    })json"), BladPliku);
}

TEST(Wczytywacz, WartoscNieBedacaLiczbaToBladPliku) {
    EXPECT_THROW(WczytywaczObwodu::zTekstu(R"json({
        "zrodlo": { "napiecie": 5 },
        "uklad": { "typ": "rezystor", "id": "R1", "wartosc": "sto" }
    })json"), BladPliku);
}

TEST(Wczytywacz, PustePolaczenieToBladPliku) {
    EXPECT_THROW(WczytywaczObwodu::zTekstu(R"json({
        "zrodlo": { "napiecie": 5 },
        "uklad": { "typ": "szereg", "elementy": [] }
    })json"), BladPliku);
}

TEST(Wczytywacz, PowtorzoneIdToBladPliku) {
    EXPECT_THROW(WczytywaczObwodu::zTekstu(R"json({
        "zrodlo": { "napiecie": 5 },
        "uklad": { "typ": "szereg", "elementy": [
            { "typ": "rezystor", "id": "R1", "wartosc": 10 },
            { "typ": "rezystor", "id": "R1", "wartosc": 20 }
        ]}
    })json"), BladPliku);
}

TEST(Wczytywacz, UjemnyRezystorToBladObwodu) {
    EXPECT_THROW(WczytywaczObwodu::zTekstu(R"json({
        "zrodlo": { "napiecie": 5 },
        "uklad": { "typ": "rezystor", "id": "R1", "wartosc": -10 }
    })json"), BladObwodu);
}

TEST(Wczytywacz, BladPlikuJestBledemObwodu) {
    EXPECT_THROW(WczytywaczObwodu::zTekstu("{"), BladObwodu);
}

TEST(Wczytywacz, BrakPlikuToBladPliku) {
    EXPECT_THROW(WczytywaczObwodu::zPliku("takiego_pliku_nie_ma.json"), BladPliku);
}

TEST(Wczytywacz, WczytujeZPliku) {
    const auto sciezka = std::filesystem::temp_directory_path() / "test_obwod_wczytywacz.json";
    {
        std::ofstream plik(sciezka);
        plik << POPRAWNY;
    }
    Obwod o = WczytywaczObwodu::zPliku(sciezka.string());
    EXPECT_NEAR(o.rezystancjaZastepcza(), 220.0, 1e-9);
    std::filesystem::remove(sciezka);
}