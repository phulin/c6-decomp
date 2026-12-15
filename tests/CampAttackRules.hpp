#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"
#include "Serialization/GameStream.hpp"
#include <stdexcept>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_close(sqlite3*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
}

namespace Simulation::Test {

// Gameplay.sqlite BehaviorTreeNodes 511..521 and TreeData 1172..1181.
// Garrison City declares a slot but has no assigned value in this tree.
inline constexpr char simpleCityDefense[] = R"(
    INSERT INTO BehaviorTrees VALUES ('Simple City Defense');
    INSERT INTO NodeDefinitions(NodeType,NodeId,ShapeId) VALUES
        ('Operation Attack City',31,1), ('Is City Threatened',39,2),
        ('Can Alpha City',67,2), ('Garrison City',38,1);
    INSERT INTO NodeDataDefinitions VALUES ('Garrison City',0,'int');
    INSERT INTO BehaviorTreeNodes VALUES
        ('Simple City Defense',0,11,'Concurrent'),
        ('Simple City Defense',1,0,'Is City Threatened'),
        ('Simple City Defense',2,0,'Operation Defend Units'),
        ('Simple City Defense',3,11,'Concurrent'),
        ('Simple City Defense',4,0,'Recruit Units'),
        ('Simple City Defense',5,8,'Priority'),
        ('Simple City Defense',6,0,'Can Alpha City'),
        ('Simple City Defense',7,0,'Garrison City'),
        ('Simple City Defense',8,0,'Operation Attack City'),
        ('Simple City Defense',9,0,'Operation Attack Units'),
        ('Simple City Defense',10,0,'Operation Move');
    INSERT INTO TreeData(DefnId,NodeId,TreeName,DefaultData) VALUES
        (1,2,'Simple City Defense','5'),
        (0,4,'Simple City Defense','1'), (6,4,'Simple City Defense','1'), (7,4,'Simple City Defense','1'),
        (0,9,'Simple City Defense','1'), (1,9,'Simple City Defense','0'), (2,9,'Simple City Defense','1'),
        (0,10,'Simple City Defense','1'), (1,10,'Simple City Defense','0'), (5,10,'Simple City Defense','1');
)";

// Project the stock Simple Operation Attack rows onto the columns read by the
// builders and factory. Preserve SQL nulls, numeric strings and original IDs.
struct CampAttackRules {
    GameCore::Context::Instance& context = *GameCore::Context::Globals::GetContext();
    GameCore::Context::Instance::Connection previous = std::move(context.m_pGameplayDatabase);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db{nullptr, sqlite3_close};

    void execute(const char* sql) {
        if (sqlite3_exec(db.get(), sql, nullptr, nullptr, nullptr) != 0)
            throw std::runtime_error("camp attack fixture SQL failed");
    }

