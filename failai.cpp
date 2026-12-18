/**
 * @file failai.cpp
 * @brief Studentų duomenų nuskaitymo, generavimo ir išvedimo realizacija.
 */

#include "failai.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <iomanip>

using namespace std;

/**
 * @brief Universali studentų duomenų nuskaitymo funkcija.
 * @details Nuskaito failo antraštę, nustato namų darbų
 * pažymių skaičių ir tikrina studentų įrašų korektiškumą.
 * Nepavykus atidaryti failo, prašoma įvesti kitą pavadinimą.
 * Aptikus netinkamą įrašą, nuskaitymas nutraukiamas,
 * tačiau anksčiau nuskaityti studentai išsaugomi.
 * @tparam Konteineris Studentų konteinerio tipas (vector arba list).
 * @param studentai Konteineris, į kurį pridedami studentai.
 * @param failoPavadinimas Nuskaitomo failo pavadinimas.
 * @see Studentas
 */
template <typename Konteineris>
void nuskaitytiFailaImpl(Konteineris& studentai,
                     string failoPavadinimas) {
    
    ifstream failas;
    failas.open(failoPavadinimas);

    while (!failas) {
        cout << "Nepavyko atidaryti failo. Bandykite dar karta: ";
        cin >> failoPavadinimas;

        failas.clear();
        failas.open(failoPavadinimas);
    }

    string antraste;
    getline(failas, antraste);

    stringstream ss(antraste);
    string stulpelis;
    int ndKiekis = 0;

    while (ss >> stulpelis) {
        if (stulpelis.substr(0, 2) == "ND") {
            ndKiekis++;
        }
    }

    Studentas studentas;
    size_t irasoNumeris = 1;

    while (failas >> ws && !failas.eof()) {
        if (!(failas >> studentas) ||
            studentas.namuDarbai().size() != static_cast<size_t>(ndKiekis)) {
            cerr << "Klaida skaitant studento irasa Nr. "
                 << irasoNumeris << endl;
            break;
        }

        studentai.push_back(studentas);
        irasoNumeris++;
    }

    failas.close();
}

void nuskaitytiFaila(std::vector<Studentas>& studentai,
                    std::string failoPavadinimas) {
    nuskaitytiFailaImpl(studentai, failoPavadinimas);
}

void nuskaitytiFaila(std::list<Studentas>& studentai,
                    std::string failoPavadinimas) {
    nuskaitytiFailaImpl(studentai, failoPavadinimas);
}

void generuotiFaila(int studentuKiekis) {
    string failoPavadinimas = "generuoti" +
                             to_string(studentuKiekis) + ".txt";

    ofstream failas(failoPavadinimas);

    if (!failas) {
        cout << "Nepavyko sukurti failo.\n";
        return;
    }

    failas << "Vardas Pavarde ND1 ND2 ND3 ND4 ND5 Egzaminas\n";

    for (int i = 1; i <= studentuKiekis; i++) {
        failas << "Vardas" << i << " Pavarde" << i;

        for (int j = 0; j < 5; j++) {
            failas << " " << rand() % 10 + 1;
        }

        failas << " " << rand() % 10 + 1 << "\n";
    }

    failas.close();

    if (!failas) {
        cout << "Klaida irasant duomenis i faila.\n";
        return;
    }

    cout << "Sukurtas failas: " << failoPavadinimas << endl;
}

/**
 * @brief Universali studentų duomenų išvedimo į failą funkcija.
 * @details Sukuria failą su antrašte ir išveda studentų
 * duomenis naudodama polimorfinį spausdinti() metodą.
 * Išvedami vardai, pavardės ir abu apskaičiuoti galutiniai
 * pažymiai. Esamas išvesties failas perrašomas.
 * @tparam Konteineris Studentų konteinerio tipas (vector arba list).
 * @param studentai Išvedamų studentų konteineris.
 * @param failoPavadinimas Išvesties failo pavadinimas.
 * @see Zmogus::spausdinti()
 */
template <typename Konteineris>
void isvestiFailaImpl(const Konteineris& studentai,
                  string failoPavadinimas) {

    ofstream failas(failoPavadinimas);

    if (!failas) {
        cout << "Nepavyko sukurti failo.\n";
        return;
    }

    failas << left
           << setw(20) << "Vardas"
           << setw(20) << "Pavarde"
           << setw(20) << "Galutinis (Vid.)"
           << "Galutinis (Med.)\n";

    for (const Studentas& studentas : studentai) {
        const Zmogus& zmogus = studentas;
        zmogus.spausdinti(failas);
        failas << "\n";
    }
    
    failas.close();
}

void isvestiFaila(const std::vector<Studentas>& studentai,
                  std::string failoPavadinimas) {
    isvestiFailaImpl(studentai, failoPavadinimas);
}

void isvestiFaila(const std::list<Studentas>& studentai,
                  std::string failoPavadinimas) {
    isvestiFailaImpl(studentai, failoPavadinimas);
}