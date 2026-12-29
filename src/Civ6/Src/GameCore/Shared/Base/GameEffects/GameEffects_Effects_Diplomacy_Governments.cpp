#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Governments.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/inc/GameCore/Definitions/GetGovernmentDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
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
#include "au/GameEffects/Effects/DiplomacyGovernments.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23670a0
const char * DiplomacyGovernments::GetTypeName() { return "EFFECT_DIPLOMACY_GOVERNMENTS"; }

// Linux XP2 RVA 0x23670b0
void DiplomacyGovernments::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23670c0
bool DiplomacyGovernments::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto & governments = GameCore::Definitions::GetGovernmentDefinitions();
    object->GetID();
    GameCore::Player::Culture & ownerCulture = GetOwner()->EditCulture();
    GameCore::Player::Culture & otherCulture = object->EditCulture();
    const GameCore::GovernmentTypes ownerGovernment = ownerCulture.GetCurrentGovernment();
    const GameCore::GovernmentTypes otherGovernment = otherCulture.GetCurrentGovernment();

    int modifierValue = 0;
    if (ownerGovernment != GameCore::GovernmentTypes::NO_GOVERNMENT &&
        otherGovernment != GameCore::GovernmentTypes::NO_GOVERNMENT) {
        if (ownerGovernment != otherGovernment) {
            modifierValue += unsigned((GameCore::FixedPoint(governments.At(static_cast<unsigned>(ownerGovernment))
                ->GetOtherGovernmentIntolerance()) * ownerCulture.GetOtherGovernmentIntoleranceMultiplier()).AsInt())
                + ownerCulture.GetOtherGovernmentIntoleranceModifier(ownerGovernment, otherGovernment);
            modifierValue += unsigned((GameCore::FixedPoint(governments.At(static_cast<unsigned>(otherGovernment))
                ->GetOtherGovernmentIntolerance()) * otherCulture.GetOtherGovernmentIntoleranceMultiplier()).AsInt())
                + otherCulture.GetOtherGovernmentIntoleranceModifier(otherGovernment, ownerGovernment);
        } else {
            modifierValue -= unsigned((GameCore::FixedPoint(governments.At(static_cast<unsigned>(ownerGovernment))
                ->GetOtherGovernmentIntolerance()) * ownerCulture.GetOtherGovernmentIntoleranceMultiplier()).AsInt());
            modifierValue -= unsigned((GameCore::FixedPoint(governments.At(static_cast<unsigned>(otherGovernment))
                ->GetOtherGovernmentIntolerance()) * otherCulture.GetOtherGovernmentIntoleranceMultiplier()).AsInt());
            modifierValue /= 2;
        }
    }

    SetModifierValue(modifierValue);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x23672f0
bool DiplomacyGovernments::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2367300
void DiplomacyGovernments::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>> autoregDiplomacyGovernments;
}
