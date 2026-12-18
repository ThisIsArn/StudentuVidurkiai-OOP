/**
 * @mainpage StudentuVidurkiai-OOP v2.0
 * 
 * @section aprasymas Programos aprasymas
 * 
 * Programa skirta studentu duomenu apdorojimui,
 * galutiniu balu skaiciavimui, rusiavimui ir skirstymui.
 * 
 * @section strukturos Programos struktura
 * 
 * - Zmogus - abstrakti bazine klase.
 * - Studentas - is Zmogus klases paveldinti klase.
 * - Failu apdorojimo funkcijos - duomenu nuskaitymas,
 *   generavimas ir rezultatu isvedimas.
 * - Pagrindine programa - konteineriu valdymas,
 *   rusiavimas ir studentu skirstymo strategijos.
 * 
 * @section testavimas Testavimas
 * 
 * Programos klases testuojamos naudojant assert
 * ir doctest vienetiniu testu karkasa.
 * 
 * @section dokumentacija Dokumentacija
 * 
 * Dokumentacija sugeneruota naudojant Doxygen
 */

/**
 * @file main.cpp
 * @brief Pagrindinės studentų duomenų apdorojimo funkcijos.
 * @details Realizuojamas studentų rūšiavimas, skirstymas,
 * atminties vertinimas ir programos valdymas.
 */

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iterator>
#include <type_traits>
#include <limits>
#include "studentas.h"
#include "failai.h"

using namespace std;

/**
 * @brief Rūšiuoja vector konteinerio studentus.
 * @details Naudojamas std::sort algoritmas.
 * Atliekama O(n log n) palyginimų.
 * @tparam Palyginimas Palyginimo funkcijos tipas.
 * @param studentai Rūšiuojamų studentų konteineris.
 * @param palyginimas Studentų palyginimo funkcija.
 */
template <typename Palyginimas>
void rusiuotiStudentus(vector<Studentas>& studentai,
                       Palyginimas palyginimas) {
    sort(studentai.begin(), studentai.end(), palyginimas);
}

/**
 * @brief Rūšiuoja list konteinerio studentus.
 * @details Naudojamas std::list::sort metodas,
 * kuris rūšiuoja elementus jų nekopijuodamas.
 * Atliekama O(n log n) palyginimų.
 * @tparam Palyginimas Palyginimo funkcijos tipas.
 * @param studentai Rūšiuojamų studentų konteineris.
 * @param palyginimas Studentų palyginimo funkcija.
 */
template <typename Palyginimas>
void rusiuotiStudentus(list<Studentas>& studentai,
                       Palyginimas palyginimas) {
    studentai.sort(palyginimas);
}

/**
 * @brief Pirmoji studentų skirstymo strategija.
 * @details Studentai kopijuojami į du atskirus konteinerius.
 * Originalus studentų konteineris nekeičiamas.
 * Laiko sudėtingumas O(n), laikant kopijavimo kainą pastovia.
 * @tparam Konteineris Studentų konteinerio tipas.
 * @param studentai Pradinis studentų konteineris.
 * @param vargsiukai Studentai, kurių galutinis pažymys mažesnis už 5.
 * @param kietiakai Studentai, kurių galutinis pažymys ne mažesnis už 5.
 * @param vertinimoBudas 1 - vidurkis, 2 - mediana.
 */
template <typename Konteineris>
void skirstyti1(const Konteineris& studentai,
                Konteineris& vargsiukai,
                Konteineris& kietiakai,
                int vertinimoBudas) {
    for (const Studentas& studentas : studentai) {
        double galutinis;

        if (vertinimoBudas == 1) {
            galutinis = studentas.galutinisVid();
        }
        else {
            galutinis = studentas.galutinisMed();
        }

        if (galutinis < 5.0) {
            vargsiukai.push_back(studentas);
        }
        else {
            kietiakai.push_back(studentas);
        }
    }
}

/**
 * @brief Antroji studentų skirstymo strategija naudojant vector.
 * @details Silpnesni studentai kopijuojami į vargsiukų
 * konteinerį ir pašalinami iš pradinio konteinerio.
 * Stipresni studentai lieka pradiniame konteineryje.
 * Blogiausiu atveju laiko sudėtingumas O(n^2),
 * nes erase() perstumia likusius elementus.
 * @param studentai Pradinis studentų konteineris.
 * @param vargsiukai Silpnesnių studentų konteineris.
 * @param vertinimoBudas 1 - vidurkis, 2 - mediana.
 */
