#include "State.hpp"

#include <cstdarg>
#include <cstdio>

#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace Play {
namespace {

using namespace GameCore;

int Raw(const FixedPoint& value) { return reinterpret_cast<const int&>(value); }

__attribute__((format(printf, 2, 3))) void Add(std::string& line, const char* format, ...) {
    char text[256];
    va_list values;
    va_start(values, format);
    std::vsnprintf(text, sizeof text, format, values);
    va_end(values);
    line += text;
}

// The numbers below `count` that `has` accepts.
template <class Has>
void AddList(std::string& line, const char* name, std::size_t count, Has has) {
    line += name;
    for (int i = 0; i < static_cast<int>(count); ++i)
        if (has(i)) Add(line, " %d", i);
}

// "number:amount" for each amount that is not zero.
template <class Amount>
void AddAmounts(std::string& line, const char* name, std::size_t count, Amount amount) {
    line += name;
    for (int i = 0; i < static_cast<int>(count); ++i)
        if (const int value = amount(i)) Add(line, " %d:%d", i, value);
}

void WritePlayer(const Player::Instance& player, WriteLine write) {
    const int id = static_cast<int>(player.GetID());
    const auto& techs = player.GetTechs();
    const auto& culture = player.GetCulture();
    const auto& treasury = player.GetTreasury();
    const auto& religion = player.GetReligion();
    std::string line;
    Add(line, "player %d active %d gold %d + %d - %d faith %d + %d science %d tech %d progress %d", id, player.IsTurnActive(),
        Raw(treasury.GetGoldBalance()), Raw(treasury.GetGoldYield()), Raw(treasury.GetTotalMaintenance()),
        Raw(religion.GetFaithBalance()), Raw(religion.GetFaithYield()), Raw(techs.GetScienceYield()),
        static_cast<int>(techs.GetResearchingTech()),
        techs.GetResearchingTech() == TechTypes(-1) ? 0 : Raw(techs.GetResearchProgress(techs.GetResearchingTech())));
    Add(line, " culture %d civic %d progress %d", Raw(culture.GetCultureYield()), static_cast<int>(culture.GetProgressingCivic()),
        culture.GetProgressingCivic() == CivicTypes(-1) ? 0 : Raw(culture.GetCulturalProgress(culture.GetProgressingCivic())));
    Add(line, " era %d score %d tourism %d influence %d tokens %d cities %u units %u", static_cast<int>(player.GetEras().GetEra()),
        player.GetScore(), Raw(player.GetStats().GetTourism()), Raw(player.GetInfluence().GetPointsEarned()),
        player.GetInfluence().GetTokensToGive(), player.GetCities().GetCount(), player.GetUnits().GetCount());
    write(line.c_str());

    line.clear();
    Add(line, "knows %d", id);
    const auto techCount = Definitions::GetTechnologyDefinitions().GetCount();
    const auto civicCount = Definitions::GetCivicDefinitions().GetCount();
    AddList(line, " techs", techCount, [&](int i) { return techs.HasTech(TechTypes(i)); });
    AddList(line, " boosts", techCount, [&](int i) { return techs.HasBoostBeenTriggered(TechTypes(i)); });
    AddList(line, " civics", civicCount, [&](int i) { return culture.HasCivic(CivicTypes(i)); });
    AddList(line, " inspirations", civicCount, [&](int i) { return culture.HasBoostBeenTriggered(CivicTypes(i)); });
    write(line.c_str());

    line.clear();
    Add(line, "rules %d government %d policies", id, static_cast<int>(culture.GetCurrentGovernment()));
    for (int i = 0; i < culture.GetNumPolicySlots(); ++i) Add(line, " %d", static_cast<int>(culture.GetSlotPolicy(i)));
    Add(line, " pantheon %d religion %d favor %d", static_cast<int>(religion.GetPantheon()),
        static_cast<int>(religion.GetReligionTypeCreated()), Player::Congress::Get(player.GetID()).GetDiplomaticFavor());
    AddAmounts(line, " resources", Definitions::GetResourceDefinitions().GetCount(), [&](int i) {
        return player.GetResources().GetResourceAmount(ResourceTypes(i), ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, false);
    });
    AddAmounts(line, " great people", Definitions::GetGreatPersonClassDefinitions().GetCount(),
               [&](int i) { return Raw(player.GetGreatPeoplePoints().GetPointsTotal(GreatPersonClassTypes(i))); });
    const auto& diplomacy = player.GetDiplomacy();
    AddList(line, " met", 64, [&](int i) { return i != id && diplomacy.HasMet(PlayerTypes(i)); });
    AddList(line, " war", 64, [&](int i) { return i != id && diplomacy.IsAtWarWith(PlayerTypes(i)); });
    write(line.c_str());
}

void WriteCity(int owner, const City::Instance& city, WriteLine write) {
    const auto& queue = city.GetBuildQueue();
    const auto& growth = city.GetGrowth();
    std::string line;
    Add(line, "city %d %u at %d %d population %d food %d housing %d amenities %d of %d happiness %d loyalty %d religion %d", owner,
        city.GetID(), city.GetX(), city.GetY(), city.GetPopulation(), Raw(growth.GetFood()), growth.GetHousing(),
        growth.GetAmenities(), growth.GetAmenitiesNeeded(), static_cast<int>(growth.GetHappiness()),
        Raw(city.GetCulturalIdentity().GetLoyalty()), static_cast<int>(city.GetReligion().GetMajorityReligion()));
    Add(line, " builds %u progress %d yields", queue.GetCurrentProductionTypeHash(), Raw(queue.GetCurrentBuildProgress()));
    for (int i = 0; i < 6; ++i) Add(line, " %d", Raw(city.GetYield(YieldTypes(i))));
    const auto& buildings = city.GetBuildings();
    const auto count = Definitions::GetBuildingDefinitions().GetCount();
    AddList(line, " buildings", count, [&](int i) { return buildings.HasBuilding(BuildingTypes(i)); });
    AddList(line, " pillaged", count,
            [&](int i) { return buildings.HasBuilding(BuildingTypes(i)) && buildings.IsPillaged(BuildingTypes(i)); });
    write(line.c_str());
}

void WriteDistrict(int owner, const District::Instance& district, WriteLine write) {
    std::string line;
    Add(line, "district %d %u type %d at %d %d complete %d pillaged %d damage %d %d", owner, district.GetID(),
        static_cast<int>(district.GetType()), district.GetX(), district.GetY(), district.IsComplete(), district.IsPillaged(),
        district.GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER), district.GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    write(line.c_str());
}

void WriteUnit(int owner, const Unit::Instance& unit, WriteLine write) {
    const auto& experience = unit.GetExperience();
    std::string line;
    Add(line, "unit %d %u type %d at %d %d damage %d moves %d experience %d level %d charges %d formation %d fortified %d", owner,
        unit.GetID(), static_cast<int>(unit.GetType()), unit.GetX(), unit.GetY(), unit.GetDamage(), Raw(unit.GetMovesRemaining()),
        experience.GetExperiencePoints(), experience.GetLevel(), unit.GetBuildCharges(),
        static_cast<int>(unit.GetMilitaryFormation()), unit.GetFortifyTurns());
    AddList(line, " promotions", Definitions::GetUnitPromotionDefinitions().GetCount(),
            [&](int i) { return experience.HasPromotion(UnitPromotionTypes(i)); });
    write(line.c_str());
}

} // namespace

