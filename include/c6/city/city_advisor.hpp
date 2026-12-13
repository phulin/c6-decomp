#pragma once

#if 0 // XP2 scaffold
// GameCore::City::Advisor
namespace GameCore::City {
class Advisor {
public:
    // XP2 declaration 0x284a770
    static std::__1::string GetAmenityAdvice(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x284b190
    static std::__1::string GetHousingAdvice(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x284b960
    static std::__1::string GetLoyaltyAdvice(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x284bdb0
    static std::__1::string GetPowerAdvice(const GameCore::City::Instance * pkCity);
private:
    // XP2 declaration 0x284ad20
    static std::__1::string GetHelpfulBuildings(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    // XP2 declaration 0x284af30
    static std::__1::string GetHelpfulDistricts(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    // XP2 declaration 0x284b810
    static std::__1::string GetHelpfulImprovements(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x284b110
    static std::__1::string GetHelpfulTechs(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
    // XP2 declaration 0x284b150
    static std::__1::string GetHelpfulCivics(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities);
};
}
#endif // XP2 scaffold
