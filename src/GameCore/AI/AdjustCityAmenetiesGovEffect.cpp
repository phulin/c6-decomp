#include "GameCore/AI/AdjustCityAmenetiesGovEffect.hpp"

#include "Simulation/CityEffectAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bfab0
GameEffectAnalysis::AnalysisData* AdjustCityAmenetiesGovEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &CityAmenetiesData::m_amount);
}

// Linux XP2 RVA 0x20bfba0
bool AdjustCityAmenetiesGovEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData && Simulation::AICities::AddDistrictAmenity(analysis);
}

// Linux XP2 RVA 0x20ddb60
AdjustCityAmenetiesGovEffect::CityAmenetiesData::CityAmenetiesData() = default;

// Linux XP2 RVA 0x20e0e50
AdjustCityAmenetiesGovEffect::CityAmenetiesData::~CityAmenetiesData() = default;

} // namespace GameCore::AI