void skirstyti2(vector<Studentas>& studentai,
                vector<Studentas>& vargsiukai,
                int vertinimoBudas) {
    auto it = studentai.begin();

    while (it != studentai.end()) {
        double galutinis;

        if (vertinimoBudas == 1) {
            galutinis = it->galutinisVid();
        }
        else {
            galutinis = it->galutinisMed();
        }

        if (galutinis < 5.0) {
            vargsiukai.push_back(*it);
            it = studentai.erase(it);
        }
        else {
            ++it;
        }
    }
}

/**
 * @brief Antroji studentų skirstymo strategija naudojant list.
 * @details Silpnesni studentai kopijuojami į vargsiukų
 * konteinerį ir pašalinami iš pradinio konteinerio.
 * Stipresni studentai lieka pradiniame konteineryje.
 * Laiko sudėtingumas O(n), laikant kopijavimo kainą pastovia,
 * nes vieno list elemento pašalinimas atliekamas per O(1).
 * @param studentai Pradinis studentų konteineris.
 * @param vargsiukai Silpnesnių studentų konteineris.
 * @param vertinimoBudas 1 - vidurkis, 2 - mediana.
 */
void skirstyti2(list<Studentas>& studentai,
                list<Studentas>& vargsiukai,
                int vertinimoBudas) {
    auto it = studentai.begin();

    while (it != studentai.end()) {
        double galutinis;

        if (vertinimoBudas == 1) {
            galutinis = it->galutinisVid();
        }
        else {
            galutinis = it->galutinisMed();
        }

        if (galutinis < 5.0) {
            vargsiukai.push_back(*it);
            it = studentai.erase(it);
        }
        else {
            ++it;
        }
    }
}

/**
 * @brief Optimizuota studentų skirstymo strategija naudojant vector.
 * @details Naudojami std::count_if, reserve(), std::copy_if
 * ir std::remove_copy_if.
 * Išankstinis atminties rezervavimas sumažina papildomų
 * atminties perskirstymų poreikį.
 * Originalus konteineris nekeičiamas.
 * Laiko sudėtingumas O(n), laikant kopijavimo kainą pastovia.
 * @param studentai Pradinis studentų konteineris.
 * @param vargsiukai Silpnesnių studentų konteineris.
 * @param kietiakai Stipresnių studentų konteineris.
 * @param vertinimoBudas 1 - vidurkis, 2 - mediana.
 */
void skirstyti3(const vector<Studentas>& studentai,
                vector<Studentas>& vargsiukai,
                vector<Studentas>& kietiakai,
                int vertinimoBudas) {

    auto silpnas = [vertinimoBudas](const Studentas& studentas) {
        double galutinis = (vertinimoBudas == 1)
            ? studentas.galutinisVid()
            : studentas.galutinisMed();

        return galutinis < 5.0;
    };

    size_t kiekis = count_if(studentai.begin(),
                             studentai.end(), silpnas);

    vargsiukai.reserve(kiekis);
    kietiakai.reserve(studentai.size() - kiekis);

    copy_if(studentai.begin(), studentai.end(),
            back_inserter(vargsiukai), silpnas);

    remove_copy_if(studentai.begin(), studentai.end(),
                   back_inserter(kietiakai), silpnas);
}

/**
 * @brief Optimizuota studentų skirstymo strategija naudojant list.
 * @details Naudojamas splice() metodas, kuris perkelia
 * silpnesnių studentų mazgus nekopijuodamas objektų.
 * Stipresni studentai lieka pradiniame konteineryje.
 * Trečiasis funkcijos argumentas nenaudojamas.
 * Laiko sudėtingumas O(n).
 * @param studentai Pradinis studentų konteineris.
 * @param vargsiukai Silpnesnių studentų konteineris.
 * @param vertinimoBudas 1 - vidurkis, 2 - mediana.
 */
void skirstyti3(list<Studentas>& studentai,
                list<Studentas>& vargsiukai,
                list<Studentas>&,
                int vertinimoBudas) {
    auto it = studentai.begin();

    while (it != studentai.end()) {
        double galutinis = (vertinimoBudas == 1)
            ? it->galutinisVid() : it->galutinisMed();

        if (galutinis < 5.0) {
            auto silpnas = it++;
            vargsiukai.splice(vargsiukai.end(), studentai, silpnas);
        }
        else {
            ++it;
        }
    }
}

