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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434210
inline const char * DiplomacySettledCities::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_SETTLED_CITIES";
}

} // namespace GameEffects::Effects
