#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScore.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5c80
const char * AdjustPlayerEraScore::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_PRIDE_MOMENT"; }

// Linux XP2 RVA 0x23a5c90
void AdjustPlayerEraScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a5ca0
bool AdjustPlayerEraScore::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_iMinScore = args.GetNumericValue("MinScore", 1).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a5d70
bool AdjustPlayerEraScore::Apply(GameEffects::PlayerReference object) {
    GameCore::Game::Eras::Edit().ChangeExtraScorePerPrideMoment(object->GetID(), m_iAmount);
    GameCore::Game::Eras::Edit().SetMinScoreForExtraEraScore(object->GetID(), m_iMinScore);
    return true;
}

// Linux XP2 RVA 0x23a5dc0
bool AdjustPlayerEraScore::Remove(GameEffects::PlayerReference object) {
    GameCore::Game::Eras::Edit().ChangeExtraScorePerPrideMoment(object->GetID(), -m_iAmount);
    GameCore::Game::Eras::Edit().SetMinScoreForExtraEraScore(object->GetID(), 1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>> autoregAdjustPlayerEraScore;
}
