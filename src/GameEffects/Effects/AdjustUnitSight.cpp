#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Effects/AdjustUnitSight.hpp"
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
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitSight.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b480
const char * AdjustUnitSight::GetTypeName() { return "EFFECT_ADJUST_UNIT_SIGHT"; }

// Linux XP2 RVA 0x235b490
void AdjustUnitSight::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235b4a0
bool AdjustUnitSight::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235b520
bool AdjustUnitSight::Apply(GameEffects::UnitReference object) {
    object->ChangeSightRange(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235b540
bool AdjustUnitSight::Remove(GameEffects::UnitReference object) {
    object->ChangeSightRange(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitSight.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>> autoregAdjustUnitSight;
}
