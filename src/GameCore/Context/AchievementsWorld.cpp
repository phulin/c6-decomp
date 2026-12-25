#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "MSVC2012.inl"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include <cstring>
#include <functional>

namespace Platform {
int strcmp(const char*, const char*);
}

// Achievements for the map, improvements, disasters and the start of a turn.
namespace GameCore::Context {

// Linux XP2 RVA 0x28f0f40
void Achievements::OnPlotAcquiredFromCultureBomb(PlayerTypes eAcquiringPlayer, const PlotCoord&,
                                                 const PlotCoord& kStealerLocation, BuildingTypes eRemovedWonder,
                                                 ImprovementTypes eStolenImprovement, PlayerTypes) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = Globals::GetPlayer(eAcquiringPlayer).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (!civilization) return;
    if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_POLAND") == 0 &&
        eRemovedWonder != BuildingTypes::NO_BUILDING) {
        UnlockAchievement(eAcquiringPlayer, "DLC2_ACHIEVEMENT_02");
    }
    if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_AUSTRALIA") == 0 &&
        eStolenImprovement != ImprovementTypes::NO_IMPROVEMENT) {
        const auto millHash = Utilities::MakeHash("IMPROVEMENT_LUMBER_MILL");
        const auto* mill = Definitions::GetImprovementDefinitions().Find(millHash);
        if (!mill) return;
        const auto* plot = Globals::GetMap()->GetPlot(kStealerLocation);
        const auto sheepHash = Utilities::MakeHash("RESOURCE_SHEEP");
        const auto* sheep = Definitions::GetResourceDefinitions().Find(sheepHash);
        if (plot && sheep && plot->GetResourceType() == static_cast<ResourceTypes>(sheep->GetCollectionIndex()) &&
            static_cast<ImprovementTypes>(mill->GetCollectionIndex()) == eStolenImprovement) {
            UnlockAchievement(eAcquiringPlayer, "DLC3_ACHIEVEMENT_02");
        }
    }
}

