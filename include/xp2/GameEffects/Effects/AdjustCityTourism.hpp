#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTourism : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23a3c10
    static const char * GetTypeName();
    // XP2 declaration 0x23a3c20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435c90
    virtual ~AdjustCityTourism();
    // XP2 declaration 0x257edd0
    AdjustCityTourism();
private:
    GameCore::ImprovementTypes m_eImprovement;  // 0x8
    GameCore::GreatWorkObjectTypes m_eGreatWorkObject;  // 0xc
    bool m_bAffectsWonders;  // 0x10
    bool m_bAffectsReligiousTourism;  // 0x11
    int m_iScalingFactor;  // 0x14
};

} // namespace xp2::GameEffects::Effects
