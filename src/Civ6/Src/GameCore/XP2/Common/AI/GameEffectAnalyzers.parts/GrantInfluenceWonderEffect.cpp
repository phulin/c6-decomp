#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantInfluenceWonderEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d49c0
GameEffectAnalysis::AnalysisData* GrantInfluenceWonderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount <= 0) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6729, 0x33, 0) GrantInfluenceData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20d4ab0
bool GrantInfluenceWonderEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantInfluenceData*>(baseData);
    const int numInfluenceGained = static_cast<int>(
        static_cast<unsigned int>(data->m_amount) *
        static_cast<unsigned int>(analysis.Player->GetInfluence().GetPointsThreshold()));
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            FixedPoint{numInfluenceGained}, PSEUDOYIELD_INFLUENCE,
            analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI
