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

class DiplomacyConvertCity final : public GameEffects::Effects::DiplomacySimpleEffect {
    uint m_ConversionPenalty;
public:
    // XP2 declaration 0x23669e0
    static const char * GetTypeName();
    // XP2 declaration 0x23669f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366a90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366b40
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366b50
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2366b60
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2366a00
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x24340c0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

} // namespace GameEffects::Effects
