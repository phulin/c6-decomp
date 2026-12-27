#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerGreatPersonEarned.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerGreatPersonEarned.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6b30
const char * AdjustPlayerEraScorePerGreatPersonEarned::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_GREAT_PERSON_EARNED"; }

// Linux XP2 RVA 0x23a6b40
void AdjustPlayerEraScorePerGreatPersonEarned::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a6b50
bool AdjustPlayerEraScorePerGreatPersonEarned::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerGreatPersonEarned.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>> autoregAdjustPlayerEraScorePerGreatPersonEarned;
}
