#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class DiplomacyAgendaPerpetuallyOnGuard final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_PenaltyPerOccupiedCity;
public:
    // XP2 declaration 0x23646e0
    static const char * GetTypeName();
    // XP2 declaration 0x23646f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2364790
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364900
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364910
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2364920
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433f70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2364700
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
