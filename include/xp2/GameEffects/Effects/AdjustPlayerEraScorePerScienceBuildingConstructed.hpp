#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerScienceBuildingConstructed : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6ff0
    static const char * GetTypeName();
    // XP2 declaration 0x23a7000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24361d0
    virtual ~AdjustPlayerEraScorePerScienceBuildingConstructed();
    // XP2 declaration 0x258c0d0
    AdjustPlayerEraScorePerScienceBuildingConstructed();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
