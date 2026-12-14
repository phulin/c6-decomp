#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyKeptPromise : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2367350
    static const char * GetTypeName();
    // XP2 declaration 0x2367360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23674e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434160
    virtual ~DiplomacyKeptPromise();
protected:
    // XP2 declaration 0x2434180
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    unsigned int m_ModifierPerKeptPromise;  // 0x78
};

} // namespace xp2::GameEffects::Effects
