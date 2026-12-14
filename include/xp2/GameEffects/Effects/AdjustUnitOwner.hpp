#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitOwner : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359ec0
    static const char * GetTypeName();
    // XP2 declaration 0x2359ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433470
    virtual ~AdjustUnitOwner();
    // XP2 declaration 0x24c43e0
    AdjustUnitOwner();
private:
    GameCore::PlayerTypes m_OwnerID;  // 0x8
};

} // namespace xp2::GameEffects::Effects
