#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustExtraUnitEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustExtraUnitEffect.cpp.h"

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

// Linux XP2 RVA 0x20d47a0
bool AdjustExtraUnitEffect::Analyze(GameModifierAnalysis& analysis,
                                    const GameEffectAnalysis::AnalysisData* baseData,
                                    AiMapChanges&) const {
    const ExtraUnitData* data = static_cast<const ExtraUnitData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Unit->GetType() == data->m_unit) {
        analysis.ExpectedBonusValue +=
            data->m_extraCopies * analysis.Player->GetUnits().GetCost(data->m_unit);
    } else if (analysis.City) {
        analysis.ExpectedBonusValue +=
            data->m_extraCopies * analysis.Player->GetUnits().GetCost(data->m_unit);
    }
    return true;
}

} // namespace GameCore::AI
