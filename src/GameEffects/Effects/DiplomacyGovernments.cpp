#include "GameEffects/Effects/DiplomacyGovernments.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definitions/GetGovernmentDefinitions.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyGovernments.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>> autoregDiplomacyGovernments;
}
