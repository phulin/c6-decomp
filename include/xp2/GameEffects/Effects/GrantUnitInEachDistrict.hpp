#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantUnitInEachDistrict : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236dfa0
    static const char * GetTypeName();
    // XP2 declaration 0x236dfb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434990
    virtual ~GrantUnitInEachDistrict();
    // XP2 declaration 0x24f0a70
    GrantUnitInEachDistrict();
private:
    GameCore::UnitTypes m_UnitType;  // 0x8
    bool m_UniqueOverride;  // 0xc
    bool m_bIgnoreCenter;  // 0xd
};

} // namespace xp2::GameEffects::Effects
