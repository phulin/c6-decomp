#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerValidUnitBuild : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2352300
    static const char * GetTypeName();
    // XP2 declaration 0x2352310
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352320
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352390
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23523b0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2432680
    virtual ~AdjustPlayerValidUnitBuild();
    // XP2 declaration 0x24a3f30
    AdjustPlayerValidUnitBuild();
private:
    GameCore::UnitTypes m_Unit;  // 0x8
};

} // namespace xp2::GameEffects::Effects
