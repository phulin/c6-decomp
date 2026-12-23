#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf3a0
GameEffectAnalysis::AnalysisData* AdjustUnitProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (type == UINT32_MAX || !amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5278, 0x33, 0) UnitProductionData;
    data->m_multiplier = float(amount) * 0.01f;
    data->m_unit = UnitTypes(int(type));
    const auto* unit = Definitions::GetUnitDefinitions().At(type);
    data->m_requiredTech = unit->GetPrereqTechReference()
        ? TechTypes(unit->GetPrereqTechReference()->GetCollectionIndex()) : TechTypes(-1);
    return data;
}

} // namespace GameCore::AI
