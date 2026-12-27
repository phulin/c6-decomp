#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "uint.hpp"

namespace GameEffects::Effects {

class DiplomacySettledCities final : public GameEffects::Effects::DiplomacySimpleEffect {
    bool m_IncludeCapital;
    uint m_Penalty;
    int m_Range;
public:
    // XP2 declaration 0x2367920
    static const char * GetTypeName();
    // XP2 declaration 0x2367930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367b80
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2367c00
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2367c10
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2367c20
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2434210
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
    // XP2 declaration 0x2367aa0
    virtual bool CanSendStatement(GameCore::PlayerTypes otherPlayer, int modifierId);
private:
    // XP2 declaration 0x2367940
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2367a50
    bool HasNewIncursions(GameCore::PlayerTypes otherPlayer, uint SinceTurn) const;
};

} // namespace GameEffects::Effects
