#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerCurrentTech.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerCurrentTech.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a68d0
const char * AdjustPlayerEraScorePerCurrentTech::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CURRENT_TECH"; }

// Linux XP2 RVA 0x23a68e0
void AdjustPlayerEraScorePerCurrentTech::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a68f0
bool AdjustPlayerEraScorePerCurrentTech::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerCurrentTech.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>> autoregAdjustPlayerEraScorePerCurrentTech;
}
