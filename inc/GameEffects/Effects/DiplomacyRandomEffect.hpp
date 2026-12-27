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

class DiplomacyRandomEffect final : public GameEffects::Effects::DiplomacySimpleEffect {
    static const int RELATIONSHIP_SET;
    uint m_MaxRandomValue;
    int m_DifficultyOffset;
public:
    // XP2 declaration 0x23acd10
    static const char * GetTypeName();
    // XP2 declaration 0x23acd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ace00
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23acf30
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23acf40
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23acf50
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2436ba0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23acd30
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
