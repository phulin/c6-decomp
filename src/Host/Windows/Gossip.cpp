#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.parts/Stats.auto.inl"

namespace GameCore::Game::Gossip {

#define DESCRIPTION(DataType, Event) \
    template<> bool OccurrenceInstance<DataType, GossipTypes::GOSSIP_##Event>::GetDescription( \
        Localization::String& text, const Player::Instance& player, Localization::String& civ) const

static const char* CityName(const Player::Instance& owner, IDType id) {
    const auto* city = owner.GetCities().Find(id);
    return city ? city->GetName() : "LOC_GOSSIP_LOST_CITY";
}

static bool DescribeAgenda(const AgendaData& data, Localization::String& text, const char* key) {
    const auto& leaders = Definitions::GetLeaderDefinitions();
    const auto* first = leaders.Find(static_cast<uint>(data.eAgendaLeader));
    const auto* second = leaders.Find(static_cast<uint>(data.eOtherLeader));
    const auto* modifier = Diplomacy::Manager::GetKeyName(data.uiModifierHash);
    const auto* agenda = Rules::Players::Get().GetAgendaName(modifier);
    if (!first || !second || !modifier || !agenda) return false;
    text = Localization::Lookup(key);
    text << first->GetName() << second->GetName() << agenda;
    return true;
}

DESCRIPTION(AgendaData, AGENDA_KUDOS) {
    return DescribeAgenda(data, text, "LOC_GOSSIP_AGENDA_KUDOS");
}

DESCRIPTION(AgendaData, AGENDA_WARNING) {
    return DescribeAgenda(data, text, "LOC_GOSSIP_AGENDA_WARNING");
}

DESCRIPTION(ConquerCityData, CONQUER_CITY) {
    const auto* city = player.GetCities().Find(data.newCityID);
    const char* name = city ? city->GetName() : "LOC_GOSSIP_LOST_CITY";
    if (city && city->IsOriginalCapital()) {
        const char* adjective = Context::Globals::GetPlayer(data.eOldOwner).GetCivilizationAdjective();
        text = Localization::Lookup("LOC_GOSSIP_CONQUER_CAPITAL_CITY");
        text << civ << adjective;
    } else {
        text = Localization::Lookup("LOC_GOSSIP_CONQUER_CITY");
        text << civ << name;
    }
    return true;
}

DESCRIPTION(ConquerCityData, CITY_LIBERATED) {
    const auto& owner = Context::Globals::GetPlayer(data.eOldOwner);
    const char* name = CityName(owner, data.newCityID);
    text = Localization::Lookup("LOC_GOSSIP_CITY_LIBERATED");
    text << civ << name << owner.GetConfiguration().GetCivilizationShortDescription();
    return true;
}

static bool DescribeAttack(PlayerTypes other, Localization::String& text, Localization::String& civ,
                           const char* key) {
    const auto& config = Context::Globals::GetContext()->GetConfiguration();
    const auto& definitions = Definitions::GetCivilizationDefinitions();
    const auto type = config.GetPlayerConfiguration(static_cast<uint>(other)).GetCivilizationTypeID();
    const auto* info = definitions.Find(static_cast<uint>(type));
    if (!info) return false;
    text = Localization::Lookup(key);
    text << civ << info->GetName();
    return true;
}

DESCRIPTION(OtherPlayerData, WAR_PREPARATION) {
    return DescribeAttack(data.eOtherPlayer, text, civ, "LOC_GOSSIP_WAR_PREPARATION");
}

DESCRIPTION(OtherPlayerData, ATTACK_LAUNCHED) {
    return DescribeAttack(data.eOtherPlayer, text, civ, "LOC_GOSSIP_LAUNCHING_ATTACK");
}

DESCRIPTION(OtherPlayerData, TRADE_RENEGE) {
    const auto& other = Context::Globals::GetPlayer(data.eOtherPlayer);
    text = Localization::Lookup("LOC_GOSSIP_TRADE_DEAL");
    text << civ << other.GetConfiguration().GetCivilizationShortDescription();
    return true;
}

