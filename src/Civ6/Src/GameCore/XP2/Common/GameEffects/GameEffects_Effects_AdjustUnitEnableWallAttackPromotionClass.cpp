#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitEnableWallAttackPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitStrengthFromCulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantStrengthPerAdjacentUnitType.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitEnableWallAttackPromotionClass.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7af0
const char * AdjustUnitEnableWallAttackPromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x23d7b00
void AdjustUnitEnableWallAttackPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7b10
bool AdjustUnitEnableWallAttackPromotionClass::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_PromotionClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("PromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d7b80
bool AdjustUnitEnableWallAttackPromotionClass::Apply(GameEffects::UnitReference object) {
    object->AddEnableWallAttackPromotionClass(m_PromotionClass);
    return true;
}

// Linux XP2 RVA 0x23d7ba0
bool AdjustUnitEnableWallAttackPromotionClass::Remove(GameEffects::UnitReference object) {
    object->RemoveEnableWallAttackPromotionClass(m_PromotionClass);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>> autoregAdjustUnitEnableWallAttackPromotionClass;
}
