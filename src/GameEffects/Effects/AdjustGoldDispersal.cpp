#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustGoldDispersal.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGoldDispersal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cd20
const char * AdjustGoldDispersal::GetTypeName() { return "EFFECT_ADJUST_GOLD_DISPERSAL"; }

// Linux XP2 RVA 0x234cd30
void AdjustGoldDispersal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234cd40
bool AdjustGoldDispersal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("Improvement", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGoldDispersal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>> autoregAdjustGoldDispersal;
}
