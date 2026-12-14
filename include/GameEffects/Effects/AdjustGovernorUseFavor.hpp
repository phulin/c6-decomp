#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustGovernorUseFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d0f80
    static const char * GetTypeName();
    // XP2 declaration 0x23d0f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d1070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d1160
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d1220
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2437a20
    virtual ~AdjustGovernorUseFavor();
    // XP2 declaration 0x25f4db0
    static void Construct();
private:
    GameCore::GovernorTypes m_GovernorType;  // 0x8
    bool m_bNeutralize;  // 0xc
    int m_iFavorAmount;  // 0x10
};

} // namespace GameEffects::Effects
