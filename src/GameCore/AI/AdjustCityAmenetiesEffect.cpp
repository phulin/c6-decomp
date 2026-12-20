#include "GameCore/AI/AdjustCityAmenetiesEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Simulation/CityEffectAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::AICities {

bool AddDistrictAmenity(GameCore::AI::GameModifierAnalysis& analysis) {
    using namespace GameCore;
    const auto* map = Context::Globals::GetMap();
    if (!map || !analysis.DistrictInstance) return false;
    const auto& district = *analysis.DistrictInstance;
    if (!district.GetPlot(map->grid)) return false;
    const auto owner = district.GetOwner(map->build.yields);
    if (owner == -1) return false;
    const auto* player = analysis.Player ? analysis.Player : map->game.GetPlayer(owner);
    const auto* city = GameCore::City::CManager::GetCity(PlayerTypes{owner}, district.GetCityID(), map->build);
    if (!player || !city) return false;
    // Both callbacks value one amenity regardless of the stored amount.
    const auto value = AI::ValueManager::AmenityValue(*player, *city, 1, FixedPoint{analysis.DiscountRate},
                                                      analysis.StartTurn, analysis.TimeHorizon);
    if (value.raw == invalid_value) return false;
    YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

} // namespace Simulation::AICities

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf900
GameEffectAnalysis::AnalysisData* AdjustCityAmenetiesEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &CityAmenetiesData::m_amount);
}

// Linux XP2 RVA 0x20bf9f0
bool AdjustCityAmenetiesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData && Simulation::AICities::AddDistrictAmenity(analysis);
}

// Linux XP2 RVA 0x20ddb40
AdjustCityAmenetiesEffect::CityAmenetiesData::CityAmenetiesData() = default;

// Linux XP2 RVA 0x20e0e30
AdjustCityAmenetiesEffect::CityAmenetiesData::~CityAmenetiesData() = default;

} // namespace GameCore::AI
