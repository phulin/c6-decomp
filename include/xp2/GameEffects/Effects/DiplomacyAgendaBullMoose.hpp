#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaBullMoose : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x235f420
    static const char * GetTypeName();
    // XP2 declaration 0x235f430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x235f440
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x235f460
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x235f780
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x235f790
    virtual bool SupportsRemove() const;
protected:
    // XP2 declaration 0x235f7a0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x235f820
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433c20
    virtual ~DiplomacyAgendaBullMoose();
    // XP2 declaration 0x24d3970
    DiplomacyAgendaBullMoose();
};

} // namespace xp2::GameEffects::Effects
