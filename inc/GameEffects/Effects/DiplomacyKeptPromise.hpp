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

class DiplomacyKeptPromise final : public GameEffects::Effects::DiplomacySimpleEffect {
    uint m_ModifierPerKeptPromise;
public:
    // XP2 declaration 0x2367350
    static const char * GetTypeName();
    // XP2 declaration 0x2367360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367400
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23674c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23674d0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23674e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2367370
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2434180
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

} // namespace GameEffects::Effects
