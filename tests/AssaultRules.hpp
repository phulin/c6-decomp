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

// Project the XP2 gameplay catalog onto the columns used by the two builders
// and the factory. TreeData stores the XML booleans as text "1" and "0".
struct AssaultRules {
    GameCore::Context::Instance& context = *GameCore::Context::Globals::GetContext();
    GameCore::Context::Instance::Connection previous = std::move(context.m_pGameplayDatabase);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db{nullptr, sqlite3_close};

    void execute(const char* sql) {
        if (sqlite3_exec(db.get(), sql, nullptr, nullptr, nullptr) != 0)
            throw std::runtime_error("assault fixture SQL failed");
    }

    AssaultRules() {
        using namespace GameCore::Definition;
        sqlite3* raw{};
        const int result = sqlite3_open(":memory:", &raw);
        db.reset(raw);
        if (result) throw std::runtime_error("opening assault fixture database");
        execute(R"(
            CREATE TABLE BehaviorTrees(TreeName TEXT);
            INSERT INTO BehaviorTrees VALUES ('Free Cities Assault');
            CREATE TABLE NodeDefinitions(NodeType TEXT, NodeId INTEGER, ShapeId INTEGER, Description TEXT);
            INSERT INTO NodeDefinitions(NodeType,NodeId,ShapeId) VALUES
                ('Concurrent',0,0), ('Priority',1,0), ('Sequence',2,0), ('Operation Move',9,1),
                ('Not',15,3), ('Recruit Units',17,2), ('Operation Attack Units',18,1),
                ('Operation Attack City',31,1), ('Operation Pillage',36,1), ('Operation Siege City',37,1),
                ('Is City Threatened',39,2);
            CREATE TABLE BehaviorTreeNodes(TreeName TEXT, NodeId INTEGER, JumpTo INTEGER, NodeType TEXT);
            INSERT INTO BehaviorTreeNodes VALUES
                ('Free Cities Assault',0,16,'Sequence'), ('Free Cities Assault',1,0,'Recruit Units'),
                ('Free Cities Assault',2,6,'Priority'), ('Free Cities Assault',3,5,'Not'),
                ('Free Cities Assault',4,0,'Is City Threatened'), ('Free Cities Assault',5,0,'Operation Attack Units'),
                ('Free Cities Assault',6,9,'Concurrent'), ('Free Cities Assault',7,0,'Operation Attack Units'),
                ('Free Cities Assault',8,0,'Operation Move'), ('Free Cities Assault',9,16,'Concurrent'),
                ('Free Cities Assault',10,0,'Operation Pillage'), ('Free Cities Assault',11,0,'Operation Attack Units'),
                ('Free Cities Assault',12,0,'Operation Siege City'), ('Free Cities Assault',13,0,'Operation Attack City'),
                ('Free Cities Assault',14,0,'Operation Pillage'), ('Free Cities Assault',15,0,'Operation Move');
            CREATE TABLE DataTypes(TypeName TEXT, DataId INTEGER);
            INSERT INTO DataTypes VALUES ('int',3), ('bool',4);
            CREATE TABLE NodeDataDefinitions(NodeType TEXT, DefnId INTEGER, DataType TEXT);
            INSERT INTO NodeDataDefinitions VALUES
                ('Operation Attack Units',0,'bool'), ('Operation Attack Units',1,'bool'),
                ('Operation Move',1,'int'), ('Operation Move',3,'int'),
                ('Operation Pillage',0,'bool'), ('Operation Pillage',1,'bool'),
                ('Recruit Units',0,'bool'), ('Recruit Units',1,'int'), ('Recruit Units',2,'int'),
                ('Recruit Units',3,'bool'), ('Recruit Units',4,'int'), ('Recruit Units',5,'int'),
                ('Recruit Units',6,'bool'), ('Recruit Units',7,'bool');
            CREATE TABLE TreeData(DefnId INTEGER, NodeId INTEGER, TreeName TEXT, Tag TEXT, DefaultData TEXT, ParentTag TEXT);
            INSERT INTO TreeData(DefnId,NodeId,TreeName,DefaultData) VALUES
                (0,5,'Free Cities Assault','1'), (1,5,'Free Cities Assault','0'),
                (0,7,'Free Cities Assault','1'), (1,7,'Free Cities Assault','0'),
                (1,8,'Free Cities Assault','2'), (3,8,'Free Cities Assault','2'),
                (0,10,'Free Cities Assault','1'), (1,10,'Free Cities Assault','0'),
                (0,11,'Free Cities Assault','1'), (1,11,'Free Cities Assault','1'),
                (0,14,'Free Cities Assault','0'), (1,14,'Free Cities Assault','1'),
                (1,15,'Free Cities Assault','2');
        )");
        // Barbarian Attack uses Raid City. All 47 stock rows have null ParentTag.
        execute(R"(
            INSERT INTO BehaviorTrees VALUES
                ('Raid City');
            INSERT INTO NodeDefinitions(NodeType,NodeId,ShapeId) VALUES
                ('Notify Owner', 6, 1), ('Barbarian Spawn Change', 7, 1), ('Decode Trigger', 10, 2),
                ('Barbarian Raid Check', 20, 2), ('In Difficulty Range', 21, 3), ('Barbarian Recruit', 25, 2),
                ('Operation Defend Units', 27, 1), ('Turn Limiter', 28, 3);
            INSERT INTO BehaviorTreeNodes VALUES
                ('Raid City', 0, 26, 'Sequence'), ('Raid City', 1, 0, 'Decode Trigger'),
                ('Raid City', 2, 9, 'Sequence'), ('Raid City', 3, 0, 'Barbarian Spawn Change'),
                ('Raid City', 4, 8, 'Priority'), ('Raid City', 5, 7, 'Turn Limiter'),
                ('Raid City', 6, 0, 'Barbarian Recruit'), ('Raid City', 7, 0, 'Barbarian Spawn Change'),
                ('Raid City', 8, 0, 'Barbarian Spawn Change'), ('Raid City', 9, 12, 'Concurrent'),
                ('Raid City', 10, 0, 'Operation Attack Units'), ('Raid City', 11, 0, 'Operation Move'),
                ('Raid City', 12, 22, 'Priority'), ('Raid City', 13, 0, 'Barbarian Raid Check'),
                ('Raid City', 14, 22, 'Turn Limiter'), ('Raid City', 15, 22, 'Concurrent'),
                ('Raid City', 16, 0, 'Operation Attack Units'), ('Raid City', 17, 0, 'Operation Pillage'),
                ('Raid City', 18, 20, 'In Difficulty Range'), ('Raid City', 19, 0, 'Operation Attack City'),
                ('Raid City', 20, 0, 'Operation Defend Units'), ('Raid City', 21, 0, 'Operation Move'),
                ('Raid City', 22, 25, 'Concurrent'), ('Raid City', 23, 0, 'Operation Attack Units'),
                ('Raid City', 24, 0, 'Operation Move'), ('Raid City', 25, 0, 'Notify Owner');
            INSERT INTO DataTypes VALUES
                ('UnitTypesList', 0), ('TechTypeList', 1), ('BuildingTypesList', 2), ('Map Point', 5), ('string', 6),
                ('ImprovementList', 7), ('DistrictList', 10), ('CivicsList', 11);
            INSERT INTO NodeDataDefinitions VALUES
                ('Barbarian Raid Check', 0, 'int'), ('Barbarian Raid Check', 1, 'int'),
                ('Barbarian Raid Check', 2, 'bool'), ('Barbarian Recruit', 0, 'int'), ('Barbarian Recruit', 1, 'int'),
                ('Barbarian Recruit', 2, 'int'), ('Barbarian Recruit', 3, 'int'), ('Barbarian Recruit', 4, 'int'),
                ('Barbarian Recruit', 5, 'bool'), ('Barbarian Spawn Change', 0, 'int'),
                ('Barbarian Spawn Change', 1, 'int'), ('Barbarian Spawn Change', 2, 'bool'),
                ('Decode Trigger', 0, 'UnitTypesList'), ('Decode Trigger', 1, 'BuildingTypesList'),
                ('Decode Trigger', 2, 'ImprovementList'), ('Decode Trigger', 3, 'DistrictList'),
                ('Decode Trigger', 4, 'int'), ('Decode Trigger', 5, 'Map Point'),
                ('Decode Trigger', 6, 'TechTypeList'), ('Decode Trigger', 7, 'CivicsList'),
                ('Decode Trigger', 8, 'int'), ('In Difficulty Range', 0, 'string'),
                ('In Difficulty Range', 1, 'string'), ('In Difficulty Range', 2, 'bool'),
                ('In Difficulty Range', 3, 'bool'), ('Notify Owner', 0, 'int'), ('Operation Move', 0, 'int'),
                ('Operation Move', 2, 'bool'), ('Turn Limiter', 0, 'int'), ('Turn Limiter', 1, 'bool'),
                ('Turn Limiter', 2, 'bool');
            INSERT INTO TreeData(DefnId,NodeId,TreeName,Tag,DefaultData) VALUES
                (0, 1, 'Raid City', NULL, NULL), (1, 1, 'Raid City', NULL, NULL), (2, 1, 'Raid City', NULL, NULL),
                (3, 1, 'Raid City', NULL, NULL), (4, 1, 'Raid City', 'Target City', NULL),
                (5, 1, 'Raid City', 'Target City Plot', NULL), (6, 1, 'Raid City', NULL, NULL),
                (7, 1, 'Raid City', NULL, NULL), (8, 1, 'Raid City', 'Tribe', NULL),
                (0, 3, 'Raid City', 'Tribe', NULL), (1, 3, 'Raid City', NULL, '2'), (2, 3, 'Raid City', NULL, '1'),
                (0, 5, 'Raid City', NULL, '10'), (0, 6, 'Raid City', 'Tribe', NULL), (1, 6, 'Raid City', NULL, '2'),
                (2, 6, 'Raid City', NULL, '1'), (3, 6, 'Raid City', NULL, NULL), (4, 6, 'Raid City', NULL, NULL),
                (5, 6, 'Raid City', NULL, '1'), (0, 7, 'Raid City', 'Tribe', NULL), (0, 8, 'Raid City', 'Tribe', NULL),
                (0, 10, 'Raid City', NULL, '1'), (1, 10, 'Raid City', NULL, '1'), (0, 11, 'Raid City', NULL, '1'),
                (1, 11, 'Raid City', NULL, '2'), (2, 11, 'Raid City', NULL, '0'), (3, 11, 'Raid City', NULL, '0'),
                (0, 13, 'Raid City', 'Tribe', NULL), (1, 13, 'Raid City', NULL, '10'), (2, 13, 'Raid City', NULL, '1'),
                (0, 14, 'Raid City', NULL, '10'), (1, 14, 'Raid City', NULL, '0'), (2, 14, 'Raid City', NULL, '1'),
                (0, 16, 'Raid City', NULL, '1'), (1, 16, 'Raid City', NULL, '0'),
                (0, 18, 'Raid City', NULL, 'DIFFICULTY_IMMORTAL'), (1, 18, 'Raid City', NULL, NULL),
                (2, 18, 'Raid City', NULL, '1'), (3, 18, 'Raid City', NULL, '0'), (0, 21, 'Raid City', NULL, '1'),
                (1, 21, 'Raid City', NULL, '3'), (0, 23, 'Raid City', NULL, '1'), (1, 23, 'Raid City', NULL, '0'),
                (0, 24, 'Raid City', NULL, '0'), (1, 24, 'Raid City', NULL, '1'), (3, 24, 'Raid City', NULL, '4'),
                (0, 25, 'Raid City', 'Tribe', NULL);
        )");
        // Barbarian City Assault uses the stock 26-node attack tree.
        execute(R"(
            INSERT INTO BehaviorTrees VALUES ('Barbarian City Attack');
            INSERT INTO NodeDefinitions(NodeType,NodeId,ShapeId) VALUES ('Make Formation',32,1);
            INSERT INTO NodeDataDefinitions VALUES
                ('Operation Defend Units',0,'int'), ('Operation Defend Units',1,'int'),
                ('Make Formation',0,'bool'), ('Make Formation',1,'string'), ('Make Formation',2,'string'),
                ('Make Formation',3,'string'), ('Make Formation',4,'string');
            INSERT INTO BehaviorTreeNodes(TreeName,NodeId,JumpTo,NodeType) VALUES
                ('Barbarian City Attack', 0, 26, 'Concurrent'),
                ('Barbarian City Attack', 1, 0, 'Operation Defend Units'),
                ('Barbarian City Attack', 2, 26, 'Sequence'),
                ('Barbarian City Attack', 3, 0, 'Decode Trigger'),
                ('Barbarian City Attack', 4, 11, 'Sequence'),
                ('Barbarian City Attack', 5, 0, 'Barbarian Spawn Change'),
                ('Barbarian City Attack', 6, 10, 'Priority'),
                ('Barbarian City Attack', 7, 9, 'Turn Limiter'),
                ('Barbarian City Attack', 8, 0, 'Barbarian Recruit'),
                ('Barbarian City Attack', 9, 0, 'Barbarian Spawn Change'),
                ('Barbarian City Attack', 10, 0, 'Barbarian Spawn Change'),
                ('Barbarian City Attack', 11, 14, 'Concurrent'),
                ('Barbarian City Attack', 12, 0, 'Make Formation'),
                ('Barbarian City Attack', 13, 0, 'Operation Move'),
                ('Barbarian City Attack', 14, 18, 'Concurrent'),
                ('Barbarian City Attack', 15, 0, 'Operation Attack Units'),
                ('Barbarian City Attack', 16, 0, 'Make Formation'),
                ('Barbarian City Attack', 17, 0, 'Operation Move'),
                ('Barbarian City Attack', 18, 25, 'Concurrent'),
                ('Barbarian City Attack', 19, 0, 'Operation Siege City'),
                ('Barbarian City Attack', 20, 0, 'Operation Attack City'),
                ('Barbarian City Attack', 21, 0, 'Operation Attack Units'),
                ('Barbarian City Attack', 22, 0, 'Make Formation'),
                ('Barbarian City Attack', 23, 0, 'Operation Pillage'),
                ('Barbarian City Attack', 24, 0, 'Operation Move'),
                ('Barbarian City Attack', 25, 0, 'Notify Owner');
            INSERT INTO TreeData(DefnId,NodeId,TreeName,Tag,DefaultData) VALUES
                (0, 1, 'Barbarian City Attack', NULL, '66'), (0, 3, 'Barbarian City Attack', NULL, NULL),
                (1, 3, 'Barbarian City Attack', NULL, NULL), (2, 3, 'Barbarian City Attack', NULL, NULL),
                (3, 3, 'Barbarian City Attack', NULL, NULL),
                (4, 3, 'Barbarian City Attack', 'Target City', NULL),
                (5, 3, 'Barbarian City Attack', 'Target City Plot', NULL),
                (6, 3, 'Barbarian City Attack', NULL, NULL), (7, 3, 'Barbarian City Attack', NULL, NULL),
                (8, 3, 'Barbarian City Attack', 'Tribe', NULL),
                (0, 5, 'Barbarian City Attack', 'Tribe', NULL),
                (1, 5, 'Barbarian City Attack', NULL, '2'), (2, 5, 'Barbarian City Attack', NULL, '0'),
                (0, 7, 'Barbarian City Attack', NULL, '15'),
                (0, 8, 'Barbarian City Attack', 'Tribe', NULL),
                (1, 8, 'Barbarian City Attack', NULL, '3'), (2, 8, 'Barbarian City Attack', NULL, '2'),
                (3, 8, 'Barbarian City Attack', NULL, '1'), (4, 8, 'Barbarian City Attack', NULL, '1'),
                (5, 8, 'Barbarian City Attack', NULL, '0'),
                (0, 9, 'Barbarian City Attack', 'Tribe', NULL),
                (0, 10, 'Barbarian City Attack', 'Tribe', NULL),
                (1, 12, 'Barbarian City Attack', NULL, 'UNITTYPE_MELEE'),
                (2, 12, 'Barbarian City Attack', NULL, NULL),
                (3, 12, 'Barbarian City Attack', NULL, 'UNITTYPE_SIEGE_SUPPORT'),
                (4, 12, 'Barbarian City Attack', NULL, NULL), (0, 13, 'Barbarian City Attack', NULL, '0'),
                (1, 13, 'Barbarian City Attack', NULL, '2'), (2, 13, 'Barbarian City Attack', NULL, '1'),
                (3, 13, 'Barbarian City Attack', NULL, '2'), (0, 15, 'Barbarian City Attack', NULL, '1'),
                (1, 15, 'Barbarian City Attack', NULL, '1'),
                (1, 16, 'Barbarian City Attack', NULL, 'UNITTYPE_MELEE'),
                (2, 16, 'Barbarian City Attack', NULL, NULL),
                (3, 16, 'Barbarian City Attack', NULL, 'UNITTYPE_SIEGE_SUPPORT'),
                (4, 16, 'Barbarian City Attack', NULL, NULL), (0, 17, 'Barbarian City Attack', NULL, '1'),
                (1, 17, 'Barbarian City Attack', NULL, '2'), (2, 17, 'Barbarian City Attack', NULL, '0'),
                (3, 17, 'Barbarian City Attack', NULL, '2'), (0, 21, 'Barbarian City Attack', NULL, '1'),
                (1, 21, 'Barbarian City Attack', NULL, '0'),
                (1, 22, 'Barbarian City Attack', NULL, 'UNITTYPE_MELEE'),
                (2, 22, 'Barbarian City Attack', NULL, NULL),
                (3, 22, 'Barbarian City Attack', NULL, 'UNITTYPE_SIEGE_SUPPORT'),
                (4, 22, 'Barbarian City Attack', NULL, NULL), (0, 24, 'Barbarian City Attack', NULL, '1'),
                (1, 24, 'Barbarian City Attack', NULL, '0'), (2, 24, 'Barbarian City Attack', NULL, '0'),
                (3, 24, 'Barbarian City Attack', NULL, '2'),
                (0, 25, 'Barbarian City Attack', 'Tribe', NULL);
        )");
        context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
        DefinitionCollectionBuilder builder(context.GetGameplayDatabase());
        auto& repo = *context.m_pkDefinitions;
        builder.BuildCollection<BehaviorTreeCollectionBuilder>(
            const_cast<BehaviorTreeCollection&>(repo.GetBehaviorTreeDefinitions()));
        builder.BuildCollection<NodeDefinitionCollectionBuilder>(
            const_cast<NodeDefinitionCollection&>(repo.GetNodeDefinitionDefinitions()));
    }
    ~AssaultRules() {
        context.m_pGameplayDatabase = std::move(previous);
    }
};

} // namespace Simulation::Test
