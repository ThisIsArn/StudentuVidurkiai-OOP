/**
 * @file zmogus.cpp
 * @brief Bazinės klasės Zmogus metodų realizacija.
 */

#include "zmogus.h"

Zmogus::Zmogus() = default;

Zmogus::Zmogus(const std::string& vardas,
               const std::string& pavarde)
    : vardas_(vardas), pavarde_(pavarde) {}

Zmogus::~Zmogus() = default;