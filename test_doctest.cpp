#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "studentas.h"
#include <stdexcept>

TEST_CASE("Numatytojo konstruktoriaus testas") {
    Studentas studentas;

    CHECK(studentas.vardas().empty());
    CHECK(studentas.pavarde().empty());
    CHECK(studentas.namuDarbai().empty());
    CHECK(studentas.egzaminas() == 0);
    CHECK(studentas.galutinisVid() == 0.0);
    CHECK(studentas.galutinisMed() == 0.0);
}

TEST_CASE("Parametrizuoto konstruktoriaus testas") {
    Studentas studentas("Jonas", "Jonaitis", {8, 9, 10}, 8);

    CHECK(studentas.vardas() == "Jonas");
    CHECK(studentas.pavarde() == "Jonaitis");
    CHECK(studentas.namuDarbai().size() == 3);
    CHECK(studentas.namuDarbai()[0] == 8);
    CHECK(studentas.namuDarbai()[1] == 9);
    CHECK(studentas.namuDarbai()[2] == 10);
    CHECK(studentas.egzaminas() == 8);
}

TEST_CASE("Neteisingu pazymiu tikrinimas") {
    CHECK_THROWS_AS(
        Studentas("Jonas", "Jonaitis", {8, 15, 9}, 8),
        std::invalid_argument
    );

    CHECK_THROWS_AS(
        Studentas("Jonas", "Jonaitis", {8, 9, 10}, 11),
        std::invalid_argument
    );

    CHECK_THROWS_AS(
        Studentas("Jonas", "Jonaitis", {0, 9, 10}, 8),
        std::invalid_argument
    );

    CHECK_THROWS_AS(
        Studentas("Jonas", "Jonaitis", {8, 9, 10}, 0),
        std::invalid_argument
    );
}

TEST_CASE("Galutiniu balu skaiciavimas") {
    SUBCASE("Nelyginis namu darbu kiekis") {
        Studentas studentas("Jonas", "Jonaitis", {2, 8, 8}, 10);
        studentas.skaiciuotiGalutinius();

        CHECK(studentas.galutinisVid() == doctest::Approx(8.0));
        CHECK(studentas.galutinisMed() == doctest::Approx(9.0));
    }

    SUBCASE("Lyginis namu darbu kiekis") {
        Studentas studentas("Jonas", "Jonaitis", {2, 4, 8, 10}, 8);
        studentas.skaiciuotiGalutinius();

        CHECK(studentas.galutinisVid() == doctest::Approx(7.0));
        CHECK(studentas.galutinisMed() == doctest::Approx(7.0));
    }

    SUBCASE("Nera namu darbu") {
        Studentas studentas("Jonas", "Jonaitis", {}, 10);
        studentas.skaiciuotiGalutinius();

        CHECK(studentas.galutinisVid() == doctest::Approx(5.0));
        CHECK(studentas.galutinisMed() == doctest::Approx(5.0));
    }
}
