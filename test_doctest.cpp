#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "studentas.h"
#include <stdexcept>
#include <sstream>
#include <type_traits>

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

TEST_CASE("Kopijavimo konstruktoriaus testas") {
    Studentas originalas("Jonas", "Jonaitis", {8, 9, 10}, 8);
    originalas.skaiciuotiGalutinius();

    Studentas kopija(originalas);

    CHECK(kopija.vardas() == originalas.vardas());
    CHECK(kopija.pavarde() == originalas.pavarde());
    CHECK(kopija.namuDarbai() == originalas.namuDarbai());
    CHECK(kopija.egzaminas() == originalas.egzaminas());
    CHECK(kopija.galutinisVid() == originalas.galutinisVid());
    CHECK(kopija.galutinisMed() == originalas.galutinisMed());
    CHECK(kopija.namuDarbai().data() != originalas.namuDarbai().data());
}

TEST_CASE("Kopijavimo priskyrimo operatoriaus testas") {
    Studentas originalas("Jonas", "Jonaitis", {8, 9, 10}, 8);
    originalas.skaiciuotiGalutinius();

    Studentas kopija;
    kopija = originalas;

    CHECK(kopija.vardas() == originalas.vardas());
    CHECK(kopija.pavarde() == originalas.pavarde());
    CHECK(kopija.namuDarbai() == originalas.namuDarbai());
    CHECK(kopija.egzaminas() == originalas.egzaminas());
    CHECK(kopija.galutinisVid() == originalas.galutinisVid());
    CHECK(kopija.galutinisMed() == originalas.galutinisMed());
    CHECK(kopija.namuDarbai().data() != originalas.namuDarbai().data());
}

TEST_CASE("Abstrakcijos ir paveldejimo testas") {
    CHECK(std::is_abstract<Zmogus>::value);
    CHECK_FALSE(std::is_abstract<Studentas>::value);
    CHECK((std::is_base_of<Zmogus, Studentas>::value));
    CHECK(std::has_virtual_destructor<Zmogus>::value);
}

TEST_CASE("Polimorfizmo testas") {
    Studentas studentas("Jonas", "Jonaitis", {8, 9, 10}, 8);
    studentas.skaiciuotiGalutinius();

    const Zmogus& zmogus = studentas;

    std::ostringstream tiesioginis;
    std::ostringstream polimorfinis;

    tiesioginis << studentas;
    zmogus.spausdinti(polimorfinis);

    CHECK(zmogus.vardas() == "Jonas");
    CHECK(zmogus.pavarde() == "Jonaitis");
    CHECK(tiesioginis.str() == polimorfinis.str());
}

TEST_CASE("Ivesties operatoriaus testas") {
    Studentas studentas;
    std::istringstream ivestis("Jonas Jonaitis 8 9 10 8");

    ivestis >> studentas;

    REQUIRE_FALSE(ivestis.fail());
    CHECK(studentas.vardas() == "Jonas");
    CHECK(studentas.pavarde() == "Jonaitis");
    REQUIRE(studentas.namuDarbai().size() == 3);
    CHECK(studentas.namuDarbai()[0] == 8);
    CHECK(studentas.namuDarbai()[1] == 9);
    CHECK(studentas.namuDarbai()[2] == 10);
    CHECK(studentas.egzaminas() == 8);
}

TEST_CASE("Isvesties operatoriaus testas") {
    Studentas studentas("Jonas", "Jonaitis", {8, 9, 10}, 8);
    studentas.skaiciuotiGalutinius();

    std::ostringstream isvestis;
    isvestis << studentas;

    std::string rezultatas = isvestis.str();

    REQUIRE(rezultatas.size() == 81);
    CHECK(rezultatas.substr(0, 5) == "Jonas");
    CHECK(rezultatas.substr(20, 8) == "Jonaitis");
    CHECK(rezultatas.substr(40, 4) == "8.50");
    CHECK(rezultatas.substr(60, 4) == "8.50");
}
