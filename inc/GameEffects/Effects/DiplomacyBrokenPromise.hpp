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

class DiplomacyBrokenPromise final : public GameEffects::Effects::DiplomacySimpleEffect {
    uint m_ModifierPerTransgression;
public:
    // XP2 declaration 0x2366800
    static const char * GetTypeName();
    // XP2 declaration 0x2366810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23668b0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366970
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366980
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2366990
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2434090
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2366820
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
