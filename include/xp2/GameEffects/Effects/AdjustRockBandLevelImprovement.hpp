#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustRockBandLevelImprovement : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d6780
    static const char * GetTypeName();
    // XP2 declaration 0x23d6790
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438280
    virtual ~AdjustRockBandLevelImprovement();
    // XP2 declaration 0x260b240
    AdjustRockBandLevelImprovement();
private:
    GameCore::ImprovementTypes m_eImprovementType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
