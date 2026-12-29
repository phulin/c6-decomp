#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

namespace GameCore::City {

class Advisor {
public:
    // XP2 declaration 0x284a770
    static std::string GetAmenityAdvice(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x284b190
    static std::string GetHousingAdvice(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x284b960
    static std::string GetLoyaltyAdvice(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x284bdb0
    static std::string GetPowerAdvice(const GameCore::City::Instance * pkCity);
private:
    // XP2 declaration 0x284ad20
    static std::string GetHelpfulBuildings(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    // XP2 declaration 0x284af30
    static std::string GetHelpfulDistricts(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    // XP2 declaration 0x284b810
    static std::string GetHelpfulImprovements(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x284b110
    static std::string GetHelpfulTechs(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    // XP2 declaration 0x284b150
    static std::string GetHelpfulCivics(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
};

} // namespace GameCore::City
