#include "Simulation/Stats/Units.hpp"
#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/AI/AdjustCityEraTagUnitProductionEffect.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20db4e0
GameEffectAnalysis::AnalysisData* AdjustCityEraTagUnitProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto promotion = processor.GetDefinitionIndex("UnitPromotionClass",
        Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX);
    const auto era = processor.GetDefinitionIndex("EraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (era == UINT32_MAX || !amount) return nullptr;
    auto data = std::make_unique<EraTagData>();
    data->m_Amount = amount;
    data->m_ClassTag = UnitPromotionClassTypes(promotion);
    data->m_EraType = EraTypes(era);
    return data.release();
}

// Linux XP2 RVA 0x20db650
bool AdjustCityEraTagUnitProductionEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const EraTagData*>(baseData);
    if (!data) return false;
    const auto* city = analysis.City;
    if (!city || data->m_EraType == EraTypes{-1}) return true;
    const auto* training = city->GetBuildQueue().effects.units;
    if (!training || !city->m_pCityBuildAI) return false;
    const auto& build = city->GetCityBuildAI();
    const auto& grants = build.manager().roster().player.world.cities.grants;
    const auto* owner = grants.game.GetPlayer(city->GetOwner());
    if (!owner || owner->GetEra() != int(data->m_EraType) || !owner->GetStats()) return false;
    const int best = owner->GetStats()->GetBestUnitOfPromotionClass(int(data->m_ClassTag),
        {grants.techs, grants.civics, [training](int type) { return training->CanEverTrain(type); }});
    const auto* unit = Definitions::GetUnitDefinitions().Find(unsigned(best));
    if (!unit) return false;
    const auto* manager = grants.game.components ? Unit::Manager::Get(*grants.game.components) : nullptr;
    if (!manager) return false;
    const auto era = manager->GetEra(unit);
    const auto& eras = Definitions::GetEraDefinitions();
    if (eras.At(unsigned(era))->GetChronologyIndex() < eras.At(unsigned(data->m_EraType))->GetChronologyIndex()) return false;

    const auto strength = FixedPoint{unit->GetCombat()} /
        FixedPoint{std::max(1, owner->GetStats()->GetMaxMeleeStrengthTrained())};
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto rate = build.GetCityYield(production) / FixedPoint{std::max(1, unit->GetCost())};
    const auto amount = (strength * rate).ScaleByPercentage(FixedPoint{data->m_Amount}, nullptr);
    const auto combat = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_UNIT_COMBAT")};
    const auto income = ValueManager::NormalizePseudoYields(amount, combat, owner, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0ae0
AdjustCityEraTagUnitProductionEffect::EraTagData::EraTagData() = default;

// Linux XP2 RVA 0x20e2ab0
AdjustCityEraTagUnitProductionEffect::EraTagData::~EraTagData() = default;

} // namespace GameCore::AI
