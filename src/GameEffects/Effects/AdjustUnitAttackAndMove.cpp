#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Effects/AdjustUnitAttackAndMove.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitAttackAndMove.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355330
const char * AdjustUnitAttackAndMove::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_AND_MOVE"; }

// Linux XP2 RVA 0x2355340
void AdjustUnitAttackAndMove::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355350
bool AdjustUnitAttackAndMove::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_CanMove = args.GetBooleanValue("CanMove", false);
    return true;
}

// Linux XP2 RVA 0x23553b0
bool AdjustUnitAttackAndMove::Apply(GameEffects::UnitReference object) {
    object->SetCanMoveAfterAttacking(m_CanMove ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23553d0
bool AdjustUnitAttackAndMove::Remove(GameEffects::UnitReference object) {
    object->SetCanMoveAfterAttacking(m_CanMove ? -1 : 1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitAttackAndMove.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>> autoregAdjustUnitAttackAndMove;
}
