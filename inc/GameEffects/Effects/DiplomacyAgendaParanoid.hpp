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

class DiplomacyAgendaParanoid final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_DominantMilitaryPercentage;
    uint m_NearbyCityRange;
    uint m_ParanoiaModifier;
    uint m_NoThreatModifier;
public:
    // XP2 declaration 0x23641a0
    static const char * GetTypeName();
    // XP2 declaration 0x23641b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2364340
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23645b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23645c0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23645d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433f40
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23641c0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
