#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantFaithFromHarvest.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d56a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantFaithFromHarvest::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FaithData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6990, 0x33, 0) FaithData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d5790
bool GrantFaithFromHarvest::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const FaithData*>(baseData);
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(FixedPoint{data->m_amount}, YIELD_FAITH, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
