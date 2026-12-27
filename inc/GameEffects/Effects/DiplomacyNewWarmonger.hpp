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

class DiplomacyNewWarmonger final : public GameEffects::Effects::DiplomacySimpleEffect {
protected:
    int m_LowerLimit;
    int m_PercentOfGrievances;
public:
    // XP2 declaration 0x23dc170
    static const char * GetTypeName();
    // XP2 declaration 0x23dc180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc260
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dc2e0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dc2f0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23dc300
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x23dc190
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2438a70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

} // namespace GameEffects::Effects
