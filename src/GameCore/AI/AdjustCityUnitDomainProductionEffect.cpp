#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/AdjustCityUnitDomainProductionEffect.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/CityUnitProductionAnalysis.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf690
GameEffectAnalysis::AnalysisData* AdjustCityUnitDomainProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto domain = processor.GetStringValue("UnitDomain", "NO_DOMAIN");
    if (!amount) return nullptr;
    auto data = std::make_unique<CityUnitsDomainData>();
    data->m_amount = amount;
    data->m_domain = DomainTypes{Simulation::NameToDomainType(Utilities::MakeHash(domain.c_str()))};
    return data.release();
}

// Linux XP2 RVA 0x20bf7e0
bool AdjustCityUnitDomainProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityUnitsDomainData*>(baseData);
    if (!data || !analysis.City) return false;
    const auto& city = *analysis.City;
    if (!analysis.Player && analysis.DistrictInstance && city.queue.effects.districts) {
        // XP2 performs the lookup but still normalizes with analysis.Player.
        const auto& districts = *city.queue.effects.districts;
        if (const auto* owner = districts.Roster().owner.get(); owner && owner->game)
            (void)owner->game->GetPlayer(analysis.DistrictInstance->GetOwner(districts.Yields()));
    }
    if (data->m_domain == DomainTypes{-1}) return true;
    return Simulation::YieldAnalysis::AddUnitProduction(analysis, FixedPoint{data->m_amount});
}

// Linux XP2 RVA 0x20ddb20
AdjustCityUnitDomainProductionEffect::CityUnitsDomainData::CityUnitsDomainData() = default;

// Linux XP2 RVA 0x20e0e10
AdjustCityUnitDomainProductionEffect::CityUnitsDomainData::~CityUnitsDomainData() = default;

} // namespace GameCore::AI
