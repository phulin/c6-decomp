#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Effects/AdjustUnitMoveAndAttack.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitMoveAndAttack.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23598d0
const char * AdjustUnitMoveAndAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_MOVE_AND_ATTACK"; }

// Linux XP2 RVA 0x23598e0
void AdjustUnitMoveAndAttack::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23598f0
bool AdjustUnitMoveAndAttack::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_CanAttack = args.GetBooleanValue("CanAttack", false);
    return true;
}

// Linux XP2 RVA 0x2359950
bool AdjustUnitMoveAndAttack::Apply(GameEffects::UnitReference object) {
    object->SetCanAttackAfterMoving(m_CanAttack);
    return true;
}

// Linux XP2 RVA 0x2359970
bool AdjustUnitMoveAndAttack::Remove(GameEffects::UnitReference object) {
    object->SetCanAttackAfterMoving(!m_CanAttack);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitMoveAndAttack.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>> autoregAdjustUnitMoveAndAttack;
}