/**
 * @brief Apytiksliai įvertina vector konteinerio užimamą atmintį.
 * @details Įvertinamas konteinerio dydis, rezervuota vieta
 * Studentas objektams ir namų darbų pažymių vektoriams.
 * Neįtraukiamos papildomos string atminties sąnaudos
 * ir atminties skirstytuvo pridėtinės sąnaudos.
 * @param studentai Vertinamas studentų konteineris.
 * @return Apytikslis atminties dydis baitais.
 */
size_t atmintiesDydis(const vector<Studentas>& studentai) {
    size_t dydis = sizeof(studentai);
    dydis += studentai.capacity() * sizeof(Studentas);

    for (const Studentas& studentas : studentai) {
        dydis += studentas.namuDarbai().capacity() * sizeof(int);
    }

    return dydis;
}

/**
 * @brief Apytiksliai įvertina list konteinerio užimamą atmintį.
 * @details Įvertinamas konteinerio dydis, Studentas objektai,
 * dvi rodyklės kiekvienam mazgui ir namų darbų vektoriai.
 * Neįtraukiamos papildomos string atminties sąnaudos
 * ir atminties skirstytuvo pridėtinės sąnaudos.
 * @param studentai Vertinamas studentų konteineris.
 * @return Apytikslis atminties dydis baitais.
 */
size_t atmintiesDydis(const list<Studentas>& studentai) {
    size_t dydis = sizeof(studentai);
    dydis += studentai.size() * (sizeof(Studentas) + 2 * sizeof(void*));

    for (const Studentas& studentas : studentai) {
        dydis += studentas.namuDarbai().capacity() * sizeof(int);
    }

    return dydis;
}

/**
 * @brief Vykdo pagrindinę studentų duomenų apdorojimo programą.
 * @details Valdo duomenų įvestį, failų generavimą,
 * galutinių pažymių skaičiavimą, rūšiavimą, skirstymą,
 * vykdymo laiko matavimą ir atminties vertinimą.
 * Rezultatai išvedami į failus ir, esant numatytoms
 * sąlygoms, į konsolę.
 * @tparam Konteineris Studentų konteinerio tipas (vector arba list).
 * @return 0 įprastai užbaigus funkciją, 1 aptikus
 * tam tikrus netinkamus naudotojo pasirinkimus.
 */
