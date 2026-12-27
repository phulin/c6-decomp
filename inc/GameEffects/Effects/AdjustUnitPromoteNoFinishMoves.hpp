#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitPromoteNoFinishMoves final : public GameEffects::Effects::UnitEffect {
    bool m_NoFinishMoves;
public:
    // XP2 declaration 0x235a840
    static const char * GetTypeName();
    // XP2 declaration 0x235a850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a860
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235a8c0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235a8f0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x235a920
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
