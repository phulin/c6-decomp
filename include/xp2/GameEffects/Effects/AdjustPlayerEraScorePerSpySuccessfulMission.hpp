#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerSpySuccessfulMission : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a7120
    static const char * GetTypeName();
    // XP2 declaration 0x23a7130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24361f0
    virtual ~AdjustPlayerEraScorePerSpySuccessfulMission();
    // XP2 declaration 0x258c630
    AdjustPlayerEraScorePerSpySuccessfulMission();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