    explicit CampAttackRules(bool naval = false, bool events = false, const char* extra = nullptr) {
        using namespace GameCore::Definition;
        sqlite3* raw{};
        const int result = sqlite3_open(":memory:", &raw);
        db.reset(raw);
        if (result) throw std::runtime_error("opening camp attack fixture database");
        execute(R"(
            CREATE TABLE BehaviorTrees(TreeName TEXT);
            INSERT INTO BehaviorTrees VALUES
                ('Simple Operation Attack');
            CREATE TABLE NodeDefinitions(NodeType TEXT, NodeId INTEGER, ShapeId INTEGER, Description TEXT);
            INSERT INTO NodeDefinitions(NodeType, NodeId, ShapeId) VALUES
                ('Concurrent', 0, 0), ('Priority', 1, 0), ('Sequence', 2, 0),
                ('Operation Move', 9, 1), ('Decode Trigger', 10, 2),
                ('Operation Attack', 14, 1), ('Recruit Units', 17, 2),
                ('Operation Attack Units', 18, 1), ('Operation Defend Units', 27, 1),
                ('Operation Change Target', 29, 1), ('Contract Manager Decorator', 30, 3),
                ('Operation Is Ready', 60, 2);
            CREATE TABLE BehaviorTreeNodes(TreeName TEXT, NodeId INTEGER, JumpTo INTEGER, NodeType TEXT);
            INSERT INTO BehaviorTreeNodes VALUES
                ('Simple Operation Attack', 0, 22, 'Concurrent'),
                ('Simple Operation Attack', 1, 0, 'Operation Defend Units'),
                ('Simple Operation Attack', 2, 0, 'Operation Attack Units'),
                ('Simple Operation Attack', 3, 0, 'Operation Change Target'),
                ('Simple Operation Attack', 4, 22, 'Sequence'),
                ('Simple Operation Attack', 5, 0, 'Decode Trigger'),
                ('Simple Operation Attack', 6, 13, 'Concurrent'),
                ('Simple Operation Attack', 7, 9, 'Contract Manager Decorator'),
                ('Simple Operation Attack', 8, 0, 'Recruit Units'),
                ('Simple Operation Attack', 9, 0, 'Operation Attack Units'),
                ('Simple Operation Attack', 10, 13, 'Priority'),
                ('Simple Operation Attack', 11, 0, 'Operation Is Ready'),
                ('Simple Operation Attack', 12, 0, 'Operation Move'),
                ('Simple Operation Attack', 13, 18, 'Concurrent'),
                ('Simple Operation Attack', 14, 0, 'Operation Change Target'),
                ('Simple Operation Attack', 15, 0, 'Recruit Units'),
                ('Simple Operation Attack', 16, 0, 'Operation Attack Units'),
                ('Simple Operation Attack', 17, 0, 'Operation Move'),
                ('Simple Operation Attack', 18, 22, 'Concurrent'),
                ('Simple Operation Attack', 19, 0, 'Recruit Units'),
                ('Simple Operation Attack', 20, 0, 'Operation Attack Units'),
                ('Simple Operation Attack', 21, 0, 'Operation Attack');
            CREATE TABLE DataTypes(TypeName TEXT, DataId INTEGER);
            INSERT INTO DataTypes VALUES
                ('UnitTypesList', 0), ('TechTypeList', 1), ('BuildingTypesList', 2), ('int', 3),
                ('bool', 4), ('Map Point', 5), ('string', 6), ('ImprovementList', 7),
                ('ID List', 8), ('float', 9), ('DistrictList', 10), ('CivicsList', 11);
            CREATE TABLE NodeDataDefinitions(NodeType TEXT, DefnId INTEGER, DataType TEXT);
            INSERT INTO NodeDataDefinitions VALUES
                ('Concurrent', 0, 'int'), ('Concurrent', 1, 'bool'), ('Sequence', 0, 'bool'),
                ('Operation Move', 0, 'int'), ('Operation Move', 1, 'int'),
                ('Operation Move', 2, 'bool'), ('Operation Move', 3, 'int'),
                ('Operation Move', 4, 'string'), ('Operation Move', 5, 'bool'),
                ('Operation Move', 6, 'bool'), ('Decode Trigger', 0, 'UnitTypesList'),
                ('Decode Trigger', 1, 'BuildingTypesList'),
                ('Decode Trigger', 2, 'ImprovementList'), ('Decode Trigger', 3, 'DistrictList'),
                ('Decode Trigger', 4, 'int'), ('Decode Trigger', 5, 'Map Point'),
                ('Decode Trigger', 6, 'TechTypeList'), ('Decode Trigger', 7, 'CivicsList'),
                ('Decode Trigger', 8, 'int'), ('Recruit Units', 0, 'bool'),
                ('Recruit Units', 1, 'int'), ('Recruit Units', 2, 'int'),
                ('Recruit Units', 3, 'bool'), ('Recruit Units', 4, 'int'),
                ('Recruit Units', 5, 'int'), ('Recruit Units', 6, 'bool'),
                ('Recruit Units', 7, 'bool'), ('Operation Attack Units', 0, 'bool'),
                ('Operation Attack Units', 1, 'bool'), ('Operation Attack Units', 2, 'bool'),
                ('Operation Attack Units', 3, 'bool'), ('Operation Attack Units', 4, 'bool'),
                ('Operation Defend Units', 0, 'int'), ('Operation Defend Units', 1, 'int'),
                ('Operation Change Target', 0, 'float'),
                ('Operation Change Target', 1, 'float'), ('Operation Change Target', 2, 'bool'),
                ('Operation Change Target', 3, 'string'),
                ('Operation Change Target', 4, 'bool'),
                ('Contract Manager Decorator', 0, 'int'),
                ('Contract Manager Decorator', 1, 'ID List'),
                ('Contract Manager Decorator', 2, 'int'),
                ('Contract Manager Decorator', 3, 'bool'),
                ('Contract Manager Decorator', 4, 'int'), ('Operation Is Ready', 0, 'int');
            CREATE TABLE TreeData(DefnId INTEGER, NodeId INTEGER, TreeName TEXT, Tag TEXT, DefaultData TEXT, ParentTag TEXT);
            INSERT INTO TreeData VALUES
                (0, 1, 'Simple Operation Attack', NULL, '50', NULL),
                (0, 2, 'Simple Operation Attack', NULL, '1', NULL),
                (1, 2, 'Simple Operation Attack', NULL, '1', NULL),
                (2, 2, 'Simple Operation Attack', NULL, '1', NULL),
                (0, 3, 'Simple Operation Attack', NULL, '-100', NULL),
                (1, 3, 'Simple Operation Attack', NULL, '-100', NULL),
                (0, 5, 'Simple Operation Attack', 'Unused', NULL, NULL),
                (1, 5, 'Simple Operation Attack', NULL, NULL, NULL),
                (2, 5, 'Simple Operation Attack', NULL, NULL, NULL),
                (3, 5, 'Simple Operation Attack', NULL, NULL, NULL),
                (4, 5, 'Simple Operation Attack', NULL, NULL, NULL),
                (5, 5, 'Simple Operation Attack', NULL, NULL, NULL),
                (6, 5, 'Simple Operation Attack', NULL, NULL, NULL),
                (7, 5, 'Simple Operation Attack', NULL, NULL, NULL),
                (8, 5, 'Simple Operation Attack', 'Present Value', NULL, NULL),
                (0, 7, 'Simple Operation Attack', 'Recruitment Contract', NULL, NULL),
                (1, 7, 'Simple Operation Attack', NULL, NULL, NULL),
                (2, 7, 'Simple Operation Attack', NULL, '5', NULL),
                (3, 7, 'Simple Operation Attack', NULL, '0', NULL),
                (0, 8, 'Simple Operation Attack', NULL, '0', NULL),
                (1, 8, 'Simple Operation Attack', 'Recruitment Contract', NULL, NULL),
                (4, 8, 'Simple Operation Attack', 'Present Value', NULL, NULL),
                (0, 9, 'Simple Operation Attack', NULL, '1', NULL),
                (1, 9, 'Simple Operation Attack', NULL, '0', NULL),
                (0, 12, 'Simple Operation Attack', NULL, '0', NULL),
                (1, 12, 'Simple Operation Attack', NULL, '2', NULL),
                (2, 12, 'Simple Operation Attack', NULL, '1', NULL),
                (3, 12, 'Simple Operation Attack', NULL, '2', NULL),
                (0, 14, 'Simple Operation Attack', NULL, '0', NULL),
                (1, 14, 'Simple Operation Attack', NULL, '-2', NULL),
                (0, 15, 'Simple Operation Attack', NULL, '1', NULL),
                (4, 15, 'Simple Operation Attack', 'Present Value', NULL, NULL),
                (0, 16, 'Simple Operation Attack', NULL, '1', NULL),
                (1, 16, 'Simple Operation Attack', NULL, '1', NULL),
                (0, 17, 'Simple Operation Attack', NULL, '1', NULL),
                (1, 17, 'Simple Operation Attack', NULL, '2', NULL),
                (2, 17, 'Simple Operation Attack', NULL, '0', NULL),
                (3, 17, 'Simple Operation Attack', NULL, '2', NULL),
                (0, 19, 'Simple Operation Attack', NULL, '1', NULL),
                (2, 19, 'Simple Operation Attack', NULL, '8', NULL),
                (4, 19, 'Simple Operation Attack', 'Present Value', NULL, NULL),
                (0, 20, 'Simple Operation Attack', NULL, '1', NULL),
                (1, 20, 'Simple Operation Attack', NULL, '0', NULL);
        )");
        if (naval) execute(R"(
            INSERT INTO BehaviorTrees VALUES ('Naval Superiority Tree');
            INSERT INTO NodeDefinitions(NodeType, NodeId, ShapeId) VALUES
                ('Naval Choose Target', 63, 3), ('Naval Patrol', 64, 1), ('Naval Pillage', 65, 1);
            INSERT INTO NodeDataDefinitions VALUES
                ('Naval Choose Target', 0, 'string'), ('Naval Choose Target', 1, 'bool'),
                ('Naval Pillage', 0, 'string');
            INSERT INTO BehaviorTreeNodes VALUES
                ('Naval Superiority Tree', 0, 15, 'Sequence'),
                ('Naval Superiority Tree', 1, 0, 'Decode Trigger'),
                ('Naval Superiority Tree', 2, 6, 'Concurrent'),
                ('Naval Superiority Tree', 3, 0, 'Operation Defend Units'),
                ('Naval Superiority Tree', 4, 0, 'Recruit Units'),
                ('Naval Superiority Tree', 5, 0, 'Operation Attack Units'),
                ('Naval Superiority Tree', 6, 15, 'Concurrent'),
                ('Naval Superiority Tree', 7, 0, 'Recruit Units'),
                ('Naval Superiority Tree', 8, 0, 'Operation Defend Units'),
                ('Naval Superiority Tree', 9, 13, 'Naval Choose Target'),
                ('Naval Superiority Tree', 10, 13, 'Concurrent'),
                ('Naval Superiority Tree', 11, 0, 'Operation Move'),
                ('Naval Superiority Tree', 12, 0, 'Operation Attack Units'),
                ('Naval Superiority Tree', 13, 0, 'Naval Pillage'),
                ('Naval Superiority Tree', 14, 0, 'Naval Patrol');
            INSERT INTO TreeData VALUES
                (0, 1, 'Naval Superiority Tree', 'Unused', NULL, NULL),
                (1, 1, 'Naval Superiority Tree', NULL, NULL, NULL),
                (2, 1, 'Naval Superiority Tree', NULL, NULL, NULL),
                (3, 1, 'Naval Superiority Tree', NULL, NULL, NULL),
                (4, 1, 'Naval Superiority Tree', NULL, NULL, NULL),
                (5, 1, 'Naval Superiority Tree', NULL, NULL, NULL),
                (6, 1, 'Naval Superiority Tree', NULL, NULL, NULL),
                (7, 1, 'Naval Superiority Tree', NULL, NULL, NULL),
                (8, 1, 'Naval Superiority Tree', 'Present Value', NULL, NULL),
                (0, 3, 'Naval Superiority Tree', NULL, '60', NULL),
                (0, 4, 'Naval Superiority Tree', NULL, '0', NULL),
                (3, 4, 'Naval Superiority Tree', NULL, '1', NULL),
                (4, 4, 'Naval Superiority Tree', 'Present Value', NULL, NULL),
                (0, 5, 'Naval Superiority Tree', NULL, '1', NULL),
                (1, 5, 'Naval Superiority Tree', NULL, '0', NULL),
                (2, 5, 'Naval Superiority Tree', NULL, '0', NULL),
                (3, 5, 'Naval Superiority Tree', NULL, '0', NULL),
                (0, 7, 'Naval Superiority Tree', NULL, '1', NULL),
                (3, 7, 'Naval Superiority Tree', NULL, '0', NULL),
                (4, 7, 'Naval Superiority Tree', 'Present Value', NULL, NULL),
                (0, 8, 'Naval Superiority Tree', NULL, '60', NULL),
                (0, 9, 'Naval Superiority Tree', NULL, 'DOMAIN_SEA', NULL),
                (1, 9, 'Naval Superiority Tree', NULL, '0', NULL),
                (0, 11, 'Naval Superiority Tree', NULL, '1', NULL),
                (1, 11, 'Naval Superiority Tree', NULL, '3', NULL),
                (2, 11, 'Naval Superiority Tree', NULL, '0', NULL),
                (3, 11, 'Naval Superiority Tree', NULL, '3', NULL),
                (0, 12, 'Naval Superiority Tree', NULL, '1', NULL),
                (1, 12, 'Naval Superiority Tree', NULL, '0', NULL),
                (2, 12, 'Naval Superiority Tree', NULL, '0', NULL),
                (3, 12, 'Naval Superiority Tree', NULL, '0', NULL),
                (0, 13, 'Naval Superiority Tree', NULL, 'No Value', NULL);
        )");
        if (events) execute(R"(
            INSERT INTO BehaviorTrees VALUES ('Upgrade Units'), ('Escort Worker To Camp');
            INSERT INTO NodeDefinitions(NodeType, NodeId, ShapeId) VALUES
                ('Find Available Unit', 5, 2),
                ('Find Unit Targets', 41, 2),
                ('Make Formation', 32, 1),
                ('Move Unit', 13, 1),
                ('Upgrade Units', 42, 1);
            INSERT INTO NodeDataDefinitions VALUES
                ('Find Available Unit', 0, 'UnitTypesList'),
                ('Find Available Unit', 1, 'Map Point'),
                ('Find Available Unit', 2, 'ID List'),
                ('Find Available Unit', 3, 'bool'),
                ('Find Available Unit', 4, 'string'),
                ('Move Unit', 0, 'ID List'),
                ('Move Unit', 1, 'Map Point'),
                ('Move Unit', 2, 'bool'),
                ('Move Unit', 3, 'bool'),
                ('Move Unit', 4, 'int'),
                ('Make Formation', 0, 'bool'),
                ('Make Formation', 1, 'string'),
                ('Make Formation', 2, 'string'),
                ('Make Formation', 3, 'string'),
                ('Make Formation', 4, 'string'),
                ('Find Unit Targets', 0, 'bool'),
                ('Find Unit Targets', 1, 'DistrictList'),
                ('Find Unit Targets', 2, 'BuildingTypesList'),
                ('Find Unit Targets', 3, 'int'),
                ('Upgrade Units', 0, 'bool');
            INSERT INTO BehaviorTreeNodes VALUES
                ('Escort Worker To Camp', 0, 9, 'Sequence'),
                ('Escort Worker To Camp', 1, 0, 'Make Formation'),
                ('Escort Worker To Camp', 2, 0, 'Operation Change Target'),
                ('Escort Worker To Camp', 3, 7, 'Concurrent'),
                ('Escort Worker To Camp', 4, 0, 'Operation Is Ready'),
                ('Escort Worker To Camp', 5, 0, 'Operation Defend Units'),
                ('Escort Worker To Camp', 6, 0, 'Operation Move'),
                ('Escort Worker To Camp', 7, 0, 'Make Formation'),
                ('Escort Worker To Camp', 8, 0, 'Operation Move'),
                ('Upgrade Units', 0, 5, 'Concurrent'),
                ('Upgrade Units', 1, 0, 'Find Available Unit'),
                ('Upgrade Units', 2, 0, 'Find Unit Targets'),
                ('Upgrade Units', 3, 0, 'Upgrade Units'),
                ('Upgrade Units', 4, 0, 'Move Unit');
            INSERT INTO TreeData VALUES
                (1, 1, 'Escort Worker To Camp', NULL, 'UNITTYPE_LAND_COMBAT', NULL),
                (2, 1, 'Escort Worker To Camp', NULL, 'UNITTYPE_CIVILIAN', NULL),
                (3, 1, 'Escort Worker To Camp', NULL, NULL, NULL),
                (4, 1, 'Escort Worker To Camp', NULL, NULL, NULL),
                (0, 2, 'Escort Worker To Camp', NULL, '0', NULL),
                (1, 2, 'Escort Worker To Camp', NULL, '-1', NULL),
                (0, 6, 'Escort Worker To Camp', NULL, '1', NULL),
                (1, 6, 'Escort Worker To Camp', NULL, '1', NULL),
                (2, 6, 'Escort Worker To Camp', NULL, '1', NULL),
                (3, 6, 'Escort Worker To Camp', NULL, '2', NULL),
                (0, 7, 'Escort Worker To Camp', NULL, '1', NULL),
                (1, 7, 'Escort Worker To Camp', NULL, NULL, NULL),
                (2, 7, 'Escort Worker To Camp', NULL, 'UNITTYPE_CIVILIAN', NULL),
                (3, 7, 'Escort Worker To Camp', NULL, NULL, NULL),
                (4, 7, 'Escort Worker To Camp', NULL, NULL, NULL),
                (0, 8, 'Escort Worker To Camp', NULL, '1', NULL),
                (1, 8, 'Escort Worker To Camp', NULL, '0', NULL),
                (2, 8, 'Escort Worker To Camp', NULL, '1', NULL),
                (0, 1, 'Upgrade Units', NULL, NULL, NULL),
                (2, 1, 'Upgrade Units', 'Upgrades', NULL, NULL),
                (3, 1, 'Upgrade Units', NULL, '1', NULL),
                (4, 1, 'Upgrade Units', NULL, NULL, NULL),
                (0, 2, 'Upgrade Units', NULL, '1', NULL),
                (3, 4, 'Upgrade Units', NULL, '0', NULL);
        )");
        // Isolate Early City Assault decisions 14 and 18 with their stock
        // fields. The sequence here omits intervening diplomacy and waiting.
        if (events) execute(R"(
            INSERT INTO BehaviorTrees VALUES ('Assault Decisions');
            INSERT INTO NodeDefinitions(NodeType, NodeId, ShapeId) VALUES ('Lock Units',46,2), ('Is At War',40,2);
            INSERT INTO NodeDataDefinitions VALUES
                ('Lock Units',0,'bool'), ('Lock Units',1,'bool'), ('Is At War',0,'int'),
                ('Is At War',1,'bool'), ('Is At War',2,'bool'), ('Is At War',3,'bool');
            INSERT INTO BehaviorTreeNodes VALUES
                ('Assault Decisions',0,3,'Sequence'), ('Assault Decisions',1,0,'Lock Units'),
                ('Assault Decisions',2,0,'Is At War');
            INSERT INTO TreeData VALUES
                (0,1,'Assault Decisions',NULL,'1',NULL), (1,1,'Assault Decisions',NULL,'1',NULL),
                (0,2,'Assault Decisions',NULL,'1',NULL), (1,2,'Assault Decisions',NULL,'0',NULL),
                (2,2,'Assault Decisions',NULL,'1',NULL);
        )");
        if (extra) execute(extra);
        context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
        DefinitionCollectionBuilder builder(context.GetGameplayDatabase());
        auto& repo = *context.m_pkDefinitions;
        builder.BuildCollection<BehaviorTreeCollectionBuilder>(
            const_cast<BehaviorTreeCollection&>(repo.GetBehaviorTreeDefinitions()));
        builder.BuildCollection<NodeDefinitionCollectionBuilder>(
            const_cast<NodeDefinitionCollection&>(repo.GetNodeDefinitionDefinitions()));
    }
    ~CampAttackRules() {
        context.m_pGameplayDatabase = std::move(previous);
    }
};

} // namespace Simulation::Test
