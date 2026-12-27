#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGamePromotionClass.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitEnableWallAttackWholeGamePromotionClass.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7ca0
const char * AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x23d7cb0
void AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7cc0
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_PromotionClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("PromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d7d30
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeEnableWallAttackWholeGamePromotionClass(m_PromotionClass, 1);
    return true;
}

// Linux XP2 RVA 0x23d7d50
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeEnableWallAttackWholeGamePromotionClass(m_PromotionClass, -1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGamePromotionClass.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>> autoregAdjustUnitEnableWallAttackWholeGamePromotionClass;
}