// Linux XP2 RVA 0x28f8270
bool Achievements::HasWorldWonderAndImprovementInProximity(const Map::Plot::Instance* pPlot, const int iProximityRadius,
                                                           PlayerTypes player, const char* worldWonderName,
                                                           const char* improvementName) const {
    if (pPlot && iProximityRadius > 0 && player != PlayerTypes::NO_PLAYER && worldWonderName && improvementName) {
        const auto wonderHash = Utilities::MakeHash(worldWonderName);
        const auto improvementHash = Utilities::MakeHash(improvementName);
        const auto* wonder = Definitions::GetBuildingDefinitions().Find(wonderHash);
        const auto* improvement = Definitions::GetImprovementDefinitions().Find(improvementHash);
        const auto* map = Globals::GetMap();
        if (wonder && improvement && map) {
            const auto wonderType = static_cast<BuildingTypes>(wonder->GetCollectionIndex());
            const auto improvementType = static_cast<ImprovementTypes>(improvement->GetCollectionIndex());
            bool hasWonder = false;
            bool hasImprovement = false;
            map->IterateNeighbors(pPlot, iProximityRadius,
                [&hasWonder, &hasImprovement, wonderType, improvementType, player](const Map::Plot::Instance* plot) {
                    if (!plot || plot->GetOwner() != player) return;
                    if (plot->GetImprovementType() == improvementType) hasImprovement = true;
                    if (plot->GetCityAttributes().GetWonderType() == wonderType && plot->GetCityAttributes().IsWonderComplete()) {
                        hasWonder = true;
                    }
                });
            return hasWonder && hasImprovement;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28f8410
bool Achievements::HasNaturalWonderAndImprovementInProximity(const Map::Plot::Instance* pPlot, const int iProximityRadius,
                                                             PlayerTypes player, const char* naturalWonderName,
                                                             const char* improvementName) const {
    if (pPlot && iProximityRadius > 0 && player != PlayerTypes::NO_PLAYER && naturalWonderName && improvementName) {
        const auto wonderHash = Utilities::MakeHash(naturalWonderName);
        const auto improvementHash = Utilities::MakeHash(improvementName);
        const auto* wonder = Definitions::GetFeatureDefinitions().Find(wonderHash);
        const auto* improvement = Definitions::GetImprovementDefinitions().Find(improvementHash);
        const auto* map = Globals::GetMap();
        if (wonder && improvement && map) {
            const auto wonderType = static_cast<FeatureTypes>(wonder->GetCollectionIndex());
            const auto improvementType = static_cast<ImprovementTypes>(improvement->GetCollectionIndex());
            bool hasWonder = false;
            bool hasImprovement = false;
            map->IterateNeighbors(pPlot, iProximityRadius,
                [&hasWonder, &hasImprovement, wonderType, improvementType, player](const Map::Plot::Instance* plot) {
                    if (!plot) return;
                    if (plot->GetOwner() == player && plot->GetImprovementType() == improvementType) hasImprovement = true;
                    if (plot->GetFeatureType() == wonderType) hasWonder = true;
                });
            return hasWonder && hasImprovement;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28f9240
void Achievements::OnImprovementConstructed(Map::Plot::Instance* pPlot, const ImprovementInitializationParameters& kParams) {
    const auto type = kParams.m_eType;
    if (!CanUnlockAchievements() || pPlot->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto civilizationType = Globals::GetPlayer(pPlot->GetOwner()).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    const char* ruleset = m_Context->GetConfiguration().GetRuleSet();
    if (ruleset && Platform::strcmp(ruleset, "RULESET_EXPANSION_2") == 0) {
        const auto& player = Globals::GetPlayer(pPlot->GetOwner());
        const auto* map = Globals::GetMap();
        const auto& cityPlots = map->GetCityPlots();
        const auto* terrace = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_TERRACE_FARM"));
        if (terrace && type == static_cast<ImprovementTypes>(terrace->GetCollectionIndex())) {
            const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
                static_cast<uint>(pPlot->GetOwner()));
            const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
            if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_PACHACUTI") == 0) {
                const auto* world = Globals::GetMap();
                const auto* aqueduct = Definitions::GetDistrictDefinitions().Find(Utilities::MakeHash("DISTRICT_AQUEDUCT"));
                int aqueducts = 0;
                int mountains = 0;
                for (int direction = 0; direction < 6; ++direction) {
                    const auto* adjacent = world->GetAdjacentPlot(pPlot->GetLocation(),
                                                                  static_cast<DirectionTypes>(direction));
                    if (!adjacent) continue;
                    if (aqueduct && adjacent->GetDistrictType() == static_cast<DistrictTypes>(aqueduct->GetCollectionIndex())) {
                        ++aqueducts;
                    }
                    if (adjacent->GetTerrainType() == static_cast<TerrainTypes>(2) ||
                        adjacent->GetTerrainType() == static_cast<TerrainTypes>(5) ||
                        adjacent->GetTerrainType() == static_cast<TerrainTypes>(8) ||
                        adjacent->GetTerrainType() == static_cast<TerrainTypes>(11) ||
                        adjacent->GetTerrainType() == static_cast<TerrainTypes>(14)) {
                        ++mountains;
                    }
                }
                if (mountains == 4 && aqueducts == 2) UnlockAchievement(pPlot->GetOwner(), "VSV_ACHIEVEMENT_24");
            }
        }
        const auto* geothermal = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_GEOTHERMAL_PLANT"));
        const auto* solar = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_SOLAR_FARM"));
        const auto* wind = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_WIND_FARM"));
        const auto* dam = Definitions::GetBuildingDefinitions().Find(Utilities::MakeHash("BUILDING_HYDROELECTRIC_DAM"));
        for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
            Map::CityPlotArray plots;
            cityPlots.GetPurchasedPlots(city->GetComponentID(), plots);
            bool hasGeothermal = false;
            bool hasSolar = false;
            bool hasWind = false;
            const bool hasDam = dam && city->GetBuildings().HasBuilding(static_cast<BuildingTypes>(dam->GetCollectionIndex()));
            for (const auto index : plots) {
                const auto* plot = map->GetPlot(index);
                const auto improvement = plot->GetImprovementType();
                if (geothermal && improvement == static_cast<ImprovementTypes>(geothermal->GetCollectionIndex())) {
                    hasGeothermal = true;
                } else if (solar && improvement == static_cast<ImprovementTypes>(solar->GetCollectionIndex())) {
                    hasSolar = true;
                } else if (wind && improvement == static_cast<ImprovementTypes>(wind->GetCollectionIndex())) {
                    hasWind = true;
                }
                if (hasDam && hasSolar && hasWind && hasGeothermal) {
                    UnlockAchievement(plot->GetOwner(), "VSV_ACHIEVEMENT_31");
                }
            }
        }
    }
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0) {
        const auto sphinxHash = Utilities::MakeHash("IMPROVEMENT_SPHINX");
        const auto* sphinx = Definitions::GetImprovementDefinitions().Find(sphinxHash);
        if (sphinx && static_cast<ImprovementTypes>(sphinx->GetCollectionIndex()) == type) {
            const auto floodplainsHash = Utilities::MakeHash("FEATURE_FLOODPLAINS");
            const auto* floodplains = Definitions::GetFeatureDefinitions().Find(floodplainsHash);
            if (floodplains) {
                const auto floodplainsType = static_cast<FeatureTypes>(floodplains->GetCollectionIndex());
                if (floodplainsType == pPlot->GetFeatureType()) {
                    bool nearPyramids = false;
                    const auto pyramidsHash = Utilities::MakeHash("BUILDING_PYRAMIDS");
                    const auto* pyramids = Definitions::GetBuildingDefinitions().Find(pyramidsHash);
                    if (pyramids) {
                        const auto pyramidsType = static_cast<BuildingTypes>(pyramids->GetCollectionIndex());
                        Globals::GetMap()->IterateNeighbors(pPlot, 1,
                            [&nearPyramids, floodplainsType, pyramidsType](const Map::Plot::Instance* plot) {
                                if (!plot) return;
                                nearPyramids |= plot->GetFeatureType() == floodplainsType &&
                                                plot->GetCityAttributes().GetWonderType() == pyramidsType &&
                                                plot->GetCityAttributes().IsWonderComplete() &&
                                                !plot->GetCityAttributes().IsDistrictPillaged();
                            });
                        if (nearPyramids) UnlockAchievement(pPlot->GetOwner(), "NEW_ACHIEVEMENT_3_8");
                    }
                }
            }
        }
    }
    const auto headHash = Utilities::MakeHash("IMPROVEMENT_COLOSSAL_HEAD");
    const auto* head = Definitions::GetImprovementDefinitions().Find(headHash);
    if (head && static_cast<ImprovementTypes>(head->GetCollectionIndex()) == type) {
        bool nearTemple = false;
        const auto templeHash = Utilities::MakeHash("BUILDING_TEMPLE");
        const auto* temple = Definitions::GetBuildingDefinitions().Find(templeHash);
        if (temple) {
            const auto templeType = static_cast<BuildingTypes>(temple->GetCollectionIndex());
            Globals::GetMap()->IterateNeighbors(pPlot, 1, [&nearTemple, templeType](const Map::Plot::Instance* plot) {
                if (!plot) return;
                ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> buildings;
                const auto* city = City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
                if (!city) return;
                city->GetBuildings().GetBuildingsAtLocation(plot->GetIndex(), buildings);
                for (const auto building : buildings) {
                    const auto* definition = Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
                    if (definition && Rules::Buildings::Get().AreSameOrReplacement(
                                          static_cast<BuildingTypes>(definition->GetCollectionIndex()), templeType)) {
                        nearTemple = true;
                    }
                }
            });
            if (nearTemple) UnlockAchievement(pPlot->GetOwner(), "NEW_ACHIEVEMENT_3_1");
        }
    }
    const auto alcazarHash = Utilities::MakeHash("IMPROVEMENT_ALCAZAR");
    const auto* alcazar = Definitions::GetImprovementDefinitions().Find(alcazarHash);
    if (alcazar && static_cast<ImprovementTypes>(alcazar->GetCollectionIndex()) == type &&
        HasWorldWonderAndImprovementInProximity(pPlot, 2, pPlot->GetOwner(), "BUILDING_ALHAMBRA", "IMPROVEMENT_ALCAZAR")) {
        UnlockAchievement(pPlot->GetOwner(), "DLC1_ACHIEVEMENT_01");
    }
    const auto monasteryHash = Utilities::MakeHash("IMPROVEMENT_MONASTERY");
    const auto* monastery = Definitions::GetImprovementDefinitions().Find(monasteryHash);
    if (monastery && static_cast<ImprovementTypes>(monastery->GetCollectionIndex()) == type &&
        HasNaturalWonderAndImprovementInProximity(pPlot, 2, pPlot->GetOwner(), "FEATURE_GIANTS_CAUSEWAY",
                                                  "IMPROVEMENT_MONASTERY")) {
        UnlockAchievement(pPlot->GetOwner(), "DLC1_ACHIEVEMENT_02");
    }
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_FRANCE") == 0) {
        const auto chateauHash = Utilities::MakeHash("IMPROVEMENT_CHATEAU");
        const auto* chateau = Definitions::GetImprovementDefinitions().Find(chateauHash);
        if (chateau) {
            const auto chateauType = static_cast<ImprovementTypes>(chateau->GetCollectionIndex());
            const auto* city = City::CManager::GetCity(pPlot->GetCityAttributes().GetOwningCity());
            const int plotCount = City::CityHexspace::GetNumPlots();
            int chateaux = 0;
            for (int i = 0; i < plotCount; ++i) {
                const auto* plot = City::CityHexspace::GetPlotFromCityIndex(city, i);
                if (!plot) continue;
                const auto* worker = Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
                if (worker && worker->GetID() == city->GetID() && plot->GetImprovementType() == chateauType &&
                    !plot->IsImprovementPillaged()) {
                    ++chateaux;
                }
            }
            if (chateaux >= 5) {
                const auto wineHash = Utilities::MakeHash("RESOURCE_WINE");
                const auto* wine = Definitions::GetResourceDefinitions().Find(wineHash);
                if (wine) {
                    const auto wineType = static_cast<ResourceTypes>(wine->GetCollectionIndex());
                    if (city->GetResources().CountLocalResourceTypes(wineType, true) != 0) {
                        UnlockAchievement(pPlot->GetOwner(), "NEW_ACHIEVEMENT_3_11");
                    }
                }
            }
        }
    }
    if (IsRuleset("RULESET_SCENARIO_AUSTRALIA")) {
        const auto wellHash = Utilities::MakeHash("IMPROVEMENT_OIL_WELL");
        const auto* well = Definitions::GetImprovementDefinitions().Find(wellHash);
        if (well && static_cast<ImprovementTypes>(well->GetCollectionIndex()) == type &&
            Globals::GetGame()->GetCurrentGameTurn() == 60) {
            UnlockAchievement(pPlot->GetOwner(), "DLC3_ACHIEVEMENT_09");
        }
    }
    const auto& owner = Globals::GetPlayer(pPlot->GetOwner());
    if (owner.GetStats().GetNumImprovedTiles() >= 6) UnlockAchievement(pPlot->GetOwner(), "NEW_ACHIEVEMENT_4_14");
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SCOTLAND") == 0) {
        const auto golfHash = Utilities::MakeHash("IMPROVEMENT_GOLF_COURSE");
        const auto* golf = Definitions::GetImprovementDefinitions().Find(golfHash);
        if (golf && static_cast<ImprovementTypes>(golf->GetCollectionIndex()) == type &&
            owner.GetStats().IsWonderLostPlot(pPlot->GetIndex())) {
            UnlockAchievement(pPlot->GetOwner(), "RAF_ACHIEVEMENT_14");
        }
    }
    if (!IsRegularGame()) return;
    const auto fisheryHash = Utilities::MakeHash("IMPROVEMENT_FISHERY");
    const auto* fishery = Definitions::GetImprovementDefinitions().Find(fisheryHash);
    if (!fishery) return;
    if (static_cast<ImprovementTypes>(fishery->GetCollectionIndex()) == type) {
        const auto reefHash = Utilities::MakeHash("FEATURE_BARRIER_REEF");
        const auto* reef = Definitions::GetFeatureDefinitions().Find(reefHash);
        const auto* map = Globals::GetMap();
        if (reef && map) {
            const auto reefType = static_cast<FeatureTypes>(reef->GetCollectionIndex());
            bool nearReef = false;
            map->IterateNeighbors(pPlot, 1, [&nearReef, reefType](const Map::Plot::Instance* plot) {
                if (plot && plot->GetFeatureType() == reefType) nearReef = true;
            });
            if (nearReef) UnlockAchievement(pPlot->GetOwner(), "RAF_ACHIEVEMENT_27");
        }
    }
    if (!Game::Economic::Manager::Get().IsAllowedToUse(pPlot->GetOwner())) return;
    const auto& economy = Game::Economic::Manager::Get();
    const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
    const auto* mapSize = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
    if (!mapSize) return;
    const auto player = pPlot->GetOwner();
    if (Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_STANDARD") == 0 ||
        Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_LARGE") == 0 ||
        Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_HUGE") == 0) {
        uint monopolies = 0;
        for (const auto& resource : Definitions::GetResourceDefinitions()) {
            const auto resourceType = static_cast<ResourceTypes>(resource->GetCollectionIndex());
            const int total = economy.GetNumResourceType(resourceType);
            const int controlled = economy.GetNumControlledResources(player, resourceType);
            if (controlled > 0 && total == controlled) UnlockAchievement(player, "STK5_ACHIEVEMENT_03");
            monopolies += economy.HasResourceMonopolyOf(player, resourceType);
        }
        if (monopolies >= 5) UnlockAchievement(player, "STK5_ACHIEVEMENT_05");
    }
}

// Linux XP2 RVA 0x28fba50
void Achievements::OnGameTurnStarted(uint) {
    if (!CanUnlockAchievements()) return;
    for (Player::Instance* const& major : Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const auto civilizationType = Globals::GetPlayer(major->GetID()).GetCivilizationType();
        City::CityHexspace::GetNumPlots();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        const auto& player = Globals::GetPlayer(major->GetID());
        if (player.IsHuman()) {
            const auto* map = Globals::GetMap();
            const auto& cityPlots = map->GetCityPlots();
            const auto canalHash = Utilities::MakeHash("DISTRICT_CANAL");
            const auto* canal = Definitions::GetDistrictDefinitions().Find(canalHash);
            const auto* dam = Definitions::GetDistrictDefinitions().Find(Utilities::MakeHash("DISTRICT_DAM"));
            const auto* aqueduct = Definitions::GetDistrictDefinitions().Find(Utilities::MakeHash("DISTRICT_AQUEDUCT"));
            const auto* bridge = Definitions::GetBuildingDefinitions().Find(Utilities::MakeHash("BUILDING_GOLDEN_GATE_BRIDGE"));
            const auto* tunnel = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_MOUNTAIN_TUNNEL"));
            const auto railroad = static_cast<RouteTypes>(Definitions::GetRouteDefinitions().FindIndex("ROUTE_RAILROAD"));
            for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
                Map::CityPlotArray plots;
                cityPlots.GetPurchasedPlots(city->GetComponentID(), plots);
                const bool hasBridge = bridge && city->GetBuildings().HasBuilding(
                                                     static_cast<BuildingTypes>(bridge->GetCollectionIndex()));
                const bool hasCanal = canal && city->GetDistricts().HasDistrict(
                                                   static_cast<DistrictTypes>(canal->GetCollectionIndex()), true, false);
                const bool hasAqueduct = aqueduct && city->GetDistricts().HasDistrict(
                    static_cast<DistrictTypes>(aqueduct->GetCollectionIndex()), true, false);
                const bool hasDam = dam && city->GetDistricts().HasDistrict(
                                               static_cast<DistrictTypes>(dam->GetCollectionIndex()), true, false);
                bool hasTunnel = false;
                bool hasRailroad = false;
                for (const auto index : plots) {
                    const auto* plot = map->GetPlot(index);
                    if (tunnel && plot->GetImprovementType() == static_cast<ImprovementTypes>(tunnel->GetCollectionIndex())) {
                        hasTunnel = true;
                    }
                    if (plot->GetRouteType() == railroad) hasRailroad = true;
                    if (hasTunnel && hasRailroad && hasCanal && hasDam && hasAqueduct && hasBridge) {
                        UnlockAchievement(plot->GetOwner(), "VSV_ACHIEVEMENT_13");
                    }
                }
                const auto* zombie = Definitions::GetUnitDefinitions().Find("UNIT_MODE_ZOMBIE");
                if (zombie) {
                    uint zombies = 0;
                    for (auto unit = player.GetUnits().Begin(); unit != player.GetUnits().End(); ++unit) {
                        if (static_cast<UnitTypes>(zombie->GetCollectionIndex()) == unit->GetType()) ++zombies;
                    }
                    if (zombies >= 20) UnlockAchievement(player.GetID(), "STK6_ACHIEVEMENT_03");
                }
            }
        }
        if (civilization && Platform::strcmp("CIVILIZATION_SWEDEN", civilization->GetCivilizationType()) == 0) {
            const auto* map = Globals::GetMap();
            const auto& cityPlots = map->GetCityPlots();
            const auto* museum = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_OPEN_AIR_MUSEUM"));
            if (museum) {
                static const int Terrains[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
                const auto museumType = static_cast<ImprovementTypes>(museum->GetCollectionIndex());
                int seen[5] = {};
                int distinct = 0;
                const Map::Plot::Instance* cityPlot = nullptr;
                for (auto city = major->GetCities().Begin(); city != major->GetCities().End(); ++city) {
                    Map::CityPlotArray plots;
                    cityPlots.GetPurchasedPlots(city->GetComponentID(), plots);
                    for (const auto index : plots) {
                        if (map->GetPlot(index)->GetImprovementType() != museumType) continue;
                        cityPlot = map->GetPlot(city->GetLocation());
                        if (cityPlot) {
                            for (uint i = 0; i < 15; ++i) {
                                if (static_cast<int>(cityPlot->GetTerrainType()) == Terrains[i] && seen[i / 3] == 0) {
                                    seen[i / 3] = 1;
                                    ++distinct;
                                    break;
                                }
                            }
                        }
                        break;
                    }
                }
                if (distinct >= 5) {
                    UnlockAchievement(cityPlot->GetOwner(), "VSV_ACHIEVEMENT_29");
                    break;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28fc280
void Achievements::OnPlotPreSubmergedStateChanged(const PlotCoord plot, const bool bIsSubmerging) {
    if (!bIsSubmerging) return;
    const auto* submerged = Globals::GetMap()->GetPlot(plot);
    const auto* stonehenge = Definitions::GetBuildingDefinitions().Find(Utilities::MakeHash("BUILDING_STONEHENGE"));
    if (!City::CManager::GetAttributes(submerged).GetOwningCity().IsValid()) return;
    const auto* city = City::CManager::GetCity(City::CManager::GetAttributes(submerged).GetOwningCity());
    if (city && stonehenge &&
        city->GetBuildings().HasBuilding(static_cast<BuildingTypes>(stonehenge->GetCollectionIndex())) &&
        city->GetBuildings().GetBuildingLocation(static_cast<BuildingTypes>(stonehenge->GetCollectionIndex())) ==
            submerged->GetIndex()) {
        UnlockAchievement(city->GetOwner(), "VSV_ACHIEVEMENT_18");
    }
}

// Linux XP2 RVA 0x28fc620
void Achievements::OnPlayerTurnInitializationComplete(Player::Instance* pPlayer) {
    if (!CanUnlockAchievements()) return;
    for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
        const auto* happiness = Definitions::GetHappinessDefinitions().Find(static_cast<uint>(city->GetGrowth().GetHappiness()));
        if (happiness && Platform::strcmp(happiness->GetHappinessType(), "HAPPINESS_ECSTATIC") == 0) {
            UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_4_16");
            break;
        }
    }
    const auto& emergencies = Emergency::Manager::Get();
    const auto* literature = Definitions::GetEmergencyAllianceDefinitions().Find(Utilities::MakeHash("EMERGENCY_NOBEL_PRIZE_LITERATURE"));
    const auto* peace = Definitions::GetEmergencyAllianceDefinitions().Find(Utilities::MakeHash("EMERGENCY_NOBEL_PRIZE_PEACE"));
    const auto* physics = Definitions::GetEmergencyAllianceDefinitions().Find(Utilities::MakeHash("EMERGENCY_NOBEL_PRIZE_PHYSICS"));
    const auto player = pPlayer->GetID();
    if (literature &&
        emergencies.GetPlayersCompletedEmergencies(player, static_cast<EmergencyTypes>(literature->GetCollectionIndex()))
                .size() != 0) {
        for (const auto& emergency : emergencies.GetPlayersCompletedEmergencies(
                 player, static_cast<EmergencyTypes>(literature->GetCollectionIndex()))) {
            if (emergency->IsGoalCompleted() && emergency->IsPlayerInFirstPlace(player)) {
                m_aiNobelBits[static_cast<int>(player)] |= 1;
            }
        }
    }
    if (peace &&
        emergencies.GetPlayersCompletedEmergencies(player, static_cast<EmergencyTypes>(peace->GetCollectionIndex()))
                .size() != 0) {
        for (const auto& emergency : emergencies.GetPlayersCompletedEmergencies(
                 player, static_cast<EmergencyTypes>(peace->GetCollectionIndex()))) {
            if (emergency->IsGoalCompleted() && emergency->IsPlayerInFirstPlace(player)) {
                m_aiNobelBits[static_cast<int>(player)] |= 2;
            }
        }
    }
    if (physics &&
        emergencies.GetPlayersCompletedEmergencies(player, static_cast<EmergencyTypes>(physics->GetCollectionIndex()))
                .size() != 0) {
        for (const auto& emergency : emergencies.GetPlayersCompletedEmergencies(
                 player, static_cast<EmergencyTypes>(physics->GetCollectionIndex()))) {
            if (emergency->IsGoalCompleted() && emergency->IsPlayerInFirstPlace(player)) {
                m_aiNobelBits[static_cast<int>(player)] |= 4;
            }
        }
    }
    if (m_aiNobelBits[static_cast<int>(player)] == 7) UnlockAchievement(player, "VSV_ACHIEVEMENT_20");

    const auto civilizationType = pPlayer->GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization) {
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_CHINA") == 0) {
            const auto* map = Globals::GetMap();
            const auto& units = map->GetUnits();
            int tigers = 0;
            for (int i = 0; i < map->GetPlotCount(); ++i) {
                const auto* plot = Globals::GetMap()->GetPlot(i);
                if (!plot || plot->GetOwner() != pPlayer->GetID()) continue;
                const auto improvement = plot->GetImprovementType();
                if (improvement == ImprovementTypes::NO_IMPROVEMENT ||
                    std::strcmp(Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement))->GetTypeName(),
                                "IMPROVEMENT_GREAT_WALL") != 0) {
                    continue;
                }
                const auto& ids = units.GetUnits(plot->GetLocation(), 0u);
                for (auto id = ids.begin(); id != ids.end(); ++id) {
                    if (!id->IsValid()) continue;
                    const auto* unit = pPlayer->GetUnits().Find(id->GetID());
                    if (unit && unit->GetOwner() == pPlayer->GetID() &&
                        std::strcmp(Definitions::GetUnitDefinitions().At(static_cast<uint>(unit->GetType()))->GetTypeName(),
                                    "UNIT_CHINESE_CROUCHING_TIGER") == 0) {
                        if (++tigers >= 5) {
                            UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_7");
                            break;
                        }
                    }
                }
            }
        }
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_INDIA") == 0) {
            const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
            const auto* mapSize = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
            if (mapSize && Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_HUGE") == 0 &&
                pPlayer->GetReligion().GetFaithFromPeacefulReligionFounders() >= 35) {
                UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_14");
            }
        }
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ENGLAND") == 0) {
            const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
            const auto* mapSize = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
            if (mapSize && Platform::strcmp(mapSize->GetMapSizeType(), "MAPSIZE_HUGE") == 0) {
                bool everyContinent = true;
                for (const auto& continent : Globals::GetMap()->GetContinents()) {
                    bool hasCity = false;
                    for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
                        if (city->GetPlot()->GetContinentType() == continent.GetContinentType()) {
                            hasCity = true;
                            break;
                        }
                    }
                    if (!hasCity) {
                        everyContinent = false;
                        break;
                    }
                }
                if (everyContinent) UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_10");
            }
        }
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_RUSSIA") == 0) {
            const auto* capital = pPlayer->GetCities().GetCapitalCity();
            if (capital) {
                const auto* capitalPlot = capital->GetPlot();
                const auto* map = Globals::GetMap();
                for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
                    if (map->GetPlotDistance(capitalPlot->GetLocation(), PlotCoord(city->GetLocation())) >= 60 &&
                        Trade::Manager::Get().BestPathConnectingValue(capital->GetComponentID(),
                                                                       city->GetComponentID()) > 0) {
                        UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_19");
                    }
                }
            }
        }
    }
    const auto silverHash = Utilities::MakeHash("RESOURCE_SILVER");
    const auto* silver = Definitions::GetResourceDefinitions().Find(silverHash);
    if (silver) {
        const auto silverType = static_cast<ResourceTypes>(silver->GetCollectionIndex());
        if (pPlayer->GetResources().GetResourceAmount(silverType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) >= 6) {
            UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_4_22");
        }
    }
    const auto jebelBarkalHash = Utilities::MakeHash("BUILDING_JEBEL_BARKAL");
    const auto* jebelBarkal = Definitions::GetBuildingDefinitions().Find(jebelBarkalHash);
    if (jebelBarkal) {
        const auto jebelBarkalType = static_cast<BuildingTypes>(jebelBarkal->GetCollectionIndex());
        int location = -1;
        for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
            if (city->GetBuildings().HasBuilding(jebelBarkalType)) {
                location = city->GetBuildings().GetBuildingLocation(jebelBarkalType);
                break;
            }
        }
        if (location >= 0) {
            uint nearby = 0;
            for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
                if (Globals::GetMap()->GetPlotDistance(location, city->GetPlot()->GetIndex()) <= 6) ++nearby;
            }
            if (nearby >= 7) UnlockAchievement(pPlayer->GetID(), "DLC5_ACHIEVEMENT_05");
        }
    }
    if (IsRegularGame()) {
        for (auto city = pPlayer->GetCities().Begin(); city != pPlayer->GetCities().End(); ++city) {
            const auto& buildings = Definitions::GetBuildingDefinitions();
            const auto& districts = Definitions::GetDistrictDefinitions();
            const auto amberHash = Utilities::MakeHash("RESOURCE_AMBER");
            const auto* amber = Definitions::GetResourceDefinitions().Find(amberHash);
            if (amber) {
                const auto amberType = static_cast<ResourceTypes>(amber->GetCollectionIndex());
                if (city->GetResources().CountLocalResourceTypes(amberType, true) != 0) {
                    const auto zooHash = Utilities::MakeHash("BUILDING_ZOO");
                    const auto* zoo = buildings.Find(zooHash);
                    if (zoo) {
                        const auto zooType = static_cast<BuildingTypes>(zoo->GetCollectionIndex());
                        if (city->GetBuildings().HasBuilding(zooType)) {
                            const auto museumHash = Utilities::MakeHash("BUILDING_MUSEUM_ARTIFACT");
                            const auto* museum = buildings.Find(museumHash);
                            if (museum) {
                                const auto museumType = static_cast<BuildingTypes>(museum->GetCollectionIndex());
                                if (city->GetBuildings().HasBuilding(museumType)) {
                                    UnlockAchievement(pPlayer->GetID(), "RAF_ACHIEVEMENT_37");
                                }
                            }
                        }
                    }
                }
            }
            const auto governmentHash = Utilities::MakeHash("DISTRICT_GOVERNMENT");
            const auto* government = districts.Find(governmentHash);
            if (government) {
                const auto governmentType = static_cast<DistrictTypes>(government->GetCollectionIndex());
                if (city->GetDistricts().HasDistrict(governmentType, true, false)) {
                    const auto* map = Globals::GetMap();
                    if (map) {
                        int complete = 0;
                        const auto owner = pPlayer->GetID();
                        const auto* plot = city->GetDistricts().GetDistrict(governmentType, 0)->GetPlot();
                        map->IterateNeighbors(plot, 1, [&complete, owner](const Map::Plot::Instance* neighbor) {
                            if (!neighbor || neighbor->GetOwner() != owner) return;
                            if ((neighbor->GetCityAttributes().IsDistrictComplete() &&
                                 !neighbor->GetCityAttributes().IsDistrictPillaged()) ||
                                (!neighbor->GetCityAttributes().IsDistrictPillaged() &&
                                 neighbor->GetCityAttributes().IsWonderComplete())) {
                                ++complete;
                            }
                        });
                        if (complete == 7) UnlockAchievement(owner, "RAF_ACHIEVEMENT_38");
                    }
                }
            }
        }
        const auto provincienHash = Utilities::MakeHash("UNIT_DE_ZEVEN_PROVINCIEN");
        const auto* provincien = Definitions::GetUnitDefinitions().Find(provincienHash);
        if (provincien) {
            const auto provincienType = static_cast<UnitTypes>(provincien->GetCollectionIndex());
            int ships = pPlayer->GetStats().GetNumUnitsOfType(provincienType, static_cast<MilitaryFormationTypes>(0), false, false);
            ships += pPlayer->GetStats().GetNumUnitsOfType(provincienType, static_cast<MilitaryFormationTypes>(1), false, false);
            ships += pPlayer->GetStats().GetNumUnitsOfType(provincienType, static_cast<MilitaryFormationTypes>(2), false, false);
            if (ships == 7 && pPlayer->GetStats().GetNumCities() == 7) {
                UnlockAchievement(pPlayer->GetID(), "RAF_ACHIEVEMENT_13");
            }
        }
    }
    if (IsRuleset("RULESET_SCENARIO_WARMACHINE")) {
        m_CitiesWithFullHealthPerTurn.clear();
        for (Player::Instance* const& other : Globals::GetGame()->GetPlayerManager().GetAlive()) {
            for (const auto& district : other->GetDistricts()) {
                if (district.IsCityCenter() && district.GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) == 0 &&
                    district.GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) == 0) {
                    m_CitiesWithFullHealthPerTurn.emplace(district.GetPlot()->GetIndex());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28fdec0
void Achievements::OnNationalParkConstructed(PlayerTypes ePlayer, PlotCoord) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = Globals::GetPlayer(ePlayer).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (!civilization || Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_AMERICA") != 0) return;
    const auto* map = Globals::GetMap();
    map->GetUnits();
    bool hasYosemite = false;
    bool hasCraterLake = false;
    for (int i = 0; i < map->GetPlotCount(); ++i) {
        const auto* plot = Globals::GetMap()->GetPlot(i);
        if (!plot || plot->GetOwner() != ePlayer) continue;
        if (!Game::NationalParks::Get().IsNationalPark(plot->GetLocation())) continue;
        const auto feature = plot->GetFeatureType();
        if (feature == FeatureTypes::NO_FEATURE) continue;
        if (std::strcmp(Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature))->GetTypeName(),
                        "FEATURE_CRATER_LAKE") == 0) {
            hasCraterLake = true;
        } else if (std::strcmp(Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature))->GetTypeName(),
                               "FEATURE_YOSEMITE") == 0) {
            hasYosemite = true;
        }
        if (hasYosemite && hasCraterLake) {
            UnlockAchievement(ePlayer, "NEW_ACHIEVEMENT_3_3");
            break;
        }
    }
}

