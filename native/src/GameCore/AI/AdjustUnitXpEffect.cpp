#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitXpEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ccd60
GameEffectAnalysis::AnalysisData* AdjustUnitXpEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4646, 0x33, 0) XpData;
    const auto gold = Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD");
    data->m_amount = ValueManager::NormalizeYields(FixedPoint{float(amount) * 0.01f}, YieldTypes(gold), nullptr);
    return data;
}

} // namespace GameCore::AI
