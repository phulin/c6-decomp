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
    auto data = std::make_unique<XpData>();
    const auto gold = Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD");
    data->m_amount = ValueManager::NormalizeYields(FixedPoint{float(amount) * 0.01f}, YieldTypes(gold), nullptr);
    return data.release();
}

} // namespace GameCore::AI
