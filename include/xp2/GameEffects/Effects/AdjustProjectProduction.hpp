#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustProjectProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a84d0
    static const char * GetTypeName();
    // XP2 declaration 0x23a84e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24363d0
    virtual ~AdjustProjectProduction();
    // XP2 declaration 0x2591750
    AdjustProjectProduction();
private:
    GameCore::ProjectTypes m_ProjectType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
