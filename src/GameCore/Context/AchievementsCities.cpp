#include "ASL/StdLib/Sort.inl"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/CapabilityTypes/Types.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "MSVC2012.inl"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include <algorithm>
#include <cstring>
#include <functional>
#include <tuple>
#include <vector>

namespace Platform {
int strcmp(const char*, const char*);
}

// Achievements for cities, buildings and districts.
namespace GameCore::Context {

using IntSet = std::MSVC2012::unordered_set<int, std::MSVC2012::hash<int>, std::equal_to<int>, std::allocator<int>>;

// Linux XP2 RVA 0x28f05b0
void Achievements::OnCityChangesReligion(City::Instance* pCity, ReligionTypes eOldReligion,
                                         ReligionTypes eNewReligion) {
    if (eOldReligion == eNewReligion) return;
    if (IsRuleset("RULESET_SCENARIO_INDONESIA_KHMER")) {
        auto* game = Globals::GetGame();
        if (eNewReligion == ReligionTypes::NO_RELIGION || !game) return;
        const auto& gameReligion = Game::Religion::Get();
        const auto& religions = gameReligion.GetReligions();
        const auto founder = gameReligion.GetReligion(eNewReligion)->m_eFounder;
        const auto& players = game->GetPlayerManager();
        const auto& cities = game->GetMap().GetCities();
        int converted = 0;
        for (const auto& religion : religions) {
            if (religion.m_eReligion == eNewReligion) continue;
            const auto holyCity = cities.GetCity(religion.m_kHolyCityCoord);
            const auto& holyPlayer = players.GetPlayer(holyCity.GetPlayer());
            const auto* city = holyPlayer.GetCities().Find(holyCity.GetID());
            if (city && city->GetReligion().GetMajorityReligion() == eNewReligion) ++converted;
        }
        if (converted >= 3) UnlockAchievement(Globals::GetPlayer(founder).GetID(), "DLC6_ACHIEVEMENT_10");
        return;
    }
    const auto& cityPlots = Globals::GetMap()->GetCityPlots();
    const auto* rockBand = Definitions::GetUnitDefinitions().Find(Utilities::MakeHash("UNIT_ROCK_BAND"));
    if (!rockBand) return;
    const auto rockBandType = rockBand->GetCollectionIndex();
    const auto* map = Globals::GetMap();
    bool followedElsewhere = false;
    for (Player::Instance* const& player : Globals::GetPlayerManager().GetAlive()) {
        for (const auto& city : player->GetCities().GetList()) {
            if (city.GetID() != pCity->GetID() && city.GetReligion().GetMajorityReligion() == eNewReligion) {
                followedElsewhere = true;
                break;
            }
        }
    }
    if (followedElsewhere) return;
    Map::CityPlotArray plots;
    cityPlots.GetPurchasedPlots(pCity->GetComponentID(), plots);
    for (Player::Instance* const& player : Globals::GetPlayerManager().GetAlive()) {
        const auto& religion = player->GetReligion();
        if (!religion.HasCreatedReligion() || religion.GetReligionTypeCreated() != eNewReligion) continue;
        for (auto unit = player->GetUnits().Begin(); unit != player->GetUnits().End(); ++unit) {
            if (static_cast<int>(unit->GetType()) != rockBandType) continue;
            const auto* unitPlot = unit->GetPlot();
            if (!unitPlot) continue;
            for (const auto index : plots) {
                const auto* plot = map->GetPlot(index);
                if (plot->GetX() == unitPlot->GetX() && plot->GetY() == unitPlot->GetY()) {
                    UnlockAchievement(unit->GetOwner(), "VSV_ACHIEVEMENT_19");
                    break;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28f17f0
void Achievements::OnBarbarianTribeRaided(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
}

// Linux XP2 RVA 0x28f1800
void Achievements::OnBarbarianTribeHired(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer, UnitTypes eHiredUnit) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
    const auto tribe = Barbarian::Manager::Get().GetClansManager().GetUniqueUnitClaimTribe(eHiredUnit);
    if (tribe != -1 && tribe == pkTribe->GetTribeIndex()) UnlockAchievement(eByPlayer, "STK5_ACHIEVEMENT_06");
}

// Linux XP2 RVA 0x28f1870
void Achievements::OnBarbarianTribeBribed(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
}

// Linux XP2 RVA 0x28f1880
void Achievements::OnBarbarianTribeUnitRansomed(Barbarian::Instance*, Unit::Instance*, PlayerTypes eByPlayer) {
    int ransoms = 0;
    for (const auto& tribe : Barbarian::Manager::Get().GetTribes()) {
        const auto stats = tribe.GetStats(eByPlayer);
        ransoms += stats.m_iRansomCount;
        if (ransoms >= 5) break;
    }
    if (ransoms >= 5) UnlockAchievement(eByPlayer, "STK5_ACHIEVEMENT_07");
}

// Linux XP2 RVA 0x28f1930
void Achievements::OnBarbarianTribeIncited(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer, PlayerTypes) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
}

// Linux XP2 RVA 0x28f2130
void Achievements::Check_ExtraLongCanalAchievement(const Map::Plot::Instance* pPlot) {
    const auto& districts = Definitions::GetDistrictDefinitions();
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto* canal = districts.Find("DISTRICT_CANAL");
    const auto* cityCenter = districts.Find("DISTRICT_CITY_CENTER");
    const auto* panamaCanal = buildings.Find("BUILDING_PANAMA_CANAL");
    if (!canal || !cityCenter || !panamaCanal) return;

    // City centers, canals and Panama Canals joined to the plot.
    using Canal = std::tuple<int, int, int>;
    const int cityCenterType = cityCenter->GetCollectionIndex();
    const int canalType = canal->GetCollectionIndex();
    const int panamaCanalType = panamaCanal->GetCollectionIndex();
    std::function<void(const Map::Plot::Instance*, IntSet&, Canal&)> visit;
    visit = [&](const Map::Plot::Instance* plot, IntSet& visited, Canal& found) {
            if (!visited.emplace(plot->GetIndex()).second) return;
            const auto district = static_cast<int>(plot->GetDistrictType());
            const auto wonder = static_cast<int>(plot->GetCityAttributes().GetWonderType());
            if (district == cityCenterType) {
                ++std::get<0>(found);
            } else if (district == canalType) {
                ++std::get<1>(found);
            } else if (wonder == panamaCanalType) {
                ++std::get<2>(found);
            } else {
                return;
            }
            for (int direction = 0; direction < 6; ++direction) {
                const auto* adjacent = plot->GetMap().GetAdjacentPlot(plot->GetLocation(),
                                                                       static_cast<DirectionTypes>(direction));
                if (adjacent) visit(adjacent, visited, found);
            }
        };
    IntSet visited;
    Canal found(0, 0, 0);
    visit(pPlot, visited, found);
    if (std::get<0>(found) >= 2 && std::get<1>(found) >= 4 && std::get<2>(found) > 0) {
        UnlockAchievement(pPlot->GetOwner(), "VSV_ACHIEVEMENT_12");
    }
}

// Linux XP2 RVA 0x28fa990
void Achievements::OnCityPopulationChanged(const City::Instance* pkCity, int) {
    if (!CanUnlockAchievements()) return;
    if (pkCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& player = Globals::GetPlayer(pkCity->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_KONGO") == 0 &&
        pkCity->IsCapital() && pkCity->GetPopulation() >= 30) {
        UnlockAchievement(pkCity->GetOwner(), "NEW_ACHIEVEMENT_3_16");
    }
}

// Linux XP2 RVA 0x28faa40
void Achievements::OnCityLostToDarkAge(const City::Instance* pkCity) {
    if (!Game::Capabilities::Manager::Get().HasCapability(static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES))) return;
    const auto owner = pkCity->GetOwner();
    if (owner == Globals::GetLocalPlayer() && Game::Eras::Get().HasDarkAge(owner)) {
        if (m_iPlayerCitiesLostInDarkAge++ >= 3) UnlockAchievement(owner, "STK3_ACHIEVEMENT_05");
    }
}

// Linux XP2 RVA 0x28fb7e0
void Achievements::OnCityRenamed(const City::Instance& City) {
    if (!CanUnlockAchievements()) return;
    if (!City.IsOriginalCapital()) return;
    const auto ownerType = Globals::GetPlayer(City.GetOwner()).GetCivilizationType();
    const auto* owner = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(ownerType));
    if (!owner || Platform::strcmp(owner->GetCivilizationType(), "CIVILIZATION_OTTOMAN") != 0) return;
    const auto originalType = Globals::GetPlayer(City.GetOriginalOwner()).GetCivilizationType();
    const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
    if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_OTTOMAN") != 0) {
        UnlockAchievement(City.GetOwner(), "VSV_ACHIEVEMENT_28");
    }
}

// Linux XP2 RVA 0x28fc3a0
void Achievements::OnCapitalCityChanged(const City::Instance* pkCity) {
    if (!CanUnlockAchievements()) return;
    const auto* plot = Globals::GetMap()->GetPlot(pkCity->GetLocation());
    const auto& player = Globals::GetPlayer(pkCity->GetOwner());
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pkCity->GetOwner()));
    const auto continent = static_cast<uint>(plot->GetContinentType());
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (Platform::strcmp("LEADER_DIDO", leader->GetLeaderType()) != 0) return;
    bool seen = false;
    for (uint i = 0; i < 5; ++i) {
        if (m_DidoMoveContinents[i] == continent) {
            seen = true;
            break;
        }
    }
    if (!seen) {
        for (uint i = 0; i < 5; ++i) {
            if (m_DidoMoveContinents[i] == static_cast<uint>(-1)) {
                m_DidoMoveContinents[i] = continent;
                if (i >= 3) UnlockAchievement(player.GetID(), "VSV_ACHIEVEMENT_27");
                break;
            }
        }
    }
    if (m_DidoMoveContinents[3] != static_cast<uint>(-1)) UnlockAchievement(player.GetID(), "VSV_ACHIEVEMENT_27");
}

