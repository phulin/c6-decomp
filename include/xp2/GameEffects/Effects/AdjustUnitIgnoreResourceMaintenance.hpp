#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitIgnoreResourceMaintenance : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2358930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24331a0
    virtual ~AdjustUnitIgnoreResourceMaintenance();
private:
    bool m_bIgnore;  // 0x8
};

} // namespace xp2::GameEffects::Effects
