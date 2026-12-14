#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitDomainProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2356aa0
    static const char * GetTypeName();
    // XP2 declaration 0x2356ab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432db0
    // XP2 declaration 0x2432de0
    virtual ~AdjustUnitDomainProduction();
    // XP2 declaration 0x24b51f0
    AdjustUnitDomainProduction();
private:
    xp2::Type<"std::__1::string"> m_Domain;  // 0x8
    int m_Amount;  // 0x20
};

} // namespace xp2::GameEffects::Effects
