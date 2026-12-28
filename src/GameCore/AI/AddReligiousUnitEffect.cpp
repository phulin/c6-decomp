#include "Platform/Memory.hpp"
#include "GameCore/AI/AddReligiousUnitEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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
