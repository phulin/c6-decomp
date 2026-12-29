#pragma once

#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"

namespace GameCore::Game::Gossip {

#define GOSSIP_DESCRIPTION(DataType, Event) \
    template<> bool OccurrenceInstance<DataType, GossipTypes::GOSSIP_##Event>::GetDescription( \
        Localization::String& text, const Player::Instance& player, Localization::String& civ) const

#define NAMED_GOSSIP(DataType, Event, Field) \
    GOSSIP_DESCRIPTION(DataType, Event) { \
        const char* name = Types::GetDisplayName(data.Field); \
        text = Localization::Lookup("LOC_GOSSIP_" #Event); \
        text << civ << name; \
        return true; \
    }

NAMED_GOSSIP(AnarchyData, ANARCHY_BEGINS, eNewGov)
NAMED_GOSSIP(ArtifactData, ARTIFACT_EXTRACTED, eGreatWork)
NAMED_GOSSIP(ArtifactData, RELIC_RECEIVED, eGreatWork)
NAMED_GOSSIP(GovernmentData, CHANGE_GOVERNMENT, eGovernment)
NAMED_GOSSIP(PlayerFeatureData, FIND_NATURAL_WONDER, eFeature)
NAMED_GOSSIP(PlayerReligionData, INQUISITION_LAUNCHED, eReligion)
NAMED_GOSSIP(PlayerTechData, RESEARCH_TECH, eTech)
NAMED_GOSSIP(UnitData, TRAIN_SETTLER, eUnit)
#undef NAMED_GOSSIP

GOSSIP_DESCRIPTION(PlayerCivicData, CULTUREVATE_CIVIC) {
    const char* name = Types::GetDisplayName(data.eCivic);
    text = Localization::Lookup("LOC_GOSSIP_CULTURVATE_CIVIC");
    text << civ << name;
    return true;
}

GOSSIP_DESCRIPTION(PlayerBeliefData, CREATE_PANTHEON) {
    const char* name = Types::GetDisplayName(data.eBelief);
    text = Localization::Lookup("LOC_GOSSIP_CREATE_PANTHEON");
    text << civ << (name ? name : "");
    return true;
}

GOSSIP_DESCRIPTION(PlayerEraData, ERA_CHANGED) {
    const char* oldEra = Types::GetDisplayName(data.eOldEra);
    const char* newEra = Types::GetDisplayName(data.eNewEra);
    text = Localization::Lookup("LOC_GOSSIP_ERA_CHANGED");
    text << civ << oldEra << newEra;
    return true;
}

GOSSIP_DESCRIPTION(GreatPersonData, GREATPERSON_CREATED) {
    const char* unit = Types::GetDisplayName(data.eUnitType);
    const char* person = Types::GetDisplayName(data.eGreatPersonIndividualType);
    text = Localization::Lookup("LOC_GOSSIP_GREATPERSON_CREATED");
    text << civ << unit << person;
    return true;
}

GOSSIP_DESCRIPTION(UnitImprovementData, CLEAR_CAMP) {
    const char* improvement = Types::GetDisplayName(data.eImprovement);
    const char* unit = Types::GetDisplayName(data.eUnit);
    if (!unit) return false;
    text = Localization::Lookup("LOC_GOSSIP_CLEAR_CAMP");
    text << civ << unit << improvement;
    return true;
}

GOSSIP_DESCRIPTION(UnitPromotionData, LAND_UNIT_LEVEL) {
    const char* promotion = Types::GetDisplayName(data.ePromotion);
    const char* unit = Types::GetDisplayName(data.eUnit);
    text = Localization::Lookup("LOC_GOSSIP_LAND_UNIT_LEVEL");
    text << civ << unit << promotion;
    return true;
}

GOSSIP_DESCRIPTION(UnitPromotionData, NAVAL_UNIT_LEVEL) {
    const char* promotion = Types::GetDisplayName(data.ePromotion);
    const char* unit = Types::GetDisplayName(data.eUnit);
    text = Localization::Lookup("LOC_GOSSIP_NAVAL_UNIT_LEVEL");
    text << civ << unit << promotion;
    return true;
}

#define PLAYER_GOSSIP(DataType, Event, Field) \
    GOSSIP_DESCRIPTION(DataType, Event) { \
        const auto& other = Context::Globals::GetPlayer(data.Field); \
        text = Localization::Lookup("LOC_GOSSIP_" #Event); \
        text << civ << other.GetConfiguration().GetCivilizationShortDescription(); \
        return true; \
    }

PLAYER_GOSSIP(CityStateData, CITY_STATE_INFLUENCE, eCityState)
PLAYER_GOSSIP(OtherPlayerData, TRADE_DEAL, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, DENOUNCED, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, ALLIED, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, DELEGATION, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, DECLARED_FRIENDSHIP, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, RESEARCH_AGREEMENT, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, CITY_RAZED, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, RECEIVE_DOW, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, MAKE_DOW, eOtherPlayer)
PLAYER_GOSSIP(OtherPlayerData, EMBASSY, eOtherPlayer)
#undef PLAYER_GOSSIP

static const char* GossipCityName(const Player::Instance& player, IDType id) {
    const auto* city = player.GetCities().Find(id);
    return city ? city->GetName() : "LOC_GOSSIP_LOST_CITY";
}

#define CITY_GOSSIP(Event) \
    GOSSIP_DESCRIPTION(CityData, Event) { \
        const char* city = GossipCityName(player, data.cityID); \
        text = Localization::Lookup("LOC_GOSSIP_" #Event); \
        text << civ << city; \
        return true; \
    }

CITY_GOSSIP(BARBARIAN_RAID_STARTED)
CITY_GOSSIP(BARBARIAN_INVASION_STARTED)
CITY_GOSSIP(FOUND_CITY)
CITY_GOSSIP(POWERED_CITY)
#undef CITY_GOSSIP

GOSSIP_DESCRIPTION(CityData, CITY_BESIEGED) {
    const char* city = GossipCityName(player, data.cityID);
    text = Localization::Lookup("LOC_GOSSIP_CITY_BESIEGED");
    text << city;
    return true;
}

GOSSIP_DESCRIPTION(CityBuildingData, WONDER_STARTED) {
    const char* building = Types::GetDisplayName(data.eBuilding);
    const auto* city = player.GetCities().Find(data.cityID);
    const char* name = "LOC_GOSSIP_LOST_CITY";
    if (city) name = city->GetName();
    text = Localization::Lookup("LOC_GOSSIP_WONDER_STARTED");
    text << civ << name << building;
    return true;
}

GOSSIP_DESCRIPTION(CityBuildingData, CONSTRUCT_BUILDING) {
    const char* building = Types::GetDisplayName(data.eBuilding);
    const auto* instance = player.GetCities().Find(data.cityID);
    const char* city = instance ? instance->GetName() : "LOC_GOSSIP_LOST_CITY";
    text = Localization::Lookup("LOC_GOSSIP_CONSTRUCT_BUILDING");
    text << civ << building << city;
    return true;
}

GOSSIP_DESCRIPTION(CityDistrictData, CONSTRUCT_DISTRICT) {
    const char* district = Types::GetDisplayName(data.eDistrict);
    const auto* instance = player.GetCities().Find(data.cityID);
    const char* city = instance ? instance->GetName() : "LOC_GOSSIP_LOST_CITY";
    text = Localization::Lookup("LOC_GOSSIP_CONSTRUCT_DISTRICT");
    text << civ << district << city;
    return true;
}

#define SPY_GOSSIP(Event, Key) \
    GOSSIP_DESCRIPTION(SpyData, Event) { \
        const char* city = GossipCityName(player, data.cityID); \
        if (data.bDetected) { \
            text = Localization::Lookup("LOC_GOSSIP_" #Key "_DETECTED"); \
            text << civ << city; \
            text << Context::Globals::GetPlayer(data.eSpyPlayer).GetConfiguration().GetCivilizationShortDescription(); \
        } else { \
            text = Localization::Lookup("LOC_GOSSIP_" #Key "_UNDETECTED"); \
            text << civ << city; \
        } \
        return true; \
    }

SPY_GOSSIP(SPY_SIPHON_FUNDS, SPY_SIPHON_FUNDS)
SPY_GOSSIP(SPY_DISRUPT_ROCKETRY, SPY_DISRUPT_ROCKETRY)
SPY_GOSSIP(SPY_SABOTAGE_PRODUCTION, SPY_SABOTAGE_PRODUCTION)
SPY_GOSSIP(SPY_STEAL_TECH_BOOST, SPY_STEAL_TECH_BOOST)
SPY_GOSSIP(SPY_BREACH_DAM, SPY_DAM_BREACHED)
SPY_GOSSIP(SPY_RECRUIT_PARTISANS, SPY_RECRUIT_PARTISANS)
SPY_GOSSIP(SPY_GREAT_WORK_HEIST, SPY_GREAT_WORK_HEIST)
#undef SPY_GOSSIP
#undef GOSSIP_DESCRIPTION

} // namespace GameCore::Game::Gossip
