#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyRandomEffect : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23acd10
    static const char * GetTypeName();
    // XP2 declaration 0x23acd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23acf50
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436b80
    virtual ~DiplomacyRandomEffect();
protected:
    // XP2 declaration 0x2436ba0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    xp2::Type<"const int"> RELATIONSHIP_SET;
    unsigned int m_MaxRandomValue;  // 0x78
    int m_DifficultyOffset;  // 0x7c
};

} // namespace xp2::GameEffects::Effects