template <typename Konteineris>
int vykdytiPrograma() {
    srand(time(nullptr));

    Konteineris studentai;

    int duomenuBudas;

    cout << "Pasirinkite duomenu ivedimo buda:\n";
    cout << "1 - Ivesti studentus\n";
    cout << "2 - Nuskaityti studentus is failo\n";
    cout << "3 - Generuoti studentu failus\n";
    cout << "Pasirinkimas: ";
    cin >> duomenuBudas;

    if (duomenuBudas == 1) {
        char darStudentas = 't';

        while (darStudentas == 't' || darStudentas == 'T') {
            vector<int> namuDarbai;
            int egzaminas = 0;
    
            cout << "Iveskite studento varda: ";
            string vardas;
            cin >> vardas;

            cout << "Iveskite studento pavarde: ";
            string pavarde;
            cin >> pavarde;

            int ivedimoBudas;

            cout << "\nPasirinkite pazymiu ivedimo buda:\n";
            cout << "1 - Ivesti pazymius ranka\n";
            cout << "2 - Generuoti pazymius atsitiktinai\n";
            cout << "Pasirinkimas: ";
            cin >> ivedimoBudas;

            if (ivedimoBudas == 1) {
                int pazymys;
                char pasirinkimas;

                do {
                    cout << "Iveskite namu darbu pazymi: ";

                    while (!(cin >> pazymys) || pazymys < 1 || pazymys > 10) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Neteisingas pazymys. Iveskite skaiciu nuo 1 iki 10: ";
                    }

                    namuDarbai.push_back(pazymys);

                    cout << "Ar norite ivesti dar viena pazymi? (t/n): ";
                    cin >> pasirinkimas;

                } while (pasirinkimas == 't' || pasirinkimas == 'T');

                cout << "Iveskite egzamino pazymi: ";

                while (!(cin >> egzaminas) || egzaminas < 1 || egzaminas > 10) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "Neteisingas pazymys. Iveskite skaiciu nuo 1 iki 10: ";
                }
            }
            else if (ivedimoBudas == 2) {
                int kiekis;

                cout << "Kiek namu darbu pazymiu sugeneruoti? ";
                if (!(cin >> kiekis) || kiekis < 1) {
                    cout << "Neteisingas pazymiu kiekis.\n";
                    return 1;
                }

                for (int i = 0; i < kiekis; i++) {
                    namuDarbai.push_back(rand() % 10 + 1);
                }

                egzaminas = rand() % 10 + 1;

                cout << "Sugeneruoti namu darbu pazymiai: ";

                for (int pazymys : namuDarbai) {
                    cout << pazymys << " ";
                }

                cout << "\nSugeneruotas egzamino pazymys: "
                     << egzaminas << endl;
            }
            if (ivedimoBudas != 1 && ivedimoBudas != 2) {
                cout << "Neteisingas pasirinkimas.\n";
                return 1;
            }

            Studentas studentas(vardas, pavarde, namuDarbai, egzaminas);
            studentai.push_back(studentas);

            cout << "Ar norite ivesti dar viena studenta? (t/n): ";
            cin >> darStudentas;
        }
    }
    else if (duomenuBudas == 2) {
        string failoPavadinimas;

        cout << "Iveskite failo pavadinima: ";
        cin >> failoPavadinimas;

        auto pradzia = chrono::steady_clock::now();

        nuskaitytiFaila(studentai, failoPavadinimas);

        auto pabaiga = chrono::steady_clock::now();

        chrono::duration<double> trukme = pabaiga - pradzia;

        cout << "Failo nuskaitymo laikas: "
             << trukme.count() << " sek.\n";
    }
    else if (duomenuBudas == 3) {
        vector<int> dydziai = {
            1000, 10000, 100000, 1000000, 10000000
        };

        for (int dydis : dydziai) {
            auto pradzia = chrono::steady_clock::now();

            generuotiFaila(dydis);

            auto pabaiga = chrono::steady_clock::now();

            chrono::duration<double> trukme = pabaiga - pradzia;

            cout << "Failo kurimo laikas: "
                 << trukme.count() << " sek.\n\n";
        }

        return 0;
    }

    int strategija;

    cout << "\nPasirinkite skirstymo strategija:\n";
    cout << "1 - Pirma strategija\n";
    cout << "2 - Antra strategija\n";
    cout << "3 - Trecia strategija (optimizuota)\n";
    cout << "Pasirinkimas: ";
    cin >> strategija;

    if (!cin || strategija < 1 || strategija > 3) {
        cout << "Neteisingas pasirinkimas.\n";
        return 1;
    }

    auto skaiciavimoPradzia = chrono::steady_clock::now();

    for (Studentas& studentas : studentai) {
        studentas.skaiciuotiGalutinius();
    }

    auto skaiciavimoPabaiga = chrono::steady_clock::now();

    chrono::duration<double> skaiciavimoTrukme = skaiciavimoPabaiga - skaiciavimoPradzia;

    cout << "Galutiniu pazymiu skaiciavimo laikas: "
         << skaiciavimoTrukme.count() << " sek.\n";

    int rusiavimoBudas;

    cout << "\nPasirinkite studentu rusiavimo buda:\n";
    cout << "1 - Pagal varda\n";
    cout << "2 - Pagal pavarde\n";
    cout << "3 - Pagal galutini vidurki\n";
    cout << "4 - Pagal galutine mediana\n";
    cout << "Pasirinkimas: ";
    cin >> rusiavimoBudas;

    if (!cin || rusiavimoBudas < 1 || rusiavimoBudas > 4) {
        cout << "Neteisingas pasirinkimas.\n";
        return 1;
    }

    auto rusiavimoPradzia = chrono::steady_clock::now();

    rusiuotiStudentus(studentai,
        [rusiavimoBudas](const Studentas& a, const Studentas& b) {
            if (rusiavimoBudas == 1)
                return a.vardas() < b.vardas();

            if (rusiavimoBudas == 3)
                return a.galutinisVid() < b.galutinisVid();

            if (rusiavimoBudas == 4)
                return a.galutinisMed() < b.galutinisMed();

            return a.pavarde() < b.pavarde();
        });

    auto rusiavimoPabaiga = chrono::steady_clock::now();

    chrono::duration<double> rusiavimoTrukme = rusiavimoPabaiga - rusiavimoPradzia;

    cout << "Studentu rusiavimo laikas: "
         << rusiavimoTrukme.count() << " sek.\n";

    Konteineris vargsiukai;
    Konteineris kietiakai;

    int vertinimoBudas;

    cout << "\nPasirinkite studentu skirstymo buda:\n";
    cout << "1 - Pagal vidurki\n";
    cout << "2 - Pagal mediana\n";
    cout << "Pasirinkimas: ";
    cin >> vertinimoBudas;

    if (vertinimoBudas != 1 && vertinimoBudas != 2) {
        cout << "Neteisingas pasirinkimas.\n";
        return 1;
    }

    size_t atmintisPries = atmintiesDydis(studentai) + atmintiesDydis(vargsiukai) + atmintiesDydis(kietiakai);

    auto skirstymoPradzia = chrono::steady_clock::now();

    if (strategija == 1) {
        skirstyti1(studentai, vargsiukai, kietiakai, vertinimoBudas);
    }
    else if (strategija == 2) {
        skirstyti2(studentai, vargsiukai, vertinimoBudas);
    }
    else {
        skirstyti3(studentai, vargsiukai, kietiakai, vertinimoBudas);
    }

    auto skirstymoPabaiga = chrono::steady_clock::now();

    size_t atmintisPo = atmintiesDydis(studentai) + atmintiesDydis(vargsiukai) + atmintiesDydis(kietiakai);

    cout << "\nApytiksle atmintis pries skirstyma: "
         << atmintisPries / 1024.0 / 1024.0 << " MiB\n";

    cout << "Apytiksle atmintis po skirstymo: "
         << atmintisPo / 1024.0 / 1024.0 << " MiB\n";

    cout << "Atminties pokytis: "
         << (static_cast<double>(atmintisPo) - atmintisPries) / 1024.0 / 1024.0 << " MiB\n";

    chrono::duration<double> skirstymoTrukme = skirstymoPabaiga - skirstymoPradzia;

    cout << "Studentu skirstymo laikas: "
         << skirstymoTrukme.count() << " sek.\n";

    cout << "\nVargsiuku kiekis: " << vargsiukai.size() << endl;
    bool originalasIssaugotas =
        strategija == 1 ||
        (strategija == 3 &&
         is_same<Konteineris, vector<Studentas>>::value);

    const Konteineris& stiprieji = originalasIssaugotas ? kietiakai : studentai;

    cout << "Kietiaku kiekis: " << stiprieji.size() << endl;
    
    auto isvedimoPradzia = chrono::steady_clock::now();

    isvestiFaila(vargsiukai, "vargsiukai.txt");
    isvestiFaila(stiprieji, "kietiakai.txt");

    auto isvedimoPabaiga = chrono::steady_clock::now();

    chrono::duration<double> isvedimoTrukme = isvedimoPabaiga - isvedimoPradzia;

    cout << "Rezultatu irasymo i failus laikas: "
         << isvedimoTrukme.count() << " sek.\n";

    if (duomenuBudas == 1 || vargsiukai.size() + stiprieji.size() <= 100) {
        cout << "\n" << left
             << setw(20) << "Vardas"
             << setw(20) << "Pavarde"
             << setw(20) << "Galutinis (Vid.)"
             << setw(21) << "Galutinis (Med.)";

        if (duomenuBudas == 1) {
            cout << "Atminties adresas";
        }

        cout << endl;
        cout << string(90, '-') << endl;

        auto spausdinti = [&](const Konteineris& grupe) {
            for (const Studentas& studentas : grupe) {
                const Zmogus& zmogus = studentas;
                zmogus.spausdinti(cout);
                
                if (duomenuBudas == 1) {
                    cout << &studentas;
                }

                cout << endl;
            }
        };

        if (originalasIssaugotas) {
            spausdinti(studentai);
        }
        else {
            spausdinti(vargsiukai);
            spausdinti(studentai);
        }
    }
    return 0;
}

/**
 * @brief Pagrindinė programos funkcija.
 * @details Leidžia naudotojui pasirinkti vector arba list
 * konteinerį ir paleidžia atitinkamą programos realizaciją.
 * @return Programos baigimo kodas.
 * @see vykdytiPrograma()
 */
int main() {
    int konteinerioBudas;

    cout << "Pasirinkite konteineri:\n";
    cout << "1 - Vector\n";
    cout << "2 - List\n";
    cout << "Pasirinkimas: ";
    cin >> konteinerioBudas;

    if (konteinerioBudas == 1) {
        return vykdytiPrograma<vector<Studentas>>();
    }
    else if (konteinerioBudas == 2) {
        return vykdytiPrograma<list<Studentas>>();
    }

    cout << "Neteisingas pasirinkimas.\n";
    return 1;
}