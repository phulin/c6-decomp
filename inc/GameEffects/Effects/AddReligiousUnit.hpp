#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/BeliefReference.hpp"
#include "GameEffects/Effects/BeliefEffect.hpp"

namespace GameEffects::Effects {

class AddReligiousUnit final : public GameEffects::Effects::BeliefEffect {
    GameCore::UnitTypes m_Unit;
public:
    // XP2 declaration 0x23445f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2344610
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2344680
    virtual bool Apply(GameEffects::BeliefReference object);
    // XP2 declaration 0x23446d0
    virtual bool Remove(GameEffects::BeliefReference object);
    // XP2 declaration 0x23446e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
