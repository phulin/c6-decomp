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

class DiplomacyAgendaHammurabiDistricts final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_bonusForFullCity;
    int m_penaltyForEmptyCity;
    int m_bonusForGoodSpread;
    int m_penaltyForBadSpread;
public:
    // XP2 declaration 0x23623a0
    static const char * GetTypeName();
    // XP2 declaration 0x23623b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2362530
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23627c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23627d0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23627e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2362830
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23623c0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
