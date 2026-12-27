#include "GameEffects/Effects/DoNothing.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DoNothing.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>> autoregDoNothing;
}
