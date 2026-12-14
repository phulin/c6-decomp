#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerResourceAccumulationModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d42f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d4300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437f60
    virtual ~AdjustPlayerResourceAccumulationModifier();
    // XP2 declaration 0x2602b60
    AdjustPlayerResourceAccumulationModifier();
private:
    GameCore::ResourceTypes m_eResourceType;  // 0x8
    int m_iDelta;  // 0xc
};

} // namespace xp2::GameEffects::Effects
