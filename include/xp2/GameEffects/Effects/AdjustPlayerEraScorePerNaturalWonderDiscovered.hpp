#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerNaturalWonderDiscovered : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6d90
    static const char * GetTypeName();
    // XP2 declaration 0x23a6da0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436190
    virtual ~AdjustPlayerEraScorePerNaturalWonderDiscovered();
    // XP2 declaration 0x258b610
    AdjustPlayerEraScorePerNaturalWonderDiscovered();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
