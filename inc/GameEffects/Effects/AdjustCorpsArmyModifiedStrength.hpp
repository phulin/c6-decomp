#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DomainTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustCorpsArmyModifiedStrength final : public GameEffects::Effects::PlayerEffect {
    bool m_bCorps;
    GameCore::DomainTypes m_eDomain;
    int m_iAmount;
public:
    // XP2 declaration 0x23a4190
    static const char * GetTypeName();
    // XP2 declaration 0x23a41a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a41b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a42e0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a4310
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
