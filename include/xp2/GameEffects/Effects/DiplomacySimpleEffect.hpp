#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacyBaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacySimpleEffect : public GameEffects::Effects::DiplomacyBaseEffect {
public:
    // XP2 declaration 0x235f870
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2367d70
    static const char * GetTypeName();
    // XP2 declaration 0x2367d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433e90
    // XP2 declaration 0x2434220
    virtual ~DiplomacySimpleEffect();
protected:
    // XP2 declaration 0x2434150
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    xp2::Type<"const int"> MESSAGE_SENT_TURN;
    bool m_HasMessage;  // 0x4a
    String::Basic m_DiplomacyKey;  // 0x50
    int m_MessageThrottleTurns;  // 0x58
    int m_MessageThreshold;  // 0x5c
    unsigned int m_modifierHash;  // 0x60
    bool m_HasStatement;  // 0x64
    bool m_HiddenAgenda;  // 0x65
    String::Basic m_StatementKey;  // 0x68
    String::Basic m_SimpleModifierDescription;  // 0x70
};

} // namespace xp2::GameEffects::Effects