// Linux XP2 RVA 0x28fd790
void Achievements::OnCityBuilt(City::Instance* pCity, bool) {
    if (!CanUnlockAchievements()) return;
    const auto& player = Globals::GetPlayer(pCity->GetOwner());
    if (player.GetCapitalContinent() != ContinentTypes::NO_CONTINENT &&
        pCity->GetPlot()->GetContinentType() != player.GetCapitalContinent()) {
        UnlockAchievement(pCity->GetOwner(), "NEW_ACHIEVEMENT_4_15");
    }
    const auto& civilizations = Definitions::GetCivilizationDefinitions();
    const auto indonesia = civilizations.FindIndex("CIVILIZATION_INDONESIA");
    const auto civilization = civilizations.FindIndex(static_cast<uint>(player.GetCivilizationType()));
    if (indonesia != -1 && civilization == indonesia) {
        const auto& cities = player.GetCities();
        std::vector<int> islands;
        islands.reserve(cities.GetCount());
        for (const auto& city : cities) {
            const auto* plot = city.GetPlot();
            if (!plot) continue;
            const auto* landmass = plot->GetLandmass();
            if (landmass && landmass->GetPlotCount() <= 5) islands.push_back(landmass->GetID());
        }
        ASL::StdLib::Sort::sort(islands.begin(), islands.end());
        islands.erase(std::unique(islands.begin(), islands.end()), islands.end());
        if (islands.size() >= 5) UnlockAchievement(player.GetID(), "DLC6_ACHIEVEMENT_06");
    }
    if (IsRuleset("RULESET_SCENARIO_ALEXANDER")) {
        const auto& cities = player.GetCities();
        int founded = 0;
        for (auto city = cities.Begin(); city != cities.End(); city++) {
            if ((*city).GetOriginalOwner() == player.GetID()) ++founded;
        }
        if (founded == 5) UnlockAchievement(player.GetID(), "DLC4_ACHIEVEMENT_08");
    }
    if (IsRuleset("RULESET_SCENARIO_NUBIA")) {
        const auto nubiaType = player.GetCivilizationType();
        const auto* nubia = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(nubiaType));
        if (nubia && Platform::strcmp(nubia->GetCivilizationType(), "CIVILIZATION_NUBIA") == 0 &&
            pCity->GetPlot()->IsAdjacentToShallowWater() && pCity->GetY() >= 69 && pCity->GetX() <= 30) {
            UnlockAchievement(player.GetID(), "DLC5_ACHIEVEMENT_09");
        }
    }
    const auto mayaType = player.GetCivilizationType();
    const auto* maya = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(mayaType));
    if (maya && Platform::strcmp(maya->GetCivilizationType(), "CIVILIZATION_MAYA") == 0) {
        const auto* map = Globals::GetMap();
        int luxuries = 0;
        for (int direction = 0; direction < 6; ++direction) {
            const auto* plot = map->GetAdjacentPlot(pCity->GetX(), pCity->GetY(), static_cast<DirectionTypes>(direction));
            if (plot && Definition::Utility::IsResourceLuxury(plot->GetResourceType())) ++luxuries;
        }
        if (luxuries >= 4) UnlockAchievement(player.GetID(), "STK1_ACHIEVEMENT_03");
    }
    Check_ExtraLongCanalAchievement(pCity->GetPlot());
}

