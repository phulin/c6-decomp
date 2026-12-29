#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerContinentDiscovered.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerContinentDiscovered.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6410
const char * AdjustPlayerEraScorePerContinentDiscovered::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CONTINENT_DISCOVERED"; }

// Linux XP2 RVA 0x23a6420
void AdjustPlayerEraScorePerContinentDiscovered::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a6430
bool AdjustPlayerEraScorePerContinentDiscovered::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>> autoregAdjustPlayerEraScorePerContinentDiscovered;
}