// Linux XP2 RVA 0x2901710
void Achievements::OnPlayerHitByRandomEvent(RandomEventTypes eEvent, PlayerTypes ePlayer, uint, uint iPopulationLost, uint) {
    const auto* event = Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(eEvent));
    if (event && Platform::strcmp(event->GetRandomEventType(), "RANDOM_EVENT_COMET_STRIKE") == 0) m_bCometStrike = true;
    if (IsRegularGame() && CanUnlockAchievements() && iPopulationLost >= 6 && event &&
        Platform::strcmp(event->GetRandomEventType(), "RANDOM_EVENT_VESUVIUS_MEGACOLOSSAL") == 0) {
        const auto civilizationType = Globals::GetPlayer(ePlayer).GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ROME") == 0) {
            UnlockAchievement(ePlayer, "VSV_ACHIEVEMENT_34");
        }
    }
}

// Linux XP2 RVA 0x2901810
void Achievements::OnRandomEventDamage(RandomEventTypes, const Game::PlayerRandomDamageArray& damages) {
    if (!CanUnlockAchievements()) return;
    const auto* map = Globals::GetMap();
    for (const auto& plot : damages.GetDistrictsPillaged()) {
        Player::ComponentID district = map->GetCities().GetDistrict(static_cast<uint>(plot));
        const auto pillaged = m_DistrictsPillagedByRandomEvents.emplace(district, 1);
        if (!pillaged.second) ++pillaged.first->second;
        if (pillaged.first->second >= 3) UnlockAchievement(pillaged.first->first.GetOwner(), "VSV_ACHIEVEMENT_35");
    }
}

} // namespace GameCore::Context
