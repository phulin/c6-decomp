#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitGrantExperienceEffect.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdd60
GameEffectAnalysis::AnalysisData* AdjustUnitGrantExperienceEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4934, 0x33, 0) XpData;
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20cde80
bool AdjustUnitGrantExperienceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const XpData*>(baseData);
    if (!data) return false;

    const GameCore::UnitTypes unitType = analysis.Unit ? analysis.Unit->GetType() : analysis.Unit1;

    if (unitType != static_cast<GameCore::UnitTypes>(-1) && analysis.Player) {
        int xpNeededForLevel = analysis.Unit
            ? analysis.Unit->GetExperience().GetExperienceForNextLevel()
            : GameCore::Unit::Experience::GetExperienceForLevel(1);
        int currentLevel = analysis.Unit ? analysis.Unit->GetExperience().GetLevel() : 1;
        const FixedPoint xpValue = data->m_amount >= FixedPoint{0}
            ? std::min(data->m_amount / FixedPoint{xpNeededForLevel}, FixedPoint{1})
            : FixedPoint{1};
        const FixedPoint value = xpValue * FixedPoint{currentLevel};
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    } else if (analysis.Player) {
        for (GameCore::Definition::Unit* const& unit : GameCore::Definitions::GetUnitDefinitions()) {
            const GameCore::UnitTypes unitType = static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex());
            FixedPoint unitValue{0};
            for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
                unitValue = std::max(unitValue, city.GetCityBuildAI().CachedPresentValueOf(unitType));
            }
            if (unitValue > FixedPoint{0}) {
                const int xpNeededForLevel = GameCore::Unit::Experience::GetExperienceForLevel(1);
                const int currentLevel = 1;
                const FixedPoint xpValue = data->m_amount >= FixedPoint{0}
                    ? std::min(data->m_amount / FixedPoint{xpNeededForLevel}, FixedPoint{1})
                    : FixedPoint{1};
                const FixedPoint value = xpValue * FixedPoint{currentLevel};
                analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
                    value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
            }
        }
    }
    return true;
}

} // namespace GameCore::AI
