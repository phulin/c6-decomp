#include "GameEffects/Effects/AdjustUnitHiddenVisibility.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitHiddenVisibility.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358680
const char * AdjustUnitHiddenVisibility::GetTypeName() { return "EFFECT_ADJUST_UNIT_HIDDEN_VISIBILITY"; }

// Linux XP2 RVA 0x2358690
void AdjustUnitHiddenVisibility::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23586a0
bool AdjustUnitHiddenVisibility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bHidden = args.GetBooleanValue("Hidden", false);
    return true;
}

// Linux XP2 RVA 0x2358700
bool AdjustUnitHiddenVisibility::Apply(GameEffects::UnitReference object) {
    GameCore::Unit::Manager::Edit().SetHiddenVisibility(object, m_bHidden);
    return true;
}

// Linux XP2 RVA 0x2358730
bool AdjustUnitHiddenVisibility::Remove(GameEffects::UnitReference object) {
    GameCore::Unit::Manager::Edit().SetHiddenVisibility(object, !m_bHidden);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitHiddenVisibility.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>> autoregAdjustUnitHiddenVisibility;
}
