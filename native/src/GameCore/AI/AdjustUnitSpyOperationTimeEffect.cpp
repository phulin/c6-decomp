#include "Platform/Memory.hpp"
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
    OperationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto operation = processor.GetDefinitionIndex("OperationType",
        Definitions::GetUnitOperationDefinitions(), UINT32_MAX);
    if (!amount || operation == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8555, 0x33, 0) OperationData;
    data->m_Amount = amount;
    data->opType = UnitOperationTypes(operation);
    return data;
}

} // namespace GameCore::AI
