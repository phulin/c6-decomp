#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "uint.hpp"

namespace GameEffects::Effects {

class DiplomacyAgendaQueenNile final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_TopMilitaryPercentage;
    float m_EquivalentMilitaryPercentage;
    uint m_TopMilitaryBonus;
    uint m_BetterMilitaryBonus;
public:
    // XP2 declaration 0x2364970
    static const char * GetTypeName();
    // XP2 declaration 0x2364980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2364b20
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364d10
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364d20
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2364d30
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433fa0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2364990
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
