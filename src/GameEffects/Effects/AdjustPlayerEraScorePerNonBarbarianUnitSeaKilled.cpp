#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6ec0
const char * AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_NON_BARBARIAN_UNIT_SEA_KILLED"; }

// Linux XP2 RVA 0x23a6ed0
void AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a6ee0
bool AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>> autoregAdjustPlayerEraScorePerNonBarbarianUnitSeaKilled;
}
