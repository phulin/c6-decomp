#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerWMDCount : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23523d0
    static const char * GetTypeName();
    // XP2 declaration 0x23523e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23523f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23524b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2352500
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2352510
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x24326a0
    virtual ~AdjustPlayerWMDCount();
    // XP2 declaration 0x24a4490
    AdjustPlayerWMDCount();
private:
    GameCore::WMDTypes m_eType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
