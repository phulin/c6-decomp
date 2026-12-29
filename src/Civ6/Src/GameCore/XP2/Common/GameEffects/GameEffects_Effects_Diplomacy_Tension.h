#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyTension final : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23dc350
    static const char * GetTypeName();
    // XP2 declaration 0x23dc360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc370
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dc3f0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dc400
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23dc410
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2438aa0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2438aa0
inline const char * DiplomacyTension::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TENSION";
}

} // namespace GameEffects::Effects
