#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerScienceBuildingConstructed.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerScienceBuildingConstructed.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6ff0
const char * AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_SCIENCE_BUILDING_CONSTRUCTED"; }

// Linux XP2 RVA 0x23a7000
void AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a7010
bool AdjustPlayerEraScorePerScienceBuildingConstructed::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerScienceBuildingConstructed.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>> autoregAdjustPlayerEraScorePerScienceBuildingConstructed;
}