DESCRIPTION(PlayerReligionData, FOUND_RELIGION) {
    const auto* religion = Religion::Get().GetReligionCreatedByPlayer(player.GetID());
    const auto* def = religion ? Definitions::GetReligionDefinitions().At(static_cast<uint>(religion->m_eReligion)) : nullptr;
    const char* name = def && def->IsRequiresCustomName() ? religion->m_szCustomName.c_str()
                                                         : Types::GetDisplayName(data.eReligion);
    text = Localization::Lookup("LOC_GOSSIP_FOUND_RELIGION");
    text << civ << name;
    return true;
}

DESCRIPTION(PlayerReligionData, NEW_RELIGIOUS_MAJORITY) {
    if (data.eReligion == ReligionTypes(-1) || !Context::Globals::GetGame()) return false;
    const auto* religion = Religion::Get().GetReligion(data.eReligion);
    if (!religion) return false;
    const auto name = religion->GetName();
    text = Localization::Lookup("LOC_GOSSIP_NEW_RELIGIOUS_MAJORITY");
    text << civ << name.c_str();
    return true;
}

DESCRIPTION(PlotData, NATIONAL_PARK_CREATED) {
    auto name = NationalParks::Get().GetNationalParkName(data.kCoord);
    text = Localization::Lookup("LOC_GOSSIP_NATIONAL_PARK_CREATED");
    text << civ << name;
    return true;
}

DESCRIPTION(PlotData, BEACH_RESORT_CREATED) {
    const char* name = "LOC_GOSSIP_LOST_CITY";
    if (Context::Globals::GetMap()->GetPlot(data.kCoord)) {
        const auto& attributes = City::CManager::GetAttributes(data.kCoord);
        const auto* city = City::CManager::GetCity(attributes.GetOwningCity());
        if (city) name = city->GetName();
    }
    text = Localization::Lookup("LOC_GOSSIP_BEACH_RESORT_CREATED");
    text << civ << name;
    return true;
}

DESCRIPTION(PolicyData, POLICY_ENACTED) {
    const auto& policies = Definitions::GetPolicyDefinitions();
    const auto& slots = Definitions::GetGovernmentSlotDefinitions();
    const auto* policy = policies.At(static_cast<uint>(data.ePolicy));
    if (!policy) return false;
    const auto* slot = slots.At(policy->GetSlotReference()->GetCollectionIndex());
    const char* slotName = slot->GetName();
    const char* name = policy->GetName();
    text = Localization::Lookup("LOC_GOSSIP_POLICY_ENACTED");
    text << civ << slotName << name;
    return true;
}