void State::WriteTiles() {
    const auto& map = *Context::Globals::GetMap();
    m_tiles.resize(static_cast<std::size_t>(map.GetPlotCount()));
    for (int i = 0; i < static_cast<int>(m_tiles.size()); ++i) {
        const auto& plot = *map.GetPlot(i);
        std::string line;
        Add(line, "tile %d owner %d terrain %d feature %d resource %d %d improvement %d pillaged %d route %d pillaged %d district %d appeal %d",
            i, static_cast<int>(plot.GetOwner()), static_cast<int>(plot.GetTerrainType()), static_cast<int>(plot.GetFeatureType()),
            static_cast<int>(plot.GetResourceType()), plot.GetResourceCount(), static_cast<int>(plot.GetImprovementType()),
            plot.IsImprovementPillaged(), static_cast<int>(plot.GetRouteType()), plot.IsRoutePillaged(),
            static_cast<int>(plot.GetDistrictType()), plot.GetAppeal());
        if (line == m_tiles[i]) continue;
        m_write(line.c_str());
        m_tiles[i] = line;
    }
}

void State::Write() {
    const auto& random = Context::Globals::GetGame()->GetSyncRandom();
    std::string line;
    Add(line, "state seed %u draws %u", static_cast<unsigned>(random.GetSeed()), random.GetCallCount());
    m_write(line.c_str());
    for (const auto* player : Context::Globals::GetPlayerManager().GetAlive()) {
        const int id = static_cast<int>(player->GetID());
        WritePlayer(*player, m_write);
        for (const auto& city : player->GetCities()) WriteCity(id, city, m_write);
        for (const auto& district : player->GetDistricts().GetList()) WriteDistrict(id, district, m_write);
        for (const auto& unit : player->GetUnits()) WriteUnit(id, unit, m_write);
    }
    WriteTiles();
}

} // namespace Play