// Linux XP2 RVA 0x28fe130
void Achievements::OnBuildingConstructed(City::Instance* pCity, BuildingTypes eBuilding, int iLocation, bool bFinished) {
    if (!CanUnlockAchievements() || !bFinished) return;
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto& player = Globals::GetPlayer(pCity->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization) {
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_BRAZIL") == 0) {
            const auto cristoHash = Utilities::MakeHash("BUILDING_CRISTO_REDENTOR");
            const auto* cristo = buildings.Find(cristoHash);
            if (cristo) {
                const auto cristoType = static_cast<BuildingTypes>(cristo->GetCollectionIndex());
                if (pCity->GetBuildings().HasBuilding(cristoType)) {
                    const auto maracanaHash = Utilities::MakeHash("BUILDING_ESTADIO_DO_MARACANA");
                    const auto* maracana = buildings.Find(maracanaHash);
                    if (maracana) {
                        const auto maracanaType = static_cast<BuildingTypes>(maracana->GetCollectionIndex());
                        if (pCity->GetBuildings().HasBuilding(maracanaType)) {
                            UnlockAchievement(pCity->GetOwner(), "NEW_ACHIEVEMENT_3_6");
                        }
                    }
                }
            }
        } else if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_AMERICA") == 0) {
            const auto panamaCanal = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_PANAMA_CANAL"));
            if (panamaCanal != BuildingTypes::NO_BUILDING && pCity->GetBuildings().HasBuilding(panamaCanal)) {
                UnlockAchievement(pCity->GetOwner(), "VSV_ACHIEVEMENT_15");
            }
        }
    }
    const auto apadanaHash = Utilities::MakeHash("BUILDING_APADANA");
    const auto* apadana = buildings.Find(apadanaHash);
    if (apadana) {
        const auto apadanaType = static_cast<BuildingTypes>(apadana->GetCollectionIndex());
        if (pCity->GetBuildings().HasBuilding(apadanaType)) {
            uint wonders = 0;
            for (const auto& building : Definitions::GetBuildingDefinitions()) {
                if (pCity->GetBuildings().HasBuilding(static_cast<BuildingTypes>(building->GetCollectionIndex())) &&
                    building->IsIsWonder()) {
                    ++wonders;
                }
            }
            if (wonders >= 7) UnlockAchievement(pCity->GetOwner(), "DLC4_ACHIEVEMENT_05");
        }
    }
    const auto alhambraHash = Utilities::MakeHash("BUILDING_ALHAMBRA");
    const auto* alhambra = buildings.Find(alhambraHash);
    const auto* map = Globals::GetMap();
    if (alhambra && map) {
        const auto* plot = map->GetPlot(iLocation);
        const auto alhambraType = static_cast<BuildingTypes>(alhambra->GetCollectionIndex());
        if (plot && alhambraType == eBuilding &&
            HasWorldWonderAndImprovementInProximity(plot, 2, plot->GetOwner(), "BUILDING_ALHAMBRA",
                                                    "IMPROVEMENT_ALCAZAR")) {
            UnlockAchievement(plot->GetOwner(), "DLC1_ACHIEVEMENT_01");
        }
    }
    int districts = 0;
    for (const auto& id : pCity->GetDistricts()) {
        const auto* district = pCity->GetDistricts().GetDistrictByID(id);
        if (!district) continue;
        const auto* definition = Definitions::GetDistrictDefinitions().At(static_cast<uint>(district->GetType()));
        if (definition && !definition->IsInternalOnly() && !definition->IsCityCenter()) ++districts;
    }
    if (districts >= 12) {
        const auto colosseumHash = Utilities::MakeHash("BUILDING_COLOSSEUM");
        const auto* colosseum = Definitions::GetBuildingDefinitions().Find(colosseumHash);
        if (colosseum) {
            const auto colosseumType = static_cast<BuildingTypes>(colosseum->GetCollectionIndex());
            if (pCity->GetBuildings().HasBuilding(colosseumType)) {
                UnlockAchievement(pCity->GetOwner(), "NEW_ACHIEVEMENT_4_11");
            }
        }
    }
    const auto angkorWat = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_ANGKOR_WAT"));
    const auto wat = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_WAT"));
    if (angkorWat != BuildingTypes::NO_BUILDING && wat != BuildingTypes::NO_BUILDING &&
        Platform::strcmp(pCity->GetName(), "LOC_CITY_NAME_ANGKOR_WAT") == 0) {
        const auto& cityBuildings = pCity->GetBuildings();
        if (cityBuildings.HasBuilding(angkorWat) && cityBuildings.HasBuilding(wat)) {
            UnlockAchievement(pCity->GetOwner(), "DLC6_ACHIEVEMENT_05");
        }
    }
    if (IsRuleset("RULESET_SCENARIO_INDONESIA_KHMER")) {
        const auto angkor = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_ANGKOR_WAT"));
        const auto mahabodhi = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_MAHABODHI_TEMPLE"));
        const auto potala = static_cast<BuildingTypes>(buildings.FindIndex("BUILDING_POTALA_PALACE"));
        if (angkor != BuildingTypes::NO_BUILDING && mahabodhi != BuildingTypes::NO_BUILDING &&
            potala != BuildingTypes::NO_BUILDING) {
            const auto& builder = Globals::GetPlayer(pCity->GetOwner());
            bool hasAngkor = false;
            bool hasMahabodhi = false;
            bool hasPotala = false;
            for (const auto& city : builder.GetCities()) {
                const auto& cityBuildings = city.GetBuildings();
                if (!hasAngkor && cityBuildings.HasBuilding(angkor)) hasAngkor = true;
                if (!hasMahabodhi && cityBuildings.HasBuilding(mahabodhi)) hasMahabodhi = true;
                if (!hasPotala && cityBuildings.HasBuilding(potala)) hasPotala = true;
            }
            if (hasAngkor && hasMahabodhi && hasPotala) UnlockAchievement(builder.GetID(), "DLC6_ACHIEVEMENT_09");
        }
    }
    if (IsRegularGame()) {
        const auto mallHash = Utilities::MakeHash("BUILDING_SHOPPING_MALL");
        const auto* mall = buildings.Find(mallHash);
        if (mall) {
            const auto mallType = static_cast<BuildingTypes>(mall->GetCollectionIndex());
            if (Globals::GetPlayer(pCity->GetOwner()).GetStats().GetNumBuildingsOfType(mallType) >= 10) {
                UnlockAchievement(pCity->GetOwner(), "RAF_ACHIEVEMENT_29");
            }
        }
        const auto intelligenceHash = Utilities::MakeHash("BUILDING_GOV_SPIES");
        const auto* intelligence = buildings.Find(intelligenceHash);
        if (intelligence) {
            const auto intelligenceType = static_cast<BuildingTypes>(intelligence->GetCollectionIndex());
            if (pCity->GetBuildings().HasBuilding(intelligenceType)) {
                const auto& owner = Globals::GetPlayer(pCity->GetOwner());
                const auto franceType = owner.GetCivilizationType();
                const auto* france = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(franceType));
                if (france && Platform::strcmp(france->GetCivilizationType(), "CIVILIZATION_FRANCE") == 0) {
                    UnlockAchievement(pCity->GetOwner(), "RAF_ACHIEVEMENT_24");
                }
            }
        }
    }
    const auto* panamaCanal = buildings.Find("BUILDING_PANAMA_CANAL");
    const auto* world = Globals::GetMap();
    if (panamaCanal && world) Check_ExtraLongCanalAchievement(world->GetPlot(iLocation));
}

