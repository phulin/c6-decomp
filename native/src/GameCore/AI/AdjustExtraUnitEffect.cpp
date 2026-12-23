#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustExtraUnitEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4670
GameEffectAnalysis::AnalysisData* AdjustExtraUnitEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    ExtraUnitData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6655, 0x33, 0) ExtraUnitData;
    data->m_extraCopies = amount;
    data->m_unit = UnitTypes(type);
    return data;
}

} // namespace GameCore::AI
