#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyConvertCity : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23669e0
    static const char * GetTypeName();
    // XP2 declaration 0x23669f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2366a00
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2366a90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366b40
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366b50
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2366b60
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x24340a0
    virtual ~DiplomacyConvertCity();
protected:
    // XP2 declaration 0x24340c0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24dcb10
    DiplomacyConvertCity();
private:
    unsigned int m_ConversionPenalty;  // 0x78
};

} // namespace xp2::GameEffects::Effects
