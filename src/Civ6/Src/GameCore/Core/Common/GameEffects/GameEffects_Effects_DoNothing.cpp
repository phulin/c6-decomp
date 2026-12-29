#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_DoNothing.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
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
#include "au/GameEffects/Effects/DoNothing.cpp.h"

// Linux XP2 RVA 0x2327db0
bool GameEffects::Effects::DoNothing::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2327d70
const char * DoNothing::GetTypeName() { return "EFFECT_DO_NOTHING"; }

// Linux XP2 RVA 0x2327d80
void DoNothing::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2327d90
bool DoNothing::Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x2327da0
bool DoNothing::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) { return true; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>> autoregDoNothing;
}
