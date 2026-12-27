#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitBypassWallsPromotionClass.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitBypassWallsPromotionClass.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7890
const char * AdjustUnitBypassWallsPromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_WALLS_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x23d78a0
void AdjustUnitBypassWallsPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d78b0
bool AdjustUnitBypassWallsPromotionClass::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_PromotionClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("PromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d7920
bool AdjustUnitBypassWallsPromotionClass::Apply(GameEffects::UnitReference object) {
    object->AddBypassWallsPromotionClass(m_PromotionClass);
    return true;
}

// Linux XP2 RVA 0x23d7940
bool AdjustUnitBypassWallsPromotionClass::Remove(GameEffects::UnitReference object) {
    object->RemoveBypassWallsPromotionClass(m_PromotionClass);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitBypassWallsPromotionClass.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>> autoregAdjustUnitBypassWallsPromotionClass;
}
