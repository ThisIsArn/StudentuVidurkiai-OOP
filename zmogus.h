/**
 * @file zmogus.h
 * @brief Abstrakčios bazinės klasės Zmogus deklaracija.
 */

#ifndef ZMOGUS_H
#define ZMOGUS_H

#include <string>
#include <ostream>

/**
 * @brief Abstrakti bazinė žmogaus klasė.
 * @details Saugo bendrus žmogaus duomenis: vardą ir pavardę.
 * Klasė negali būti tiesiogiai instancijuojama, nes turi
 * grynai virtualų metodą spausdinti().
 * @see Studentas
 */
class Zmogus {
protected:
    std::string vardas_;    ///< Žmogaus vardas.
    std::string pavarde_;   ///< Žmogaus pavardė.

public:
    /**
     * @brief Numatytasis konstruktorius.
     */
    Zmogus();

    /**
     * @brief Parametrizuotas konstruktorius.
     * @param vardas Žmogaus vardas.
     * @param pavarde Žmogaus pavardė.
     */
    Zmogus(const std::string& vardas,
           const std::string& pavarde);

    // Kopijavimo operacijos

    /**
     * @brief Kopijavimo konstruktorius.
     * @param kitas Kopijuojamas objektas.
     */
    Zmogus(const Zmogus& kitas) = default;

    /**
     * @brief Kopijavimo priskyrimo operatorius.
     * @param kitas Kopijuojamas objektas.
     * @return Nuoroda į esamą objektą.
     */
    Zmogus& operator=(const Zmogus& kitas) = default;

    // Perkelimo operacijos

    /**
     * @brief Perkėlimo konstruktorius.
     * @param kitas Perkeliamas objektas.
     */
    Zmogus(Zmogus&& kitas) noexcept = default;

    /**
     * @brief Perkėlimo priskyrimo operatorius.
     * @param kitas Perkeliamas objektas.
     * @return Nuoroda į esamą objektą.
     */
    Zmogus& operator=(Zmogus&& kitas) noexcept = default;

    /**
     * @brief Virtualus destruktorius.
     * @details Užtikrina korektišką išvestinės klasės
     * objekto sunaikinimą per bazinės klasės rodyklę.
     */
    virtual ~Zmogus();

    /**
     * @brief Grąžina žmogaus vardą.
     * @return Konstantiška nuoroda į vardą.
     */
    const std::string& vardas() const {
        return vardas_;
    }

    /**
     * @brief Grąžina žmogaus pavardę.
     * @return Konstantiška nuoroda į pavardę.
     */
    const std::string& pavarde() const {
        return pavarde_;
    }

    /**
     * @brief Grynai virtualus duomenų išvedimo metodas.
     * @details Metodas turi būti realizuotas konkrečioje
     * išvestinėje klasėje.
     * @param out Išvesties srautas.
     */
    virtual void spausdinti(std::ostream& out) const = 0;
};

#endif