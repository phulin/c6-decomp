#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitSeaMovesEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitSeaMovesEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0020
GameEffectAnalysis::AnalysisData* AdjustUnitSeaMovesEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5474, 0x33, 0) MoveData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20d0110
bool AdjustUnitSeaMovesEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const MoveData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player && analysis.Unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) {
        float bonus = 0.0f;
        if (analysis.Unit->GetMaxMoves() > 0) {
            const int cost = analysis.Player->GetUnits().GetCost(analysis.Unit->GetType());
            bonus = (static_cast<float>(cost) * 0.5f) * static_cast<float>(data->m_amount);
            bonus /= static_cast<float>(analysis.Unit->GetMaxMoves());
        }
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(FixedPoint{bonus}, YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }

    return true;
}

} // namespace GameCore::AI
