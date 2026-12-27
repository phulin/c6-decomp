#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitDiploVizCombatModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitDiploVizCombatModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9200
const char * AdjustUnitDiploVizCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIPLO_VISIBILITY_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x23a9210
void AdjustUnitDiploVizCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9220
bool AdjustUnitDiploVizCombatModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_bDeltaWithOpponent = args.GetBooleanValue("DeltaWithOpponent", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitDiploVizCombatModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>> autoregAdjustUnitDiploVizCombatModifier;
}
