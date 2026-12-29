#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436ba0
inline const char * DiplomacyRandomEffect::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_RANDOM";
}

} // namespace GameEffects::Effects
