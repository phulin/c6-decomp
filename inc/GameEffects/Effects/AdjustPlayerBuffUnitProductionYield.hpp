#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBuffUnitProductionYield final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_eProductionYield;
    int m_iAmount;
public:
    // XP2 declaration 0x23d2e10
    static const char * GetTypeName();
    // XP2 declaration 0x23d2e20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2ec0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2f80
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2fc0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3000
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
