#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitXpEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ccd60
GameEffectAnalysis::AnalysisData* AdjustUnitXpEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    XpData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4646, 0x33, 0) XpData;
    data->m_amount = ValueManager::NormalizeYields(FixedPoint{float(amount) * 0.01f}, YIELD_GOLD, nullptr);
    return data;
}

} // namespace GameCore::AI
