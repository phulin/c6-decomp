#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d35e0
const char * AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_NON_BARBARIAN_UNIT_KILLED_BY_GDR"; }

// Linux XP2 RVA 0x23d35f0
void AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3600
bool AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>> autoregAdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR;
}
