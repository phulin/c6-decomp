#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerNoOccupationPenalties : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f500
    static const char * GetTypeName();
    // XP2 declaration 0x234f510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234f520
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234f590
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234f5b0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2432210
    virtual ~AdjustPlayerNoOccupationPenalties();
    // XP2 declaration 0x2498da0
    static void Construct();
private:
    bool m_bNoPenalties;  // 0x8
};

} // namespace GameEffects::Effects