// Linux XP2 RVA 0x28fe8d0
void Achievements::OnCityBesieged(City::Instance* pCity) {
    if (!CanUnlockAchievements()) return;
    for (Player::Instance* const& player : Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        if (!player->GetDiplomacy().IsAtWarWith(pCity->GetOwner())) continue;
        bool besieging = false;
        const auto* map = Globals::GetMap();
        map->IterateNeighbors(pCity->GetPlot(), 1, [&besieging, map, &player](const Map::Plot::Instance* plot) {
            if (!plot || plot->GetUnitCount() <= 0) return;
            const Map::ComponentIDFixedVector units = map->GetUnits().GetUnits(plot->GetLocation(), 0u);
            for (const auto& id : units) {
                const auto* unit = Unit::CManager::GetUnit(id);
                if (unit->IsCombat() && unit->GetOwner() == player->GetID()) {
                    besieging = true;
                    break;
                }
            }
        });
        if (besieging) UnlockAchievement(player->GetID(), "NEW_ACHIEVEMENT_4_17");
    }
}

// Linux XP2 RVA 0x28fea40
void Achievements::OnDistrictConstructed(District::Instance* pDistrict) {
    if (!CanUnlockAchievements()) return;
    const auto& player = Globals::GetPlayer(pDistrict->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization) {
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_JAPAN") == 0) {
            int districts = 0;
            const auto* map = Globals::GetMap();
            const auto* city = pDistrict->GetCity();
            const auto& cityPlots = map->GetCityPlots();
            Map::CityPlotArray plots;
            cityPlots.GetPurchasedPlots(city->GetComponentID(), plots);
            for (const auto index : plots) {
                const auto* plot = map->GetPlot(index);
                districts = 0;
                if (plot->GetCityAttributes().GetDistrictType() == DistrictTypes::NO_DISTRICT ||
                    plot->GetCityAttributes().IsDistrictPillaged()) {
                    continue;
                }
                map->IterateNeighbors(plot, 1, [&districts](const Map::Plot::Instance* neighbor) {
                    if (neighbor && neighbor->GetCityAttributes().GetDistrictType() != DistrictTypes::NO_DISTRICT &&
                        !neighbor->GetCityAttributes().IsDistrictPillaged() &&
                        !Definitions::GetDistrictDefinitions()
                             .At(static_cast<uint>(neighbor->GetCityAttributes().GetDistrictType()))
                             ->IsInternalOnly()) {
                        ++districts;
                    }
                });
                if (districts >= 7) UnlockAchievement(pDistrict->GetOwner(), "NEW_ACHIEVEMENT_3_15");
            }
        }
        if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_NUBIA") == 0) {
            const auto pyramidHash = Utilities::MakeHash("IMPROVEMENT_PYRAMID");
            const auto* pyramid = Definitions::GetImprovementDefinitions().Find(pyramidHash);
            if (pyramid) {
                const auto* map = Globals::GetMap();
                for (uint direction = 0; direction < 6; ++direction) {
                    const auto* plot = map->GetAdjacentPlot(pDistrict->GetPlot()->GetLocation(),
                                                            static_cast<DirectionTypes>(direction));
                    if (!plot || static_cast<int>(plot->GetImprovementType()) != pyramid->GetCollectionIndex()) continue;
                    int districts = 0;
                    map->IterateNeighbors(plot, 1, [&districts](const Map::Plot::Instance* neighbor) {
                        if (neighbor && neighbor->GetCityAttributes().GetDistrictType() != DistrictTypes::NO_DISTRICT &&
                            !neighbor->GetCityAttributes().IsDistrictPillaged()) {
                            const auto districtType = neighbor->GetCityAttributes().GetDistrictType();
                            const auto* district = Definitions::GetDistrictDefinitions().At(static_cast<uint>(districtType));
                            if (district->IsCityCenter() || district->GetAdjacencyYieldChanges().GetCount() != 0) {
                                ++districts;
                            }
                        }
                    });
                    if (districts > 5) {
                        UnlockAchievement(pDistrict->GetOwner(), "DLC5_ACHIEVEMENT_02");
                        break;
                    }
                }
            }
        }
    }
    const auto* city = pDistrict->GetCity();
    int districts = 0;
    for (const auto& id : city->GetDistricts()) {
        const auto* district = city->GetDistricts().GetDistrictByID(id);
        if (!district) continue;
        const auto* definition = Definitions::GetDistrictDefinitions().At(static_cast<uint>(district->GetType()));
        if (definition && !definition->IsInternalOnly() && !definition->IsCityCenter()) ++districts;
    }
    if (districts >= 12) {
        const auto colosseumHash = Utilities::MakeHash("BUILDING_COLOSSEUM");
        const auto* colosseum = Definitions::GetBuildingDefinitions().Find(colosseumHash);
        if (colosseum) {
            const auto colosseumType = static_cast<BuildingTypes>(colosseum->GetCollectionIndex());
            if (city->GetBuildings().HasBuilding(colosseumType)) {
                UnlockAchievement(pDistrict->GetOwner(), "NEW_ACHIEVEMENT_4_11");
            }
        }
    }
    const auto aerodromeHash = Utilities::MakeHash("DISTRICT_AERODROME");
    const auto volcanoHash = Utilities::MakeHash("FEATURE_EYJAFJALLAJOKULL");
    const auto* aerodrome = Definitions::GetDistrictDefinitions().Find(aerodromeHash);
    const auto* volcano = Definitions::GetFeatureDefinitions().Find(volcanoHash);
    const auto* map = Globals::GetMap();
    if (aerodrome && volcano && map) {
        const auto aerodromeType = static_cast<DistrictTypes>(aerodrome->GetCollectionIndex());
        if (pDistrict->GetType() == aerodromeType) {
            const auto volcanoType = static_cast<FeatureTypes>(volcano->GetCollectionIndex());
            int nearby = 0;
            for (const auto& district : player.GetDistricts()) {
                const auto* plot = district.GetPlot();
                const auto type = district.GetType();
                if (!plot || type != aerodromeType) continue;
                bool nearVolcano = false;
                map->IterateNeighbors(plot, 2, [&nearVolcano, volcanoType](const Map::Plot::Instance* neighbor) {
                    if (neighbor && neighbor->GetFeatureType() == volcanoType) nearVolcano = true;
                });
                if (nearVolcano) ++nearby;
            }
            if (nearby >= 3) UnlockAchievement(pDistrict->GetOwner(), "DLC1_ACHIEVEMENT_03");
        }
    }
    if (IsRegularGame()) {
        const auto owner = pDistrict->GetOwner();
        const auto* world = Globals::GetMap();
        const auto spaceportHash = Utilities::MakeHash("DISTRICT_SPACEPORT");
        const auto seowonHash = Utilities::MakeHash("DISTRICT_SEOWON");
        const auto* spaceport = Definitions::GetDistrictDefinitions().Find(spaceportHash);
        const auto* seowon = Definitions::GetDistrictDefinitions().Find(seowonHash);
        if (world && spaceport && seowon) {
            bool paired = false;
            const auto seowonType = static_cast<DistrictTypes>(seowon->GetCollectionIndex());
            const auto spaceportType = static_cast<DistrictTypes>(spaceport->GetCollectionIndex());
            enum class Built { NONE = -1, SPACEPORT, SEOWON };
            auto built = Built::NONE;
            if (pDistrict->GetType() == spaceportType) {
                built = Built::SPACEPORT;
            } else if (pDistrict->GetType() == seowonType) {
                built = Built::SEOWON;
            }
            if (built != Built::NONE) {
                world->IterateNeighbors(pDistrict->GetPlot(), 1,
                    [&paired, owner, built, spaceportType, seowonType](const Map::Plot::Instance* neighbor) {
                        if (!neighbor || neighbor->GetOwner() != owner) return;
                        if ((built == Built::SPACEPORT && neighbor->GetDistrictType() == seowonType) ||
                            (built == Built::SEOWON && neighbor->GetDistrictType() == spaceportType)) {
                            if (neighbor->GetCityAttributes().IsDistrictComplete() &&
                                !neighbor->GetCityAttributes().IsDistrictPillaged()) {
                                paired = true;
                            }
                        }
                    });
                if (paired) UnlockAchievement(owner, "RAF_ACHIEVEMENT_17");
            }
        }
    }
    Check_ExtraLongCanalAchievement(pDistrict->GetPlot());
}

