#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGlobalWMDStockpile final : public GameEffects::Effects::PlayerEffect {
    bool m_bTargetOnly;
    int m_iAmount;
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
};

} // namespace GameEffects::Effects
