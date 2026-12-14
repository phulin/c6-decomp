#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCO2GenerationReduction : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23ce2f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437530
    virtual ~AdjustCO2GenerationReduction();
    // XP2 declaration 0x25e7f40
    AdjustCO2GenerationReduction();
private:
    int m_Amount;  // 0x8
    GameCore::ResourceUsageType m_ResourceUsageType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
