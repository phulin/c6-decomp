#include "Platform/Memory.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/AdjustUnitNoForeignSpreadEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "au/GameCore/AI/AdjustUnitNoForeignSpreadEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_RELIGIOUS;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20da5d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitNoForeignSpreadEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ForeignSpreadData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("NoSpread", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8371, 0x33, 0) ForeignSpreadData;
    data->m_noSpread = value;
    return data;
}


// Linux XP2 RVA 0x20da6a0
bool AdjustUnitNoForeignSpreadEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const int numCities = analysis.Player->GetCities().GetCount();
    int numNoSpreadUnits = 0;
    for (const auto& unit : analysis.Player->GetUnits()) {
        if (unit.GetReligion().IsNoForeignSpread()) ++numNoSpreadUnits;
    }

    const FixedPoint baseValue = ValueManager::NormalizePseudoYields(
        FixedPoint{3}, GameCore::PSEUDOYIELD_UNIT_RELIGIOUS, analysis.Player,
        static_cast<PlayerTypes>(-1));
    const FixedPoint expectedValue =
        baseValue * FixedPoint{numNoSpreadUnits} / FixedPoint{numCities};
    analysis.ExpectedBonusValue -= ValueManager::DiscountTimedIncomeStream(
        expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI
