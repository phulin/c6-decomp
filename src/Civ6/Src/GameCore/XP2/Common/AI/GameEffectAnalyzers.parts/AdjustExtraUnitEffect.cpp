#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
