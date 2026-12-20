#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7eb20
void Definitions::Destroy() {
    delete this;
}

// Linux XP2 RVA 0x2c7f220
uint Definitions::GetTypeCount_Yields() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetYieldDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80bf0
GameCore::Interfaces::IFeatureDefinition1 * Definitions::GetDefinition(GameCore::FeatureTypes) {
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7ec00
uint Definitions::GetTypeCount_Units() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetUnitDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7ece0
uint Definitions::GetTypeCount_Buildings() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetBuildingDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7edc0
uint Definitions::GetTypeCount_Civilizations() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetCivilizationDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7eea0
uint Definitions::GetTypeCount_Leaders() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetLeaderDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7ef80
uint Definitions::GetTypeCount_Improvements() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetImprovementDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f060
uint Definitions::GetTypeCount_Features() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetFeatureDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f140
uint Definitions::GetTypeCount_Resources() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetResourceDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f300
uint Definitions::GetTypeCount_Policies() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetPolicyDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f3e0
uint Definitions::GetTypeCount_Districts() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetDistrictDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f4c0
uint Definitions::GetTypeCount_Terrain() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetTerrainDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f5a0
uint Definitions::GetTypeCount_TerrainClass() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetTerrainClassDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f680
uint Definitions::GetTypeCount_Eras() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetEraDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f760
uint Definitions::GetTypeCount_GoodyHuts() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGoodyHutDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f840
uint Definitions::GetTypeCount_GameSpeeds() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGameSpeedDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7f920
uint Definitions::GetTypeCount_MapSizes() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetMapDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fa00
uint Definitions::GetTypeCount_Routes() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetRouteDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fae0
uint Definitions::GetTypeCount_Notifications() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetNotificationDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fbc0
uint Definitions::GetTypeCount_UnitPromotions() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetUnitPromotionDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fca0
uint Definitions::GetTypeCount_Handicaps() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetDifficultyDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fd80
uint Definitions::GetTypeCount_Victories() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetVictoryDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7fe60
uint Definitions::GetTypeCount_Agendas() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetAgendaDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c7ff40
uint Definitions::GetTypeCount_DealItems() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetDealItemDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80020
uint Definitions::GetTypeCount_Gossips() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGossipDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80100
uint Definitions::GetTypeCount_Moments() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetMomentDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c801e0
uint Definitions::GetTypeCount_WMDs() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetWMDDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c802c0
uint Definitions::GetTypeCount_Continents() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetContinentDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c803a0
uint Definitions::GetTypeCount_Governments() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGovernmentDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80480
uint Definitions::GetTypeCount_Civics() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetCivicDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80560
uint Definitions::GetTypeCount_Techs() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetTechnologyDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80640
uint Definitions::GetTypeCount_Religions() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetReligionDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80720
uint Definitions::GetTypeCount_Beliefs() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetBeliefDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80800
uint Definitions::GetTypeCount_Projects() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetProjectDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c808e0
uint Definitions::GetTypeCount_GreatPersonIndividuals() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetGreatPersonIndividualDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c809c0
uint Definitions::GetTypeCount_TurnTimers() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetTurnTimerDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80aa0
uint Definitions::GetTypeCount_RandomEvents() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetRandomEventDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80bc0
uint Definitions::GetTypeCount_UnitAbilityTypes() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetUnitAbilityDefinitions().GetCount();
}

} // namespace GameCore::Exports
