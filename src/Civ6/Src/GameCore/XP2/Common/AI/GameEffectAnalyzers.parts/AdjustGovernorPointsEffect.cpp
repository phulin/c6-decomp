#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/AdjustGovernorPointsEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_GOVERNOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c8130
GameEffectAnalysis::AnalysisData* AdjustGovernorPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GovernorData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int delta = processor.GetNumericValue("Delta", 0).AsInt();
    if (delta) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3450, 0x33, 0) GovernorData;
        data->m_amount = delta;
    }
    return data;
}

// Linux XP2 RVA 0x20c8220
bool AdjustGovernorPointsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const GovernorData*>(baseData);
    if (analysis.Player) {
        const Governors& playerGovernors = Governors::Get(analysis.Player->GetID());
        FixedPoint value = ValueManager::NormalizePseudoYields(
            playerGovernors.BestGovernorValue() * FixedPoint{data->m_amount},
            GameCore::PSEUDOYIELD_GOVERNOR, analysis.Player, static_cast<PlayerTypes>(-1));
        value = ValueManager::DiscountFixedAmount(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI
