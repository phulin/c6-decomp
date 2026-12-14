#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyThirdPartyEffects : public GameEffects::Effects::DiplomacySimpleEffect {
protected:
    // XP2 declaration 0x2368240
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x2368260
    static const char * GetTypeName();
    // XP2 declaration 0x2368270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369410
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434240
    virtual ~DiplomacyThirdPartyEffects();
private:
    xp2::Type<"GameEffects::Effects::DiplomacyThirdPartyEffects::ThirdPartyEffectType"> m_eEfectType;  // 0x78
    int m_iMaxEffectMagnitude;  // 0x7c
    int m_iEffectAmountPerIncident;  // 0x80
    int m_iTurnsForIncidentToFadeOut;  // 0x84
};

} // namespace xp2::GameEffects::Effects
