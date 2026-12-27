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

class DiplomacyBrokenPledge final : public GameEffects::Effects::DiplomacySimpleEffect {
    uint m_ModifierPerTransgression;
public:
    // XP2 declaration 0x23ac770
    static const char * GetTypeName();
    // XP2 declaration 0x23ac780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ac820
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac8e0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac8f0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23ac900
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2436b10
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23ac790
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
