#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITradeRouteInterface.hpp"
#include "GameEffects/Effects/TradeRouteEffect.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Trade/Route.hpp"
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

// Linux XP2 RVA 0x23af6b0
bool TradeRouteEffect::Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x2592790
TradeRouteEffect::TradeRouteEffect() = default;

// Linux XP2 RVA 0x2436f10
TradeRouteEffect::~TradeRouteEffect() = default;

// Linux XP2 RVA 0x23af6c0
bool TradeRouteEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<ITradeRouteInterface>();
    auto* target = subject ? subject->EditRoute() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23af700
bool TradeRouteEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<ITradeRouteInterface>();
    auto* target = subject ? subject->EditRoute() : nullptr;
    return target && Remove(*target);
}

} // namespace GameEffects::Effects
