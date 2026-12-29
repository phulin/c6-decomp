#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AddReligiousUnitEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd9b0
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousUnitEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    UnitData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            457, 0x33, 0) UnitData;
        data->m_religiousUnit = UnitTypes(int(type));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bda80
bool AddReligiousUnitEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;

    const auto* data = static_cast<const UnitData*>(baseData);
    if (data->m_religiousUnit != static_cast<UnitTypes>(-1)) {
        FixedPoint unitValue(0);
        GameCore::PlotCoord invalidPlot;
        for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
            const FixedPoint cityValue = ValueManager::Value(
                data->m_religiousUnit, FixedPoint(analysis.DiscountRate), analysis.StartTurn,
                analysis.TimeHorizon, *analysis.Player, city) / FixedPoint(10);
            unitValue = std::max(unitValue, cityValue);
        }

        analysis.ExpectedBonusValue += unitValue.AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI
