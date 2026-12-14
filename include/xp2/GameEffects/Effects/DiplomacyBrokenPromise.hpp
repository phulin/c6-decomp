#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyBrokenPromise : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2366800
    static const char * GetTypeName();
    // XP2 declaration 0x2366810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366990
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434070
    virtual ~DiplomacyBrokenPromise();
protected:
    // XP2 declaration 0x2434090
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    unsigned int m_ModifierPerTransgression;  // 0x78
};

} // namespace xp2::GameEffects::Effects
