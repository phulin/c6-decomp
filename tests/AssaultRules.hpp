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
            throw std::runtime_error("Free Cities Assault fixture SQL failed");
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
