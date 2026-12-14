#pragma once

#include "XP2/Types.hpp"

#include <string>

namespace GameCore::City {

class Advisor {
public:
    // XP2 declaration 0x284a770
    // DWARF: static std::__1::string GetAmenityAdvice(const GameCore::City::Instance * pkCity);
    static std::string GetAmenityAdvice(const GameCore::City::Instance * pkCity);
private:
    // XP2 declaration 0x284ad20
    // DWARF: static std::__1::string GetHelpfulBuildings(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    static std::string GetHelpfulBuildings(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    // XP2 declaration 0x284af30
    // DWARF: static std::__1::string GetHelpfulDistricts(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    static std::string GetHelpfulDistricts(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    // XP2 declaration 0x284b110
    // DWARF: static std::__1::string GetHelpfulTechs(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    static std::string GetHelpfulTechs(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    // XP2 declaration 0x284b150
    // DWARF: static std::__1::string GetHelpfulCivics(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    static std::string GetHelpfulCivics(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
public:
    // XP2 declaration 0x284b190
    // DWARF: static std::__1::string GetHousingAdvice(const GameCore::City::Instance * pkCity);
    static std::string GetHousingAdvice(const GameCore::City::Instance * pkCity);
private:
    // XP2 declaration 0x284b810
    // DWARF: static std::__1::string GetHelpfulImprovements(const GameCore::City::Instance * pkCity);
    static std::string GetHelpfulImprovements(const GameCore::City::Instance * pkCity);
public:
    // XP2 declaration 0x284b960
    // DWARF: static std::__1::string GetLoyaltyAdvice(const GameCore::City::Instance * pkCity);
    static std::string GetLoyaltyAdvice(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x284bdb0
    // DWARF: static std::__1::string GetPowerAdvice(const GameCore::City::Instance * pkCity);
    static std::string GetPowerAdvice(const GameCore::City::Instance * pkCity);
};

} // namespace GameCore::City
