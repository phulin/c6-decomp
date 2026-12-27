#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitEraStrengthModifier.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitEraStrengthModifier.cpp.h"

// Linux XP2 RVA 0x2357210
bool GameEffects::Effects::AdjustUnitEraStrengthModifier::SupportsRemove() const {
    return true;
}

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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitEraStrengthModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>> autoregAdjustUnitEraStrengthModifier;
}
