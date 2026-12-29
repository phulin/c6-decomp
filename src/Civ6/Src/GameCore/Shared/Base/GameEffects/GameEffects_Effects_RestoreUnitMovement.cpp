#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_RestoreUnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityIgnoreStrategicResourceRequirements.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitMaxLevel.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AssignCityProperty.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoPlotUnits.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoAdjacentPlotUnits.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachUnitModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>> autoregRestoreUnitMovement;
}
