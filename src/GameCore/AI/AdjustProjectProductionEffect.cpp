#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustProjectProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Project.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustProjectProductionEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cb460
GameEffectAnalysis::AnalysisData* AdjustProjectProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    ProjectProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4239, 0x33, 0) ProjectProductionData;
    data->m_amount = float(amount) * 0.01f;
    data->m_project = ProjectTypes(processor.GetDefinitionIndex("ProjectType", Definitions::GetProjectDefinitions(), UINT32_MAX));
    return data;
}

// Linux XP2 RVA 0x20cb5d0
bool AdjustProjectProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto* data = static_cast<const ProjectProductionData*>(baseData);
    auto project = data->m_project != static_cast<ProjectTypes>(-1) ? data->m_project : analysis.Project;
    if (project != static_cast<ProjectTypes>(-1)) {
        if (data->m_amount > FixedPoint{0}) {
            FixedPoint bestCityProduction{0};
            if (analysis.City && analysis.City->GetBuildQueue().CanAdvance(project, true, nullptr, false)) {
                if (analysis.City->GetYield(YIELD_PRODUCTION) > bestCityProduction)
                    bestCityProduction = analysis.City->GetYield(YIELD_PRODUCTION);
            }
            analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(
                    bestCityProduction * data->m_amount, YIELD_PRODUCTION, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
        } else {
            FixedPoint bestCityProduction{0};
            int numCities = analysis.Player->GetCities().GetCount();
            for (GameCore::Player::Instance * const & major : Player::Manager::GetInstance().GetAliveMajors()) {
                if (major == analysis.Player) continue;
                for (const City::Instance& city : major->GetCities()) {
                    if (!city.GetBuildQueue().CanAdvance(project, true, nullptr, false)) continue;
                    if (city.GetYield(YIELD_PRODUCTION) > bestCityProduction)
                        bestCityProduction = city.GetYield(YIELD_PRODUCTION);
                }
            }
            bestCityProduction /= FixedPoint{numCities == 0 ? 1 : numCities};
            analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(
                    -bestCityProduction * data->m_amount, YIELD_PRODUCTION, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
        return true;
    }
    return true;
}

} // namespace GameCore::AI
