/**
 * @file failai.h
 * @brief Studentų duomenų failų apdorojimo funkcijų deklaracijos.
 */

#ifndef FAILAI_H
#define FAILAI_H

#include "studentas.h"
#include <vector>
#include <list>
#include <string>

/**
 * @brief Nuskaito studentų duomenis į vector konteinerį.
 * @param studentai Konteineris, į kurį įrašomi studentai.
 * @param failoPavadinimas Nuskaitomo failo pavadinimas.
 */
void nuskaitytiFaila(std::vector<Studentas>& studentai,
                    std::string failoPavadinimas);

/**
 * @brief Nuskaito studentų duomenis į list konteinerį.
 * @param studentai Konteineris, į kurį įrašomi studentai.
 * @param failoPavadinimas Nuskaitomo failo pavadinimas.
 */
void nuskaitytiFaila(std::list<Studentas>& studentai,
                    std::string failoPavadinimas);

/**
 * @brief Generuoja studentų duomenų failą.
 * @details Kiekvienam studentui sugeneruojami penki namų
 * darbų pažymiai ir egzamino pažymys nuo 1 iki 10.
 * Failo pavadinimas sudaromas pagal studentų skaičių.
 * @param studentuKiekis Generuojamų studentų skaičius.
 */
void generuotiFaila(int studentuKiekis);

/**
 * @brief Išveda vector konteinerio studentų duomenis į failą.
 * @param studentai Išvedamų studentų konteineris.
 * @param failoPavadinimas Išvesties failo pavadinimas.
 */
void isvestiFaila(const std::vector<Studentas>& studentai,
                 std::string failoPavadinimas);

/**
 * @brief Išveda list konteinerio studentų duomenis į failą.
 * @param studentai Išvedamų studentų konteineris.
 * @param failoPavadinimas Išvesties failo pavadinimas.
 */
void isvestiFaila(const std::list<Studentas>& studentai,
                 std::string failoPavadinimas);

#endif