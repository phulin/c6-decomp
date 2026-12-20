#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/Effects/GovernorEffect.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/Effects/AssignCityProperty.hpp"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adf00
bool GovernorEffect::Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x25834f0
GovernorEffect::GovernorEffect() = default;

// Linux XP2 RVA 0x2436d00
GovernorEffect::~GovernorEffect() = default;

// Linux XP2 RVA 0x23adf10
bool GovernorEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IGovernorInterface>();
    auto* target = subject ? subject->EditGovernor() : nullptr;
    return target && Apply(target);
}

// Linux XP2 RVA 0x23adf50
bool GovernorEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<IGovernorInterface>();
    auto* target = subject ? subject->EditGovernor() : nullptr;
    return target && Remove(target);
}

} // namespace GameEffects::Effects
