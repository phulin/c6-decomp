#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/City/Transfer.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc84a0
void InitializeIndices() {
    auto& indices = Context::Globals::GetGame()->GetGlobalAi().indices;
    const auto resolve = []<class T>(T& index, const char* name) {
        index = Types::GetIndex(static_cast<T>(Utilities::MakeHash(name)));
    };

    auto& pseudo_yields = indices.pseudo_yields;
    resolve(pseudo_yields.PSEUDOYIELD_CLEAR_BANDIT_CAMPS, "PSEUDOYIELD_CLEAR_BANDIT_CAMPS");
    resolve(pseudo_yields.PSEUDOYIELD_CITY_BASE, "PSEUDOYIELD_CITY_BASE");
    resolve(pseudo_yields.PSEUDOYIELD_CITY_DEFENSES, "PSEUDOYIELD_CITY_DEFENSES");
    resolve(pseudo_yields.PSEUDOYIELD_CITY_DEFENDING_UNITS, "PSEUDOYIELD_CITY_DEFENDING_UNITS");
    resolve(pseudo_yields.PSEUDOYIELD_CITY_ORIGINAL_CAPITAL, "PSEUDOYIELD_CITY_ORIGINAL_CAPITAL");
    resolve(pseudo_yields.PSEUDOYIELD_CITY_POPULATION, "PSEUDOYIELD_CITY_POPULATION");
    resolve(pseudo_yields.PSEUDOYIELD_DIPLOMATIC_FAVOR, "PSEUDOYIELD_DIPLOMATIC_FAVOR");
    resolve(pseudo_yields.PSEUDOYIELD_DIPLOMATIC_GRIEVANCE, "PSEUDOYIELD_DIPLOMATIC_GRIEVANCE");
    resolve(pseudo_yields.PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT, "PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT");
    resolve(pseudo_yields.PSEUDOYIELD_GOLDENAGE_POINT, "PSEUDOYIELD_GOLDENAGE_POINT");
    resolve(pseudo_yields.PSEUDOYIELD_GOVERNOR, "PSEUDOYIELD_GOVERNOR");
    resolve(pseudo_yields.PSEUDOYIELD_GPP_GENERAL, "PSEUDOYIELD_GPP_GENERAL");
    resolve(pseudo_yields.PSEUDOYIELD_GPP_ADMIRAL, "PSEUDOYIELD_GPP_ADMIRAL");
    resolve(pseudo_yields.PSEUDOYIELD_GPP_ENGINEER, "PSEUDOYIELD_GPP_ENGINEER");
    resolve(pseudo_yields.PSEUDOYIELD_GPP_MERCHANT, "PSEUDOYIELD_GPP_MERCHANT");
    resolve(pseudo_yields.PSEUDOYIELD_GPP_PROPHET, "PSEUDOYIELD_GPP_PROPHET");
    resolve(pseudo_yields.PSEUDOYIELD_GPP_SCIENTIST, "PSEUDOYIELD_GPP_SCIENTIST");
    resolve(pseudo_yields.PSEUDOYIELD_GPP_WRITER, "PSEUDOYIELD_GPP_WRITER");
    resolve(pseudo_yields.PSEUDOYIELD_GPP_ARTIST, "PSEUDOYIELD_GPP_ARTIST");
    resolve(pseudo_yields.PSEUDOYIELD_GPP_MUSICIAN, "PSEUDOYIELD_GPP_MUSICIAN");
    resolve(pseudo_yields.PSEUDOYIELD_HAPPINESS, "PSEUDOYIELD_HAPPINESS");
    resolve(pseudo_yields.PSEUDOYIELD_INFLUENCE, "PSEUDOYIELD_INFLUENCE");
    resolve(pseudo_yields.PSEUDOYIELD_IMPROVEMENT, "PSEUDOYIELD_IMPROVEMENT");
    resolve(pseudo_yields.PSEUDOYIELD_ENVIRONMENT, "PSEUDOYIELD_ENVIRONMENT");
    resolve(pseudo_yields.PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE, "PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE");
    resolve(pseudo_yields.PSEUDOYIELD_UNIT_ARCHAEOLOGIST, "PSEUDOYIELD_UNIT_ARCHAEOLOGIST");
    resolve(pseudo_yields.PSEUDOYIELD_UNIT_COMBAT, "PSEUDOYIELD_UNIT_COMBAT");
    resolve(pseudo_yields.PSEUDOYIELD_UNIT_NAVAL_COMBAT, "PSEUDOYIELD_UNIT_NAVAL_COMBAT");
    resolve(pseudo_yields.PSEUDOYIELD_UNIT_AIR_COMBAT, "PSEUDOYIELD_UNIT_AIR_COMBAT");
    resolve(pseudo_yields.PSEUDOYIELD_UNIT_EXPLORER, "PSEUDOYIELD_UNIT_EXPLORER");
    resolve(pseudo_yields.PSEUDOYIELD_UNIT_SETTLER, "PSEUDOYIELD_UNIT_SETTLER");
    resolve(pseudo_yields.PSEUDOYIELD_UNIT_RELIGIOUS, "PSEUDOYIELD_UNIT_RELIGIOUS");
    resolve(pseudo_yields.PSEUDOYIELD_UNIT_TRADE, "PSEUDOYIELD_UNIT_TRADE");
    resolve(pseudo_yields.PSEUDOYIELD_UNIT_SPY, "PSEUDOYIELD_UNIT_SPY");
    resolve(pseudo_yields.PSEUDOYIELD_DISTRICT, "PSEUDOYIELD_DISTRICT");
    resolve(pseudo_yields.PSEUDOYIELD_WONDER, "PSEUDOYIELD_WONDER");
    resolve(pseudo_yields.PSEUDOYIELD_GREATWORK_SCULPTURE, "PSEUDOYIELD_GREATWORK_SCULPTURE");
    resolve(pseudo_yields.PSEUDOYIELD_GREATWORK_PORTRAIT, "PSEUDOYIELD_GREATWORK_PORTRAIT");
    resolve(pseudo_yields.PSEUDOYIELD_GREATWORK_LANDSCAPE, "PSEUDOYIELD_GREATWORK_LANDSCAPE");
    resolve(pseudo_yields.PSEUDOYIELD_GREATWORK_RELIGIOUS, "PSEUDOYIELD_GREATWORK_RELIGIOUS");
    resolve(pseudo_yields.PSEUDOYIELD_GREATWORK_ARTIFACT, "PSEUDOYIELD_GREATWORK_ARTIFACT");
    resolve(pseudo_yields.PSEUDOYIELD_GREATWORK_WRITING, "PSEUDOYIELD_GREATWORK_WRITING");
    resolve(pseudo_yields.PSEUDOYIELD_GREATWORK_MUSIC, "PSEUDOYIELD_GREATWORK_MUSIC");
    resolve(pseudo_yields.PSEUDOYIELD_GREATWORK_RELIC, "PSEUDOYIELD_GREATWORK_RELIC");
    resolve(pseudo_yields.PSEUDOYIELD_DIPLOMATIC_BONUS, "PSEUDOYIELD_DIPLOMATIC_BONUS");
    resolve(pseudo_yields.PSEUDOYIELD_NUCLEAR_WEAPON, "PSEUDOYIELD_NUCLEAR_WEAPON");
    resolve(pseudo_yields.PSEUDOYIELD_RESOURCE_LUXURY, "PSEUDOYIELD_RESOURCE_LUXURY");
    resolve(pseudo_yields.PSEUDOYIELD_CIVIC, "PSEUDOYIELD_CIVIC");
    resolve(pseudo_yields.PSEUDOYIELD_SPACE_RACE, "PSEUDOYIELD_SPACE_RACE");
    resolve(pseudo_yields.PSEUDOYIELD_STANDING_ARMY_NUMBER, "PSEUDOYIELD_STANDING_ARMY_NUMBER");
    resolve(pseudo_yields.PSEUDOYIELD_STANDING_ARMY_VALUE, "PSEUDOYIELD_STANDING_ARMY_VALUE");
    resolve(pseudo_yields.PSEUDOYIELD_TECHNOLOGY, "PSEUDOYIELD_TECHNOLOGY");
    resolve(pseudo_yields.PSEUDOYIELD_TOURISM, "PSEUDOYIELD_TOURISM");

    resolve(indices.UNIT_BUILDER, "UNIT_BUILDER");

    auto& events = indices.events;
    resolve(events.AI_EVENT_GAIN_TECH, "AI_EVENT_GAIN_TECH");
    resolve(events.AI_EVENT_GAIN_CIVIC, "AI_EVENT_GAIN_civic");
    resolve(events.AI_EVENT_UNIT_CAPTURED, "AI_EVENT_UNIT_CAPTURED");
    resolve(events.AI_EVENT_DESIRE_SETTLE, "AI_EVENT_DESIRE_SETTLE");
    resolve(events.AI_EVENT_MANAGE_GREAT_PERSON, "AI_EVENT_GREAT_PERSON_GAINED");
    resolve(events.AI_EVENT_MANAGE_SPY, "AI_EVENT_MANAGE_SPY");
    resolve(events.AI_EVENT_MANAGE_ARCHAEOLOGIST, "AI_EVENT_MANAGE_ARCHAEOLOGIST");
    resolve(events.AI_EVENT_NEEDS_RAILROAD, "AI_EVENT_NEEDS_RAILROAD");
    resolve(events.AI_EVENT_RELIGIOUS_CITY_CONVERTED, "AI_EVENT_RELIGIOUS_CITY_CONVERTED");
    resolve(events.AI_EVENT_FOUNDED_RELIGION, "AI_EVENT_FOUNDED_RELIGION");

    auto& settlement = indices.settlement;
    resolve(settlement.NEAREST_ENEMY_CITY, "Nearest Enemy City");
    resolve(settlement.NEAREST_FRIENDLY_CITY, "Nearest Friendly City");
    resolve(settlement.NEW_RESOURCES, "New Resources");
    resolve(settlement.YIELD_INNER, "Inner Ring Yield");
    resolve(settlement.YIELD_TOTAL, "Total Yield");
    resolve(settlement.COAST, "Coastal");
    resolve(settlement.FRESH_WATER, "Fresh Water");
    resolve(settlement.SPECIFIC_RESOURCE, "Specific Resource");
    resolve(settlement.SPECIFIC_FEATURE, "Specific Feature");
    resolve(settlement.RESOURCE_CLASS, "Resource Class");
    resolve(settlement.FOREIGN_CONTINENT, "Foreign Continent");
    resolve(settlement.CULTURAL_PRESSURE, "Cultural Pressure");

    resolve(settlement.SETTLEMENT_MIN_VALUE_NEEDED, "SETTLEMENT_MIN_VALUE_NEEDED");
    resolve(settlement.SETTLEMENT_ADDITIONAL_VALUE_PER_CITY, "SETTLEMENT_ADDITIONAL_VALUE_PER_CITY");
    resolve(settlement.SETTLEMENT_DECAY_TURNS, "SETTLEMENT_DECAY_TURNS");
    resolve(settlement.SETTLEMENT_DECAY_AMOUNT, "SETTLEMENT_DECAY_AMOUNT");
    resolve(settlement.SETTLEMENT_CITY_MINIMUM_VALUE, "SETTLEMENT_CITY_MINIMUM_VALUE");
    resolve(settlement.SETTLEMENT_CITY_VALUE_MULTIPLIER, "SETTLEMENT_CITY_VALUE_MULTIPLIER");

    auto& tactics = indices.tactics;
    resolve(tactics.MOVE_FIRST_TURN_SETTLER, "First Turn Settler");
    resolve(tactics.MOVE_TO_SAFETY, "Move to Safety");
    resolve(tactics.MOVE_EXPLORE, "Explore Land");
    resolve(tactics.MOVE_END_TURN, "End Turn");
    resolve(tactics.MOVE_ATTACK_HIGH_PRIORITY, "Attack High Priority");
    resolve(tactics.MOVE_ATTACK_MEDIUM_PRIORITY, "Attack Medium Priority");
    resolve(tactics.MOVE_ATTACK_LOW_PRIORITY, "Attack Low Priority");
    resolve(tactics.MOVE_ATTACK_CIVILIANS, "Attack Civilians");
    resolve(tactics.MOVE_ATTACK_ENEMY_DISTRICT, "Attack District");
    resolve(tactics.MOVE_ATTACK_LEADER_FORMATION, "Leader Formation");
    resolve(tactics.MOVE_ATTACK_SUPPORT_FORMATION, "Support Formation");
    resolve(tactics.MOVE_BUILDER_OUTSIDE_RING, "Builder Outside Ring");
    resolve(tactics.MOVE_DEFEND_CAMP, "Defend Camps");
    resolve(tactics.MOVE_ATTACK_CAMP, "Attack Camps");
    resolve(tactics.MOVE_HEAL, "Heal");
    resolve(tactics.MOVE_MAKE_MILITARY_FORMATION, "Make Military Formation");
    resolve(tactics.MOVE_CHASE_TARGET, "Chase Target");
    resolve(tactics.MOVE_WANDER, "Wander");
    resolve(tactics.MOVE_PILLAGE_IMPROVEMENT, "Pillage Improvement");
    resolve(tactics.MOVE_PILLAGE_DISTRICT, "Pillage District");
    resolve(tactics.MOVE_PLUNDER_TRADER, "Plunder Trader");
    resolve(tactics.MOVE_GATHER_GOODY_HUT, "Gather Goody Hut");
    resolve(tactics.MOVE_GREAT_PERSON, "Great Person Move");
    resolve(tactics.MOVE_PROMOTE_UNIT, "Promotion");
    resolve(tactics.MOVE_ROCKBAND, "Rock Band Move");
    resolve(tactics.MOVE_MISSIONARIES, "Missionary Move");
    resolve(tactics.MOVE_WANDER_NEAR_CAMP, "Wander Near Camp");
    resolve(tactics.MOVE_RELIGIOUS_COMBAT, "Religious Combat");
    resolve(tactics.MOVE_RELIGIOUS_HEAL, "Charge Heal");
    resolve(tactics.MOVE_WANDER_NEAR_CITY, "Wander Near City");
    resolve(tactics.MOVE_COASTAL_RAID, "Coastal Raid");
    resolve(tactics.MOVE_FOUND_NATIONAL_PARK, "Found Park");
    resolve(tactics.MOVE_AIR_DEPLOY, "Air Deploy");
    resolve(tactics.MOVE_AIR_ASSAULT, "Air Assault");
    resolve(tactics.MOVE_AIR_REBASE, "Air Rebase");
    resolve(tactics.MOVE_BARBARIAN_RAMPAGE, "Barbarian Rampage");
    resolve(tactics.MOVE_ZOMBIE_HORDE, "Zombie Horde Attack");

    resolve(tactics.DEFAULT_LAND_SCOUTS, "DEFAULT_LAND_SCOUTS");
    resolve(tactics.DEFAULT_NAVAL_SCOUTS, "DEFAULT_NAVAL_SCOUTS");
    resolve(tactics.LAND_SCOUTS_PER_PRIMARY_REGION, "LAND_SCOUTS_PER_PRIMARY_REGION");
    resolve(tactics.LAND_SCOUTS_PER_SECONDARY_REGION, "LAND_SCOUTS_PER_SECONDARY_REGION");
    resolve(tactics.NAVAL_SCOUTS_FOR_WORLD_EXPLORATION, "NAVAL_SCOUTS_FOR_WORLD_EXPLORATION");

    resolve(tactics.TARGET_MY_CITY, "TARGET_FRIENDLY_CITY");
    resolve(tactics.TARGET_ENEMY_COMBAT_DISTRICT, "TARGET_ENEMY_COMBAT_DISTRICT");
    resolve(tactics.TARGET_ENEMY_PASSIVE_DISTRICT, "TARGET_ENEMY_PASSIVE_DISTRICT");
    resolve(tactics.TARGET_NEUTRAL_CITY, "TARGET_NEUTRAL_CITY");
    resolve(tactics.TARGET_BARBARIAN_CAMP, "TARGET_BARBARIAN_CAMP");
    resolve(tactics.TARGET_NEUTRAL_CIVILIAN, "TARGET_NEUTRAL_CIVILIAN_UNIT");
    resolve(tactics.TARGET_RELIGIOUS_UNIT, "TARGET_RELIGIOUS_CIVILIAN");
    resolve(tactics.TARGET_TRADER, "TARGET_TRADER");
    resolve(tactics.TARGET_CIVILIAN, "TARGET_CIVILIAN_UNIT");
    resolve(tactics.TARGET_LOW_PRIORITY_UNIT, "TARGET_LOW_PRIORITY_UNIT");
    resolve(tactics.TARGET_MEDIUM_PRIORITY_UNIT, "TARGET_MEDIUM_PRIORITY_UNIT");
    resolve(tactics.TARGET_HIGH_PRIORITY_UNIT, "TARGET_HIGH_PRIORITY_UNIT");
    resolve(tactics.TARGET_ENEMY_IMPROVEMENT, "TARGET_ENEMY_IMPROVEMENT");
    resolve(tactics.TARGET_SETTLE_LOCATION, "TARGET_SETTLE_LOCATION");
    resolve(tactics.TARGET_GOODY_HUT, "TARGET_GOODY_HUT");
    resolve(tactics.TARGET_ALLY_SUPPORT, "TARGET_ALLY_SUPPORT");
    resolve(tactics.TARGET_AIR_UNIT, "TARGET_AIR_UNIT");
    resolve(tactics.TARGET_NAVAL_SUPERIORITY, "TARGET_NAVAL_SUPERIORITY");
    resolve(tactics.TARGET_SCRIPT_SUPPLIED, "TARGET_SCRIPT_SUPPLIED");
    resolve(tactics.TARGET_DISASTER_CAPABLE, "TARGET_DISASTER_CAPABLE");

    resolve(indices.ROUTE_RAILROAD, "ROUTE_RAILROAD");
}

