#include "View.hpp"

#include <algorithm>

#include "FixedPointT.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace Play {
namespace {

using namespace GameCore;
using GameCore::Types::GetName;

const char* Role(const Unit::Instance& unit) {
    const auto& type = *unit.GetDefinition();
    if (type.IsFoundCity()) return "settler";
    if (type.IsMakeTradeRoute()) return "trader";
    return unit.GetBuildCharges() > 0 ? "builder" : "";
}

} // namespace

Policies::Observation Observe(const Player::Instance& player) {
    Policies::Observation seen;
    seen.turn = Context::Globals::GetGame()->GetCurrentGameTurn();

    const auto& techs = player.GetTechs();
    const int tech_count = static_cast<int>(Definitions::GetTechnologyDefinitions().GetCount());
    for (int i = 0; i < tech_count; ++i)
        if (techs.HasTech(TechTypes(i))) seen.known_technologies.insert(GetName(TechTypes(i)));

    const int building_count = static_cast<int>(Definitions::GetBuildingDefinitions().GetCount());
    seen.cities.emplace();
    int amenities = 0;
    for (const auto& city : player.GetCities()) {
        const auto& growth = city.GetGrowth();
        Policies::City view;
        view.id = city.GetID();
        view.x = city.GetX();
        view.y = city.GetY();
        view.population = city.GetPopulation();
        view.housing = growth.GetHousing();
        view.amenities = growth.GetAmenities();
        view.production = city.GetYield(YieldTypes::OLD_YIELD_PRODUCTION).AsFloat();
        view.science = city.GetYield(YieldTypes::OLD_YIELD_SCIENCE).AsFloat();
        view.under_siege = city.GetDistrict().IsBesieged();
        for (int i = 0; i < building_count; ++i)
            if (city.GetBuildings().HasBuilding(BuildingTypes(i))) view.buildings.insert(GetName(BuildingTypes(i)));
        amenities += growth.GetAmenities();
        seen.cities->push_back(view);
    }

    seen.units.emplace();
    for (const auto& unit : player.GetUnits()) {
        Policies::Unit view;
        view.id = unit.GetID();
        view.type = GetName(unit.GetType());
        view.role = Role(unit);
        view.health = unit.GetMaxDamage() - unit.GetDamage();
        view.max_health = unit.GetMaxDamage();
        view.alive = !unit.IsDead() && !unit.IsDelayedDeath();
        view.is_on_map = unit.GetLocation().IsValid();
        seen.units->push_back(view);
    }

    auto& own = seen.player;
    own.city_count = static_cast<double>(seen.cities->size());
    own.treasury = player.GetTreasury().GetGoldBalance().AsFloat();
    own.gold_per_turn = player.GetTreasury().GetGoldYield().AsFloat() - player.GetTreasury().GetTotalMaintenance().AsFloat();
    own.faith = player.GetReligion().GetFaithBalance().AsFloat();
    own.favor = player.GetFavor();
    own.amenities = amenities;
    own.trade_routes_available =
        std::max(0, player.GetTrade().GetOutgoingRouteCapacity() - Trade::Manager::Get().CountOutgoingRoutes(player.GetID()));
    for (const auto* other : Context::Globals::GetPlayerManager().GetAlive())
        if ((other->IsMajor() || other->IsMinor()) && other->GetID() != player.GetID() &&
            player.GetDiplomacy().HasMet(other->GetID()) && player.GetDiplomacy().IsAtWarWith(other->GetID()))
            own.at_war = true;
    const int project_count = static_cast<int>(Definitions::GetProjectDefinitions().GetCount());
    for (int i = 0; i < project_count; ++i)
        if (std::string(GetName(ProjectTypes(i))) == "PROJECT_LAUNCH_EXOPLANET_EXPEDITION")
            own.exoplanet_launched = player.GetStats().GetNumProjectsAdvanced(ProjectTypes(i)) > 0;
    return seen;
}

} // namespace Play
