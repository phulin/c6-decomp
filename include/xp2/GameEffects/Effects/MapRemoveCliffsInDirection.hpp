#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class MapRemoveCliffsInDirection : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x236f950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434b40
    virtual ~MapRemoveCliffsInDirection();
    // XP2 declaration 0x24f4bb0
    MapRemoveCliffsInDirection();
private:
    int m_iRadius;  // 0x8
    unsigned int m_uiDirectionMask;  // 0xc
};

} // namespace xp2::GameEffects::Effects
