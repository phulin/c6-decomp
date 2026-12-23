#include "GameCore/AI/AdjustUnitSpyOperationTimeEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20db050
GameEffectAnalysis::AnalysisData* AdjustUnitSpyOperationTimeEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto operation = processor.GetDefinitionIndex("OperationType",
        Definitions::GetUnitOperationDefinitions(), UINT32_MAX);
    if (!amount || operation == UINT32_MAX) return nullptr;
    auto data = std::make_unique<OperationData>();
    data->m_Amount = amount;
    data->opType = UnitOperationTypes(operation);
    return data.release();
}

} // namespace GameCore::AI
