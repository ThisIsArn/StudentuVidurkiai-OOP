/**
 * @file studentas.h
 * @brief Studentas klasės deklaracija.
 */

#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <string>
#include <vector>
#include <istream>
#include <ostream>
#include "zmogus.h"

/**
 * @brief Studento duomenis ir pažymius sauganti klasė.
 * @details Paveldi abstrakčią Zmogus klasę, realizuoja
 * kopijavimo ir perkėlimo operacijas, duomenų įvestį,
 * išvestį bei galutinių pažymių skaičiavimą.
 * @see Zmogus
 */
class Studentas : public Zmogus {
private:
    std::vector<int> namuDarbai_;   ///< Namų darbų pažymiai.
    int egzaminas_ = 0;             ///< Egzamino pažymys.
    double galutinisVid_ = 0.0;     ///< Galutinis pažymys pagal vidurkį.
    double galutinisMed_ = 0.0;     ///< Galutinis pažymys pagal medianą.

    /**
     * @brief Skaičiuoja namų darbų pažymių vidurkį.
     * @return Aritmetinis vidurkis arba 0, jei pažymių nėra.
     */
    double skaiciuotiVidurki() const;

    /**
     * @brief Skaičiuoja namų darbų pažymių medianą.
     * @details Rūšiuojama pažymių kopija, todėl originali
     * pažymių tvarka nekeičiama.
     * @return Mediana arba 0, jei pažymių nėra.
     */
    double skaiciuotiMediana() const;

    /**
     * @brief Skaičiuoja galutinį pažymį.
     * @details Namų darbų rezultatas ir egzaminas
     * sudaro po 50 procentų galutinio pažymio.
     * @param rezultatas Namų darbų vidurkis arba mediana.
     * @return Galutinis pažymys.
     */
    double skaiciuotiGalutini(double rezultatas) const;

public:
    /**
     * @brief Numatytasis konstruktorius.
     * @details Sukuria tuščią studento objektą.
     */
    Studentas();

    /**
     * @brief Parametrizuotas konstruktorius.
     * @param vardas Studento vardas.
     * @param pavarde Studento pavardė.
     * @param namuDarbai Namų darbų pažymių vektorius.
     * @param egzaminas Egzamino pažymys.
     * @throws std::invalid_argument Jei pažymys nepatenka
     * į intervalą nuo 1 iki 10.
     */
    Studentas(const std::string& vardas,
              const std::string& pavarde,
              const std::vector<int>& namuDarbai,
              int egzaminas);

    /**
     * @brief Konstruktorius duomenims nuskaityti iš srauto.
     * @param in Įvesties srautas.
     * @param ndKiekis Namų darbų pažymių skaičius.
     * @details Nesėkmingai nuskaičius duomenis, objektas
     * lieka numatytosios būsenos, o srautas žymi klaidą.
     * @see readStudent()
     */
    Studentas(std::istream& in, int ndKiekis);

    /**
     * @brief Nuskaito studento duomenis iš srauto.
     * @details Netinkamų duomenų atveju objekto duomenys
     * nekeičiami, o srautas žymi klaidą.
     * @param in Įvesties srautas.
     * @param ndKiekis Namų darbų pažymių skaičius.
     * @return Nuoroda į įvesties srautą.
     */
    std::istream& readStudent(std::istream& in, int ndKiekis);

    /**
     * @brief Perkrautas įvesties operatorius.
     * @details Nuskaito vieną studento įrašą iš eilutės.
     * Paskutinis pažymys laikomas egzamino pažymiu.
     * Netinkamų duomenų atveju objektas nekeičiamas,
     * o srautas žymi klaidą.
     * @param in Įvesties srautas.
     * @param studentas Objektas, į kurį nuskaitomi duomenys.
     * @return Nuoroda į įvesties srautą.
     */
    friend std::istream& operator>>(std::istream& in, Studentas& studentas);

    /**
     * @brief Perkrautas išvesties operatorius.
     * @details Išveda vardą, pavardę ir abu galutinius
     * pažymius dviejų skaitmenų po kablelio tikslumu.
     * @param out Išvesties srautas.
     * @param studentas Išvedamas studento objektas.
     * @return Nuoroda į išvesties srautą.
     */
    friend std::ostream& operator<<(std::ostream& out, const Studentas& studentas);

    /**
     * @brief Kopijavimo konstruktorius.
     * @details Sukuria nepriklausomą studento duomenų kopiją.
     * @param kitas Kopijuojamas objektas.
     */
    Studentas(const Studentas& kitas);

    /**
     * @brief Kopijavimo priskyrimo operatorius.
     * @param kitas Kopijuojamas objektas.
     * @return Nuoroda į esamą objektą.
     */
    Studentas& operator=(const Studentas& kitas);

    /**
     * @brief Perkėlimo konstruktorius.
     * @param kitas Perkeliamas objektas.
     */
    Studentas(Studentas&& kitas) noexcept;

    /**
     * @brief Perkėlimo priskyrimo operatorius.
     * @param kitas Perkeliamas objektas.
     * @return Nuoroda į esamą objektą.
     */
    Studentas& operator=(Studentas&& kitas) noexcept;

    /**
     * @brief Studento klasės destruktorius.
     */
    ~Studentas() override;

    /**
     * @brief Polimorfinis studento duomenų išvedimas.
     * @details Realizuoja bazinės Zmogus klasės grynai
     * virtualų metodą, naudojant išvesties operatorių.
     * @param out Išvesties srautas.
     * @see Zmogus::spausdinti()
     */
    void spausdinti(std::ostream& out) const override;

    /**
     * @brief Apskaičiuoja abu galutinius pažymius.
     * @details Apskaičiuoja galutinius pažymius pagal
     * namų darbų vidurkį ir medianą bei egzamino pažymį.
     */
    void skaiciuotiGalutinius();

    /**
     * @brief Grąžina namų darbų pažymius.
     * @return Konstantiška nuoroda į pažymių vektorių.
     */
    const std::vector<int>& namuDarbai() const {
        return namuDarbai_;
    }

    /**
     * @brief Grąžina egzamino pažymį.
     * @return Egzamino pažymys.
     */
    int egzaminas() const {
        return egzaminas_;
    }

    /**
     * @brief Grąžina galutinį pažymį pagal vidurkį.
     * @return Išsaugotas galutinis pažymys pagal vidurkį.
     */
    double galutinisVid() const {
        return galutinisVid_;
    }

    /**
     * @brief Grąžina galutinį pažymį pagal medianą.
     * @return Išsaugotas galutinis pažymys pagal medianą.
     */
    double galutinisMed() const {
        return galutinisMed_;
    }
};

#endif