// Linux XP2 RVA 0x1fc9480
bool IsActive() {
    return !Simulation::Messages::IsWorldBuilderActive(Context::Globals::GetConfiguration());
}

// XP2 pending 0x20601d0
void LogIt(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes ePlayer, const char * pszMsg) {
    /* XP2 assembly
    0x20601d0: push   rbp
    0x20601d1: push   r15
    0x20601d3: push   r14
    0x20601d5: push   r12
    0x20601d7: push   rbx
    0x20601d8: sub    rsp,0x10
    0x20601dc: mov    rbp,rdx
    0x20601df: mov    r14d,esi
    0x20601e2: mov    rbx,rdi
    0x20601e5: test   rbx,rbx
    0x20601e8: je     2060261
    0x20601ea: mov    rax,QWORD PTR [rbx]
    0x20601ed: mov    rdi,rbx
    0x20601f0: call   QWORD PTR [rax+0x38]
    0x20601f3: test   al,al
    0x20601f5: je     2060261
    0x20601f7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20601fc: mov    rdi,rax
    0x20601ff: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2060204: mov    r15d,eax
    0x2060207: lea    r12,[rsp+0x8]
    0x206020c: mov    rdi,r12
    0x206020f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2060214: test   rbp,rbp
    0x2060217: lea    r8,[rip+0xd9cb34]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x206021e: cmovne r8,rbp
    0x2060222: lea    rsi,[rip+0xda3f74]        # 2e0419d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5fd>
    0x2060229: xor    eax,eax
    0x206022b: mov    rdi,r12
    0x206022e: mov    edx,r15d
    0x2060231: mov    ecx,r14d
    0x2060234: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2060239: mov    rax,QWORD PTR [rbx]
    0x206023c: mov    rbp,QWORD PTR [rax+0x10]
    0x2060240: lea    rdi,[rsp+0x8]
    0x2060245: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x206024a: mov    rcx,rax
    0x206024d: xor    eax,eax
    0x206024f: mov    rdi,rbx
    0x2060252: mov    rsi,rcx
    0x2060255: call   rbp
    0x2060257: lea    rdi,[rsp+0x8]
    0x206025c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060261: add    rsp,0x10
    0x2060265: pop    rbx
    0x2060266: pop    r12
    0x2060268: pop    r14
    0x206026a: pop    r15
    0x206026c: pop    rbp
    0x206026d: ret
    0x206026e: mov    rbx,rax
    0x2060271: lea    rdi,[rsp+0x8]
    0x2060276: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206027b: mov    rdi,rbx
    0x206027e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20601d0);
}

// Linux XP2 RVA 0x2086db0
GameCore::FixedPoint PeaceDealValue(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto& game = *owner.game;
    const auto* diplomacy = owner.GetDiplomacy();
    const auto opponent = PlayerTypes{other.GetID()};
    const auto* state = game.player_lifecycle.diplomacy;
    const auto* emergency = state && state->emergencies ?
        state->emergencies->GetEmergency(other.GetID(), -1) : nullptr;
    const auto cityValue = [&](Player::ComponentID id) {
        const auto* known = owner.GetTargets().GetKnowledgeBase().GetKnownCity(
            Player::CityID(PlayerTypes{id.GetOwner()}, id.GetID()));
        if (!known) return FixedPoint(0);
        return ValueManager::CityValue(*known, &owner);
    };

    FixedPoint value(0);
    if (emergency && !emergency->IsComplete()) {
        bool ignoreFavored = false;
        value -= ValueManager::Value(EmergencyTypes{emergency->GetType()},
            owner.GetGrandStrategicAI().GetPlayerDiscount(), 0,
            emergency->GetTurnsRemaining(game.GetCurrentGameTurn()), owner, opponent, ignoreFavored);
    } else if (owner.GetMilitaryAI().HasActiveOperationAgainst(opponent, true, PlotCoord{}, 5)) {
        for (const auto& operation : owner.GetMilitaryAI().GetAllOperations()) {
            if (operation.GetEnemyPlayer() != opponent ||
                operation.GetTargetType() != GlobalAi::Get().indices.tactics.TARGET_ENEMY_COMBAT_DISTRICT) continue;
            const auto& plots = game.map_instance->GetImprovementYields().plots;
            const auto city = Simulation::TeleportOperations::GetOwningCity(
                plots.at(game.map->GetPlotIndex(operation.GetTargetPoint())));
            if (city.IsValid()) value -= cityValue(city);
        }
    }
    const auto countWars = [&](const auto& players, int bonus) {
        for (int player : players)
            if (player != owner.GetID() && player != other.GetID() && DiplomaticRelationsFor(owner)->IsAtWar(owner.GetID(), player))
                value += FixedPoint(bonus);
    };
    countWars(game.GetAliveMajorIDs(), 10);
    countWars(game.GetAliveMinorIDs(), 5);

    auto score = owner.GetTargets().GetKnowledgeBase().GetWarKnowledge(opponent).CurrentWarScore();
    if (emergency && !emergency->IsComplete() && score < FixedPoint(0)) score = FixedPoint(0);
    auto magnitude = score;
    if (magnitude.raw < 0) magnitude *= FixedPoint(-1);
    if (FixedPoint(50) < magnitude) value -= score;

    const int points = diplomacy->GetWarWearinessFrom(other.GetID());
    const auto& parameters = *Context::Globals::GetParameters();
    const int perLoss = parameters.WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
    const auto* cities = owner.GetCities();
    if (perLoss > 0 && points / perLoss > 0 && cities) {
        const int after = std::max(0, int(unsigned(points) -
            unsigned(parameters.WAR_WEARINESS_DECAY_PEACE_DECLARED()))) / perLoss;
        const auto addAmenities = [&](int count, int start) {
            if (count <= 0) return;
            FixedPoint best(0);
            for (const auto& [id, city] : cities->GetList())
                best = std::max(best, ValueManager::AmenityValue(owner, city, count,
                    owner.GetGrandStrategicAI().GetPlayerDiscount(), start, 75));
            value += best;
        };
        addAmenities(after, 0);
        addAmenities(points / perLoss - after, 37);
    }

    if (cities) {
        for (const auto& [id, city] : cities->GetList())
            if (Simulation::CityTransfer::GetOriginalOwner(city) == other.GetID() &&
                owner.roster->player.world.IsOccupied(city, true))
                value += cityValue(city.GetComponentID());
    }
    bool lostCity = false;
    if (const auto* theirs = other.GetCities()) {
        for (const auto& [id, city] : theirs->GetList()) {
            if (Simulation::CityTransfer::GetOriginalOwner(city) == owner.GetID() &&
                other.roster->player.world.IsOccupied(city, true)) {
                lostCity = true;
                break;
            }
        }
    }
    if (!lostCity) value = std::min(value, score < FixedPoint(0) ? magnitude : FixedPoint(0));

    const auto* stats = owner.GetStats();
    if (stats->GetOtherPlayerKnownWMDCount(other.GetID()) > 0 ||
        diplomacy->NukesUsedAgainstMe(other.GetID()) > 0) {
        if (owner.GetWMDs().GetAllWMDCounts() == 0) value += FixedPoint(1000);
        value = std::max(value, FixedPoint(0));
    } else if (owner.GetWMDs().GetAllWMDCounts() > 0 &&
               stats->GetOtherPlayerKnownWMDCount(other.GetID()) == 0) {
        value = std::min(value, FixedPoint(0));
    }
    return value;
}

} // namespace GameCore::AI
