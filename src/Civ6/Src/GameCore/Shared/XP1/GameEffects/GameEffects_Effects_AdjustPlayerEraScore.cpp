#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScore.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>> autoregAdjustPlayerEraScore;
}
