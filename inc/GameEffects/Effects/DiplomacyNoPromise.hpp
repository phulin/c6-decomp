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

class DiplomacyNoPromise final : public GameEffects::Effects::DiplomacySimpleEffect {
    uint m_ModifierPerTransgression;
public:
    // XP2 declaration 0x2367530
    static const char * GetTypeName();
    // XP2 declaration 0x2367540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23675e0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23676a0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23676b0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23676c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x24341b0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2367550
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
