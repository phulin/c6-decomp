#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyForceIncursion.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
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
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyForceIncursion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>> autoregDiplomacyForceIncursion;
}
