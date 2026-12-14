#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerContinentDiscovered : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6410
    static const char * GetTypeName();
    // XP2 declaration 0x23a6420
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436090
    virtual ~AdjustPlayerEraScorePerContinentDiscovered();
    // XP2 declaration 0x2588b10
    AdjustPlayerEraScorePerContinentDiscovered();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