#define DEFINITION_DESCRIPTION(DataType, Event, Collection, Field) \
    DESCRIPTION(DataType, Event) { \
        const auto* info = Definitions::Collection().At(static_cast<uint>(data.Field)); \
        if (!info) return false; \
        const char* name = info->GetName(); \
        text = Localization::Lookup("LOC_GOSSIP_" #Event); \
        text << civ << name; \
        return true; \
    }

DEFINITION_DESCRIPTION(ProjectData, PROJECT_STARTED, GetProjectDefinitions, eProject)
DEFINITION_DESCRIPTION(ProjectData, SPACE_RACE_PROJECT_COMPLETED, GetProjectDefinitions, eProject)
DEFINITION_DESCRIPTION(RandomEventData, RANDOM_EVENT, GetRandomEventDefinitions, eEvent)
#undef DEFINITION_DESCRIPTION

DESCRIPTION(RockConcertData, ROCK_CONCERT) {
    const auto* result = Definitions::GetUnit_RockbandResult_XP2Definitions().At(static_cast<uint>(data.eResult));
    if (!result) return false;
    const auto* city = CityName(player, data.cityID);
    text = Localization::Lookup("LOC_GOSSIP_ROCK_CONCERT");
    text << city << result->GetName() << data.szBandName.c_str();
    return true;
}

#define SPY_DESCRIPTION(Event) \
    DESCRIPTION(SpyData, Event) { \
        const char* city = CityName(player, data.cityID); \
        if (data.bDetected) { \
            text = Localization::Lookup("LOC_GOSSIP_" #Event "_DETECTED"); \
            text << civ << city; \
            text << Context::Globals::GetPlayer(data.eSpyPlayer).GetConfiguration().GetCivilizationShortDescription(); \
        } else { \
            text = Localization::Lookup("LOC_GOSSIP_" #Event "_UNDETECTED"); \
            text << civ << city; \
        } \
        return true; \
    }

SPY_DESCRIPTION(SPY_FOMENT_UNREST)
SPY_DESCRIPTION(SPY_NEUTRALIZE_GOVERNOR)
#undef SPY_DESCRIPTION

DESCRIPTION(SpyData, SPY_CAPTURED) {
    const char* city = CityName(player, data.cityID);
    text = Localization::Lookup("LOC_GOSSIP_SPY_CAPTURED");
    text << civ << city << Context::Globals::GetPlayer(data.eSpyPlayer).GetConfiguration().GetCivilizationShortDescription();
    return true;
}

DESCRIPTION(StrategyData, VICTORY_STRATEGY_CHANGED) {
    const auto* strategy = Definitions::GetStrategyDefinitions().At(data.iStrategy);
    if (!strategy || !strategy->GetVictoryReference()) return false;
    const char* name = strategy->GetVictoryReference()->GetName();
    text = Localization::Lookup(data.bStarted ? "LOC_GOSSIP_START_VICTORY_STRATEGY" : "LOC_GOSSIP_STOP_VICTORY_STRATEGY");
    text << civ << name;
    return true;
}

DESCRIPTION(UnitData, TRAIN_UNIT) {
    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(data.eUnit));
    if (!unit) return false;
    const char* name = unit->GetName();
    text = Localization::Lookup(unit->GetTraitType() ? "LOC_GOSSIP_TRAIN_UNIQUE_UNIT" : "LOC_GOSSIP_TRAIN_UNIT");
    text << civ << name;
    return true;
}

DESCRIPTION(UnitImprovementBuildingData, PILLAGE) {
    const char* unit = Types::GetDisplayName(data.eUnit);
    const char* target = data.eImprovement != ImprovementTypes(-1) ? Types::GetDisplayName(data.eImprovement) :
                         data.eBuilding != BuildingTypes(-1) ? Types::GetDisplayName(data.eBuilding) :
                         Types::GetDisplayName(data.eDistrict);
    text = Localization::Lookup("LOC_GOSSIP_PILLAGE");
    text << civ << target << unit;
    return true;
}

DESCRIPTION(WMDData, WMD_BUILT) {
    text = Localization::Lookup("LOC_GOSSIP_WMD_BUILT");
    text << civ << data.count;
    return true;
}

DESCRIPTION(UnitData, WMD_STRIKE) {
    const int index = static_cast<int>(data.eUnit);
    const auto* wmd = Definitions::GetWMDDefinitions().At(index <= 1 ? index : 0);
    text = Localization::Lookup("LOC_GOSSIP_WMD_STRIKE");
    text << civ << wmd->GetName();
    return true;
}

DESCRIPTION(WMDStrikeData, WMD_CITY_STRIKE) {
    const auto* wmd = Definitions::GetWMDDefinitions().At(data.eWMD);
    text = Localization::Lookup("LOC_GOSSIP_WMD_STRIKE");
    text << civ << wmd->GetName();
    return true;
}
#undef DESCRIPTION

// Despite its name this event updates the viewing player's known weapon count.
template<>
void OccurrenceInstance<WMDData, GossipTypes::GOSSIP_WMD_BUILT>::SendGossipToAi(Player::Instance& player) const {
    auto& builder = Context::Globals::EditPlayer(m_eViewedPlayer);
    player.EditStats().OnPlayerBuiltWMD(&builder, data.count);
}

} // namespace GameCore::Game::Gossip
