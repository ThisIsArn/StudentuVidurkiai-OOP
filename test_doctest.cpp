#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "studentas.h"

TEST_CASE("Numatytojo konstruktoriaus testas") {
    Studentas studentas;

    CHECK(studentas.vardas().empty());
    CHECK(studentas.pavarde().empty());
    CHECK(studentas.namuDarbai().empty());
    CHECK(studentas.egzaminas() == 0);
    CHECK(studentas.galutinisVid() == 0.0);
    CHECK(studentas.galutinisMed() == 0.0);
}
