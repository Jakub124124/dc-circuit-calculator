#include <gtest/gtest.h>
#include <memory>
#include <utility>
#include "obwod.hpp"
#include "rezystor.hpp"
#include "polaczenie_szeregowe.hpp"
#include "polaczenie_rownolegle.hpp"
#include "blad_obwodu.hpp"

namespace {
// 100 + (200 || 300)
std::unique_ptr<ElementObwodu> przyklad() {
    auto rownolegle = std::make_unique<PolaczenieRownolegle>();
    rownolegle->dodaj(std::make_unique<Rezystor>("R2", 200.0));
    rownolegle->dodaj(std::make_unique<Rezystor>("R3", 300.0));

    auto szereg = std::make_unique<PolaczenieSzeregowe>();
    szereg->dodaj(std::make_unique<Rezystor>("R1", 100.0));
    szereg->dodaj(std::move(rownolegle));
    return std::move(szereg);
}
}  // namespace

TEST(Obwod, PustyUkladToBlad) {
    EXPECT_THROW(Obwod(Zrodlo(12.0), nullptr), BladObwodu);
}

TEST(Obwod, PojedynczyRezystor) {
    Obwod o(Zrodlo(12.0), std::make_unique<Rezystor>("R1", 100.0));
    EXPECT_NEAR(o.rezystancjaZastepcza(), 100.0, 1e-9);
    EXPECT_NEAR(o.pradCalkowity(), 0.12, 1e-9);

    Wynik w = o.oblicz();
    EXPECT_NEAR(w.pomiar("R1").napiecie, 12.0, 1e-9);
    EXPECT_NEAR(w.pomiar("R1").prad, 0.12, 1e-9);
    EXPECT_NEAR(w.pomiar("R1").moc(), 1.44, 1e-9);
}

TEST(Obwod, RezystancjaZastepczaPrzykladu) {
    Obwod o(Zrodlo(12.0), przyklad());
    EXPECT_NEAR(o.rezystancjaZastepcza(), 220.0, 1e-9);
    EXPECT_NEAR(o.pradCalkowity(), 12.0 / 220.0, 1e-12);
}

TEST(Obwod, ObliczaPomiaryPrzykladu) {
    Obwod o(Zrodlo(12.0), przyklad());
    Wynik w = o.oblicz();

    EXPECT_EQ(w.pomiary().size(), 3u);
    EXPECT_NEAR(w.pomiar("R1").napiecie, 5.4545454545, 1e-6);
    EXPECT_NEAR(w.pomiar("R2").napiecie, 6.5454545454, 1e-6);
    EXPECT_NEAR(w.pomiar("R3").prad, 0.0218181818, 1e-6);
}

TEST(Obwod, BilansMocyZgadzaSieZeZrodlem) {
    Obwod o(Zrodlo(12.0), przyklad());
    Wynik w = o.oblicz();

    double suma_mocy = 0.0;
    for (const auto& p : w.pomiary()) {
        suma_mocy += p.moc();
    }
    const double moc_zrodla = 12.0 * o.pradCalkowity();
    EXPECT_NEAR(suma_mocy, moc_zrodla, 1e-9);
}

TEST(Obwod, MoznaLiczycWielokrotnie) {
    Obwod o(Zrodlo(12.0), przyklad());
    Wynik pierwszy = o.oblicz();
    Wynik drugi = o.oblicz();
    EXPECT_NEAR(pierwszy.pomiar("R1").napiecie, drugi.pomiar("R1").napiecie, 1e-12);
}

TEST(Obwod, PowtorzonyIdentyfikatorToBlad) {
    auto szereg = std::make_unique<PolaczenieSzeregowe>();
    szereg->dodaj(std::make_unique<Rezystor>("R1", 100.0));
    szereg->dodaj(std::make_unique<Rezystor>("R1", 200.0));
    Obwod o(Zrodlo(12.0), std::move(szereg));
    EXPECT_THROW(o.oblicz(), BladObwodu);
}