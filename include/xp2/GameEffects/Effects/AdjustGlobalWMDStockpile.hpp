#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGlobalWMDStockpile : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d0560
    static const char * GetTypeName();
    // XP2 declaration 0x23d0570
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d0610
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d06c0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d08e0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2437950
    virtual ~AdjustGlobalWMDStockpile();
    // XP2 declaration 0x25f3080
    AdjustGlobalWMDStockpile();
private:
    bool m_bTargetOnly;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
