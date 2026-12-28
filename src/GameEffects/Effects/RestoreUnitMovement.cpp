#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/RestoreUnitMovement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"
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
#include "au/GameEffects/Effects/RestoreUnitMovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371090
const char * RestoreUnitMovement::GetTypeName() {
    return "EFFECT_RESTORE_UNIT_MOVEMENT";
}

// Linux XP2 RVA 0x23710a0
void RestoreUnitMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23710b0
bool RestoreUnitMovement::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    b_MovementOnly = args.GetBooleanValue("MovementOnly", false);
    return true;
}

// Linux XP2 RVA 0x2371110
bool RestoreUnitMovement::Apply(GameEffects::UnitReference object) {
    GameCore::Unit::Manager::Edit().RestoreMovement(object);
    if (!b_MovementOnly) GameCore::Unit::Manager::Edit().RestoreAttacksRemaining(object);
    return true;
}

// Linux XP2 RVA 0x2371160
bool RestoreUnitMovement::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/RestoreUnitMovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>> autoregRestoreUnitMovement;
}
