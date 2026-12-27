#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "uint.hpp"

namespace GameEffects::Effects {

class DiplomacyAgendaSimonBolivar final : public GameEffects::Effects::DiplomacySimpleEffect {
    uint m_MinPromotedUnits;
    GameCore::FixedPoint m_PercentageDiffPerStep;
    uint m_NumSteps;
    int m_ScorePerStep;
public:
    // XP2 declaration 0x23d9a00
    static const char * GetTypeName();
    // XP2 declaration 0x23d9a10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d9ba0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23d9da0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23d9db0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23d9dc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2438890
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23d9a20
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
