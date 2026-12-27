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

class DiplomacyCulturalId final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_netCityGainUpperBound;
    int m_netCityGainLowerBound;
    int m_netCityGainMultiplier;
public:
    // XP2 declaration 0x23abc70
    static const char * GetTypeName();
    // XP2 declaration 0x23abc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23abc90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23abd10
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23abd20
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23abd30
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2436a90
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23abd80
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
