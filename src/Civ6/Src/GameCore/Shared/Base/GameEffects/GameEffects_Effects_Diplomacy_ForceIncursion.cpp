#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ForceIncursion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyForceIncursion.cpp.h"

// Linux XP2 RVA 0x2367040
bool GameEffects::Effects::DiplomacyForceIncursion::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2366ed0
bool DiplomacyForceIncursion::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const GameCore::PlayerTypes other = object->GetID();
    const GameCore::FixedPoint watch = GetOwner()->GetDiplomaticAI().GetMinimalForceStrengthToWatch();
    const GameCore::FixedPoint worry = GetOwner()->GetDiplomaticAI().GetMinimalForceStrengthToWorry();
    const GameCore::FixedPoint strength(
        GetOwner()->GetMilitaryAI().GetRegionalStrengthOf(other));

    int value = 0;
    if (!(strength < GameCore::FixedPoint(0.5f) * watch)) {
        if (strength < watch)
            value = -1;
        else if (strength < worry)
            value = -2;
        else
            value = strength < GameCore::FixedPoint(2) * worry ? -3 : -4;
    }
    SetModifierValue(value);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2367030
bool DiplomacyForceIncursion::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2366eb0
const char * DiplomacyForceIncursion::GetTypeName() { return "EFFECT_DIPLOMACY_FORCE_INCURSION"; }

// Linux XP2 RVA 0x2366ec0
void DiplomacyForceIncursion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2434120
const char * DiplomacyForceIncursion::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_INCURSION";
}

// Linux XP2 RVA 0x2367050
void DiplomacyForceIncursion::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>> autoregDiplomacyForceIncursion;
}
