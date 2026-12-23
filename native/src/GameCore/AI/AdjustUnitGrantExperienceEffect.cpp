#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitGrantExperienceEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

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
    if (!analysis.Player) return true;

    if (unitType != GameCore::UnitTypes{-1} && analysis.Player) {
        int xpNeededForLevel;
        int currentLevel;
        if (analysis.Unit) {
            xpNeededForLevel = analysis.Unit->GetExperience().GetExperienceForNextLevel();
            currentLevel = analysis.Unit->GetExperience().GetLevel();
        } else {
            xpNeededForLevel = GameCore::Unit::Experience::GetExperienceForLevel(1);
            currentLevel = 1;
        }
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