// Linux XP2 RVA 0x28ff200
void Achievements::OnPreCityConquered(PlayerTypes eCapturingPlayer, const City::Instance* pkCity,
                                      const Unit::Instance* pkCapturingUnit) {
    if (!CanUnlockAchievements() || !pkCapturingUnit) return;
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pkCapturingUnit->GetOwner()));
    Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    const auto& player = Globals::GetPlayer(pkCapturingUnit->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_RUSSIA") == 0) {
        const auto* map = Globals::GetMap();
        const auto& cityPlots = map->GetCityPlots();
        const auto* rink = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_ICE_HOCKEY_RINK"));
        if (rink) {
            const auto rinkType = static_cast<ImprovementTypes>(rink->GetCollectionIndex());
            Map::CityPlotArray plots;
            cityPlots.GetPurchasedPlots(pkCity->GetComponentID(), plots);
            ImprovementTypes improvement;
            for (const auto index : plots) {
                improvement = map->GetPlot(index)->GetImprovementType();
                if (improvement == rinkType) break;
            }
            if (improvement == rinkType) UnlockAchievement(eCapturingPlayer, "VSV_ACHIEVEMENT_11");
        }
    }
    const auto* robot = Definitions::GetUnitDefinitions().Find(Utilities::MakeHash("UNIT_GIANT_DEATH_ROBOT"));
    if (!robot || static_cast<UnitTypes>(robot->GetCollectionIndex()) != pkCapturingUnit->GetType()) return;
    const auto& promotions = Definitions::GetUnitPromotionDefinitions();
    const auto* antiAir = promotions.Find("PROMOTION_GDR_AA_DEFENSE");
    const auto* siegeLaser = promotions.Find("PROMOTION_GDR_SIEGE_LASER");
    const auto* movement = promotions.Find("PROMOTION_GDR_BONUS_MOVEMENT");
    const auto* armor = promotions.Find("PROMOTION_GDR_ARMOR_UPGRADE");
    if (antiAir && siegeLaser && movement && armor &&
        pkCapturingUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(antiAir->GetCollectionIndex())) &&
        pkCapturingUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(siegeLaser->GetCollectionIndex())) &&
        pkCapturingUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(movement->GetCollectionIndex())) &&
        pkCapturingUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(armor->GetCollectionIndex()))) {
        UnlockAchievement(eCapturingPlayer, "VSV_ACHIEVEMENT_14");
    }
}

