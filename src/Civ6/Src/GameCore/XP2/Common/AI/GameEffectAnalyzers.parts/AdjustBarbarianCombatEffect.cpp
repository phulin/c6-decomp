#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustBarbarianCombatEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3150
GameEffectAnalysis::AnalysisData* AdjustBarbarianCombatEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CombatAdjustmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount != 0) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6263, 0x33, 0) CombatAdjustmentData;
        const float scaling = Context::Globals::GetParameters()->COMBAT_POWER_SCALING();
        data->m_multiplier = std::exp(scaling * float(amount));
    }
    return data;
}

// Linux XP2 RVA 0x20d32a0
bool AdjustBarbarianCombatEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CombatAdjustmentData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit || !analysis.Player) return true;
    if (!analysis.Unit->GetPlot() || !analysis.Unit->IsCombat()) return true;

    const CivKnowledge& playerKnowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    const auto* unitArea = analysis.Unit->GetPlot()->GetArea();
    const Player::Manager& playerManager = Player::Manager::GetInstance();
    FixedPoint barbarianStrength{0};
    for (const PlayerTypes& babarians : playerManager.GetAliveBarbarianIDs()) {
        barbarianStrength += FixedPoint{
            playerKnowledge.GetArmyStrength(babarians, unitArea, nullptr, 10)};
    }
    const FixedPoint myStrength{
        playerKnowledge.GetArmyStrength(analysis.Player->GetID(), unitArea, nullptr, 10)};
    if (myStrength < barbarianStrength) {
        const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
            data->m_multiplier, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI
