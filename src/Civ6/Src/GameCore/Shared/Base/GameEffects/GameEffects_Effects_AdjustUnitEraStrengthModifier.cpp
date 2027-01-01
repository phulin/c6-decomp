#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitEraStrengthModifier.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357110
const char * AdjustUnitEraStrengthModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_ERA_STRENGTH_MODIFIER"; }

// Linux XP2 RVA 0x2357120
void AdjustUnitEraStrengthModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357130
bool AdjustUnitEraStrengthModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>> autoregAdjustUnitEraStrengthModifier;

} // namespace

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23571b0
bool AdjustUnitEraStrengthModifier::Apply(GameEffects::UnitReference object) {
    auto& unit = *object;
    if (unit.GetCombat(false) > 0) unit.ChangeEraStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23571e0
bool AdjustUnitEraStrengthModifier::Remove(GameEffects::UnitReference object) {
    auto & unit = *object;
    if (unit.GetCombat(false) > 0) unit.ChangeEraStrengthModifier(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2357210
bool GameEffects::Effects::AdjustUnitEraStrengthModifier::SupportsRemove() const {
    return true;
}
