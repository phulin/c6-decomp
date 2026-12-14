#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerBanUnitProductionYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d2bd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d2be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2c40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2cb0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2cd0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2cf0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2437ce0
    virtual ~AdjustPlayerBanUnitProductionYield();
    // XP2 declaration 0x25fc450
    AdjustPlayerBanUnitProductionYield();
private:
    GameCore::YieldTypes m_eProductionYield;  // 0x8
};

} // namespace xp2::GameEffects::Effects
