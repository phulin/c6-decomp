#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerArtifactExtracted.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerArtifactExtracted.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6080
const char * AdjustPlayerEraScorePerArtifactExtracted::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_ARTIFACT_EXTRACTED"; }

// Linux XP2 RVA 0x23a6090
void AdjustPlayerEraScorePerArtifactExtracted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a60a0
bool AdjustPlayerEraScorePerArtifactExtracted::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerArtifactExtracted.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>> autoregAdjustPlayerEraScorePerArtifactExtracted;
}
