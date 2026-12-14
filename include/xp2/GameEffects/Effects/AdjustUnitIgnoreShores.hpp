#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitIgnoreShores : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2358b30
    static const char * GetTypeName();
    // XP2 declaration 0x2358b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24331e0
    virtual ~AdjustUnitIgnoreShores();
    // XP2 declaration 0x24bedd0
    AdjustUnitIgnoreShores();
private:
    bool m_Ignore;  // 0x8
};

} // namespace xp2::GameEffects::Effects
