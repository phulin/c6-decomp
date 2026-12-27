#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerCityReligionConversion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerCityReligionConversion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a61b0
const char * AdjustPlayerEraScorePerCityReligionConversion::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CITY_RELIGION_CONVERSION"; }

// Linux XP2 RVA 0x23a61c0
void AdjustPlayerEraScorePerCityReligionConversion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a61d0
bool AdjustPlayerEraScorePerCityReligionConversion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerCityReligionConversion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>> autoregAdjustPlayerEraScorePerCityReligionConversion;
}