// Linux XP2 RVA 0x28ff520
void Achievements::OnCityConquered(PlayerTypes ePreviousOwner, const City::Instance* pkCity) {
    if (!CanUnlockAchievements()) return;
    if (pkCity->GetOwner() != PlayerTypes::NO_PLAYER) {
        const auto& player = Globals::GetPlayer(pkCity->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        ++m_aiCitiesConquered[static_cast<int>(pkCity->GetOwner())];
        if (civilization) {
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_GERMANY") == 0) {
                const auto previousType = Globals::GetPlayer(ePreviousOwner).GetCivilizationType();
                const auto* previous = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(previousType));
                if (Platform::strcmp(previous->GetCivilizationType(), "CIVILIZATION_JERUSALEM") == 0) {
                    UnlockAchievement(pkCity->GetOwner(), "NEW_ACHIEVEMENT_3_12");
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_MACEDON") == 0) {
                const auto libraryHash = Utilities::MakeHash("BUILDING_GREAT_LIBRARY");
                const auto* library = Definitions::GetBuildingDefinitions().Find(libraryHash);
                if (library) {
                    const auto libraryType = static_cast<BuildingTypes>(library->GetCollectionIndex());
                    if (pkCity->GetBuildings().HasBuilding(libraryType)) {
                        const auto lighthouseHash = Utilities::MakeHash("BUILDING_GREAT_LIGHTHOUSE");
                        const auto* lighthouse = Definitions::GetBuildingDefinitions().Find(lighthouseHash);
                        if (lighthouse) {
                            const auto lighthouseType = static_cast<BuildingTypes>(lighthouse->GetCollectionIndex());
                            if (pkCity->GetBuildings().HasBuilding(lighthouseType)) {
                                UnlockAchievement(pkCity->GetOwner(), "DLC4_ACHIEVEMENT_03");
                            }
                        }
                    }
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_PERSIA") == 0 &&
                pkCity->IsOriginalCapital()) {
                const auto originalType = Globals::GetPlayer(pkCity->GetOriginalOwner()).GetCivilizationType();
                const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
                if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_SCYTHIA") == 0) {
                    const auto turn = Globals::GetGame()->GetCurrentGameTurn();
                    if (turn - m_aiTurnSurpriseWar[static_cast<int>(pkCity->GetOriginalOwner())] <= 10) {
                        UnlockAchievement(player.GetID(), "DLC4_ACHIEVEMENT_04");
                    }
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SCYTHIA") == 0 &&
                pkCity->GetOriginalOwner() == player.GetID()) {
                const auto previousType = Globals::GetPlayer(ePreviousOwner).GetCivilizationType();
                const auto* previous = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(previousType));
                if (previous && Platform::strcmp(previous->GetCivilizationType(), "CIVILIZATION_PERSIA") == 0) {
                    UnlockAchievement(player.GetID(), "DLC4_ACHIEVEMENT_10");
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0 &&
                pkCity->IsOriginalCapital()) {
                const auto& originalOwner = Globals::GetPlayer(pkCity->GetOriginalOwner());
                const auto originalType = originalOwner.GetCivilizationType();
                const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
                if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_NUBIA") == 0) {
                    const auto turn = Globals::GetGame()->GetCurrentGameTurn();
                    if (turn - m_aiTurnFormalWar[static_cast<int>(originalOwner.GetID())] <= 10) {
                        UnlockAchievement(player.GetID(), "DLC5_ACHIEVEMENT_3");
                    }
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_NUBIA") == 0 &&
                pkCity->IsOriginalCapital()) {
                const auto originalType = Globals::GetPlayer(pkCity->GetOriginalOwner()).GetCivilizationType();
                const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
                if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0 &&
                    pkCity->GetOriginalOwner() != ePreviousOwner &&
                    Game::DiplomaticRelations::Get().GetWarType(player.GetID(), ePreviousOwner) ==
                        WarTypes::LIBERATION_WAR) {
                    UnlockAchievement(player.GetID(), "DLC5_ACHIEVEMENT_4");
                }
            }
        }
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
            static_cast<uint>(pkCity->GetOwner()));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (leader && Platform::strcmp("LEADER_BASIL", leader->GetLeaderType()) == 0 && pkCity->IsOriginalCapital()) {
            const auto originalType = Globals::GetPlayer(pkCity->GetOriginalOwner()).GetCivilizationType();
            const auto* original = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(originalType));
            if (original && Platform::strcmp(original->GetCivilizationType(), "CIVILIZATION_ROME") == 0) {
                const auto cityReligion = pkCity->GetReligion().GetMajorityReligion();
                const auto playerReligion = player.GetReligion().GetReligionTypeCreated();
                const auto* majority = Definitions::GetReligionDefinitions().Find(static_cast<uint>(cityReligion));
                const auto* created = Definitions::GetReligionDefinitions().Find(static_cast<uint>(playerReligion));
                if (majority && created && majority->GetReligionTypeHash() == created->GetReligionTypeHash()) {
                    UnlockAchievement(player.GetID(), "STK3_ACHIEVEMENT_03");
                }
            }
        }
        if (Game::Capabilities::Manager::Get().HasCapability(
                static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES)) &&
            Globals::GetLocalPlayer() == ePreviousOwner) {
            if (m_iPlayerCitiesLostInDarkAge++ >= 3) UnlockAchievement(ePreviousOwner, "STK3_ACHIEVEMENT_05");
        }
    }
    if (IsRuleset("RULESET_SCENARIO_ALEXANDER") && pkCity->GetOwner() != PlayerTypes::NO_PLAYER) {
        const auto& player = Globals::GetPlayer(pkCity->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_MACEDON") == 0) {
            const std::vector<std::string> uniqueUnits = {
                "UNIT_GREEK_HOPLITE",         "UNIT_INDIAN_VARU",
                "UNIT_PERSIAN_IMMORTAL",      "UNIT_SCYTHIAN_HORSE_ARCHER",
                "UNIT_EGYPTIAN_CHARIOT_ARCHER",
            };
            uint owned = 0;
            for (const auto& name : uniqueUnits) {
                const auto unit = GameCore::Types::GetIndex(static_cast<UnitTypes>(Utilities::MakeHash(name.c_str())));
                if (unit != UnitTypes::NO_UNIT && player.GetUnits().GetNumUnitsOfType(unit) != 0) ++owned;
            }
            if (uniqueUnits.size() == owned) UnlockAchievement(player.GetID(), "DLC4_ACHIEVEMENT_09");
        }
    }
    if (IsRuleset("RULESET_SCENARIO_NUBIA") && pkCity->GetOwner() != PlayerTypes::NO_PLAYER) {
        const auto& player = Globals::GetPlayer(pkCity->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0) {
            const Map::Plot::Instance* other = nullptr;
            if (pkCity->GetX() == 34 && pkCity->GetY() == 32) {
                other = Globals::GetMap()->GetPlot(18, 1);
            } else if (pkCity->GetX() == 18 && pkCity->GetY() == 1) {
                other = Globals::GetMap()->GetPlot(34, 32);
            } else {
                return;
            }
            if (other->GetOwner() == player.GetID()) UnlockAchievement(player.GetID(), "DLC5_ACHIEVEMENT_10");
        }
    }
    if (IsRuleset("RULESET_SCENARIO_WARMACHINE")) {
        const auto& player = Globals::GetPlayer(pkCity->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization &&
            Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_WARMACHINE_SCENARIO_FRANCE") == 0 &&
            pkCity && std::strcmp(pkCity->GetName(), "LOC_CITY_NAME_METZ") == 0 &&
            Globals::GetGame()->GetCurrentGameTurn() <= 5) {
            UnlockAchievement(pkCity->GetOwner(), "VSV_ACHIEVEMENT_47");
        }
        const int plot = pkCity->GetPlot()->GetIndex();
        if (m_CitiesWithFullHealthPerTurn.find(plot) != m_CitiesWithFullHealthPerTurn.end()) {
            UnlockAchievement(pkCity->GetOwner(), "VSV_ACHIEVEMENT_48");
        }
    }
    if (IsRegularGame() && ePreviousOwner != PlayerTypes::NO_PLAYER && pkCity->IsOriginalCapital() &&
        pkCity->GetOriginalOwner() == ePreviousOwner) {
        const auto& game = m_Context->GetConfiguration();
        const auto& previousConfiguration = game.GetPlayerConfiguration(static_cast<uint>(ePreviousOwner));
        const auto* previous =
            Definitions::GetLeaderDefinitions().Find(static_cast<uint>(previousConfiguration.GetLeaderTypeID()));
        if (previous && Platform::strcmp(previous->GetLeaderType(), "LEADER_PHILIP_II") == 0) {
            const auto& configuration = game.GetPlayerConfiguration(static_cast<uint>(pkCity->GetOwner()));
            const auto* leader =
                Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
            if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_LAUTARO") == 0) {
                UnlockAchievement(pkCity->GetOwner(), "RAF_ACHIEVEMENT_11");
            }
        }
    }
}

// Linux XP2 RVA 0x2901af0
void Achievements::ClansMode_PlayerAllActionsAchievement(Barbarian::Instance* pkTribe, PlayerTypes ePlayer) {
    const auto stats = pkTribe->GetStats(ePlayer);
    if (stats.m_iRaidCount > 0 && stats.m_iHireCount > 0 && stats.m_iBribeCount > 0 && stats.m_iInciteCount > 0) {
        UnlockAchievement(ePlayer, "STK5_ACHIEVEMENT_08");
    }
}

} // namespace GameCore::Context
