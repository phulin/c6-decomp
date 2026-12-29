#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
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
        3398, 0x33, 0) ForeignSpreadData;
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
