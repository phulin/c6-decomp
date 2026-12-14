#pragma once

#include "Database/Sqlite.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include <memory>
#include <stdexcept>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace Simulation::Test {

inline void loadTacticalRules(sqlite3* db, bool zombies = false) {
    using namespace GameCore::Definition;
    if (sqlite3_exec(db, R"(
        CREATE TABLE Leaders(LeaderType, InheritFrom);
        CREATE TABLE LeaderTraits(LeaderType, TraitType);
        CREATE TABLE CivilizationTraits(CivilizationType, TraitType);
        CREATE TABLE Difficulties(DifficultyType);
        CREATE TABLE AiLists(ListType, LeaderType, System, MinDifficulty, MaxDifficulty, AgendaType);
        CREATE TABLE AiFavoredItems(ListType, Item, Favored DEFAULT 1, Value DEFAULT 0, StringVal, TooltipString);
        CREATE TABLE AllowedMoves(AllowedMoveType, Value, IsHomeland, IsTactical);
        CREATE TABLE AgendaTraits(AgendaType, TraitType);
        INSERT INTO Leaders VALUES ('LEADER_MINOR_CIV_DEFAULT',NULL), ('LEADER_BARBARIAN',NULL),
            ('LEADER_FREE_CITIES',NULL);
        INSERT INTO LeaderTraits VALUES ('LEADER_MINOR_CIV_DEFAULT','MINOR_CIV_DEFAULT_TRAIT'),
            ('LEADER_BARBARIAN','TRAIT_LEADER_BARBARIAN'), ('LEADER_FREE_CITIES','TRAIT_LEADER_FREE_CITIES');
        INSERT INTO AiLists VALUES ('Minor Civ Tactical','MINOR_CIV_DEFAULT_TRAIT','Tactics',NULL,NULL,NULL),
            ('Default Barbarian','TRAIT_LEADER_BARBARIAN','Tactics',NULL,NULL,NULL),
            ('FreeCitiesTactics','TRAIT_LEADER_FREE_CITIES','Tactics',NULL,NULL,NULL);
        INSERT INTO AllowedMoves VALUES
            ('Move to Safety',1,1,1),
            ('Attack High Priority',4,0,1),
            ('Attack Medium Priority',5,0,1),
            ('Attack Low Priority',6,0,1),
            ('Attack Civilians',7,1,1),
            ('Defend Camps',8,0,1),
            ('Heal',10,0,1),
            ('Chase Target',11,0,1),
            ('Pillage Improvement',13,0,1),
            ('Pillage District',14,0,1),
            ('Promotion',17,1,1),
            ('Wander Near Camp',19,0,1),
            ('Wander Near City',21,0,1),
            ('Coastal Raid',22,0,1),
            ('Plunder Trader',23,1,1),
            ('Make Military Formation',26,1,0),
            ('Barbarian Rampage',32,0,1),
            ('Support Formation',34,0,1);
        INSERT INTO AiFavoredItems(ListType,Item) VALUES
            ('Minor Civ Tactical','Support Formation'),
            ('Minor Civ Tactical','Attack High Priority'),
            ('Minor Civ Tactical','Move to Safety'),
            ('Minor Civ Tactical','Attack Medium Priority'),
            ('Minor Civ Tactical','Attack Civilians'),
            ('Minor Civ Tactical','Promotion'),
            ('Minor Civ Tactical','Make Military Formation'),
            ('Minor Civ Tactical','Attack Low Priority'),
            ('Minor Civ Tactical','Heal'),
            ('Minor Civ Tactical','Chase Target'),
            ('Minor Civ Tactical','Wander Near City'),
            ('Default Barbarian','Barbarian Rampage'),
            ('Default Barbarian','Attack High Priority'),
            ('Default Barbarian','Defend Camps'),
            ('Default Barbarian','Attack Civilians'),
            ('Default Barbarian','Plunder Trader'),
            ('Default Barbarian','Coastal Raid'),
            ('Default Barbarian','Pillage District'),
            ('Default Barbarian','Pillage Improvement'),
            ('Default Barbarian','Attack Medium Priority'),
            ('Default Barbarian','Move to Safety'),
            ('Default Barbarian','Attack Low Priority'),
            ('Default Barbarian','Chase Target'),
            ('Default Barbarian','Wander Near Camp'),
            ('FreeCitiesTactics','Attack High Priority'),
            ('FreeCitiesTactics','Attack Medium Priority'),
            ('FreeCitiesTactics','Move to Safety'),
            ('FreeCitiesTactics','Attack Low Priority'),
            ('FreeCitiesTactics','Wander Near Camp');
    )", nullptr, nullptr, nullptr)) throw std::runtime_error("NPC tactical registrations");
    if (zombies && sqlite3_exec(db, R"(
        INSERT INTO AllowedMoves VALUES ('Zombie Horde Attack',36,0,1);
        INSERT INTO AiFavoredItems(ListType,Item,Value) VALUES ('Default Barbarian','Zombie Horde Attack',1);
    )", nullptr, nullptr, nullptr)) throw std::runtime_error("Portugal zombie tactics");
    auto& moves = const_cast<AllowedMoveCollection&>(GameCore::Definitions::GetAllowedMoveDefinitions());
    auto& leaders = const_cast<LeaderCollection&>(GameCore::Definitions::GetLeaderDefinitions());
    for (auto name : {"LEADER_MINOR_CIV_DEFAULT", "LEADER_BARBARIAN", "LEADER_FREE_CITIES"}) {
        auto row = std::make_unique<Leader>();
        row->SetCollectionIndex(leaders.GetCount());
        row->SetIsIsBarbarianLeader(leaders.GetCount() == 1);
        row->SetLeaderType(name);
        leaders.push_back(std::move(row));
    }
    auto statement = std::unique_ptr<Database::IDatabaseQuery1>(
        GameCore::Context::Globals::GetGameplayDatabase()->Query("SELECT rowid,* FROM AllowedMoves ORDER BY rowid", -1));
    if (!statement) throw std::runtime_error("query configured moves");
    while (statement->Step()) {
        auto row = std::make_unique<AllowedMove>();
        row->SetCollectionIndex(moves.GetCount());
        row->SetDatabaseRowId(statement->GetInt(0));
        row->SetAllowedMoveType(statement->GetText(1));
        row->SetValue(statement->GetInt(2));
        row->SetIsIsHomeland(statement->GetBool(3));
        row->SetIsIsTactical(statement->GetBool(4));
        moves.push_back(std::move(row));
    }
}

} // namespace Simulation::Test
