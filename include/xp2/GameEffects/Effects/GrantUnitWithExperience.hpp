#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantUnitWithExperience : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236e8b0
    static const char * GetTypeName();
    // XP2 declaration 0x236e8c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434a10
    virtual ~GrantUnitWithExperience();
    // XP2 declaration 0x24f1ff0
    GrantUnitWithExperience();
private:
    GameCore::UnitTypes m_UnitType;  // 0x8
    int m_Experience;  // 0xc
    bool m_UniqueOverride;  // 0x10
};

} // namespace xp2::GameEffects::Effects
