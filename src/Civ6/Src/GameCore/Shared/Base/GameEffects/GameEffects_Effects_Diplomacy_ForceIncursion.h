#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyForceIncursion final : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2366eb0
    static const char * GetTypeName();
    // XP2 declaration 0x2366ec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366ed0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2367030
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2367040
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2367050
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2434120
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434120
inline const char * DiplomacyForceIncursion::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_INCURSION";
}

} // namespace GameEffects::Effects
