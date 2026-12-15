#pragma once

#include "DefinitionContext.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <stdexcept>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace Simulation::Test {

struct VillageRules {
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db{nullptr, sqlite3_close};
    DefinitionContext catalog;

    VillageRules() {
        sqlite3* raw = nullptr;
        const auto status = sqlite3_open(":memory:", &raw);
        db.reset(raw);
        if (status) throw std::runtime_error("open village rules");
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        catalog.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
        // Four stock owner rewards. A separate multi-row query checks ordering and ownership.
        if (sqlite3_exec(db.get(), R"(
            CREATE TABLE Types(Type, Hash);
            INSERT INTO Types VALUES ('COLLECTION_OWNER',68787000), ('MODIFIER_PLAYER_GRANT_YIELD',-766710248),
                ('MODIFIER_PLAYER_UNIT_ADJUST_GRANT_EXPERIENCE',693137938),
                ('MODIFIER_PLAYER_GRANT_RANDOM_CIVIC_BOOST_GOODY_HUT',760388382),
                ('MODIFIER_PLAYER_GRANT_RANDOM_TECHNOLOGY_BOOST_GOODY_HUT',61552498),
                ('EFFECT_ADJUST_PLAYER_RANDOM_CIVIC_BOOST_GOODY_HUT',-270646284),
                ('EFFECT_ADJUST_PLAYER_RANDOM_TECHNOLOGY_BOOST_GOODY_HUT',-1815335342),
                ('EFFECT_GRANT_YIELD',392919347), ('EFFECT_ADJUST_UNIT_GRANT_EXPERIENCE',1186046791);
            CREATE TABLE DynamicModifiers(ModifierType, CollectionType, EffectType);
            INSERT INTO DynamicModifiers VALUES ('MODIFIER_PLAYER_GRANT_YIELD','COLLECTION_OWNER','EFFECT_GRANT_YIELD'),
                ('MODIFIER_PLAYER_GRANT_RANDOM_CIVIC_BOOST_GOODY_HUT','COLLECTION_OWNER','EFFECT_ADJUST_PLAYER_RANDOM_CIVIC_BOOST_GOODY_HUT'),
                ('MODIFIER_PLAYER_GRANT_RANDOM_TECHNOLOGY_BOOST_GOODY_HUT','COLLECTION_OWNER','EFFECT_ADJUST_PLAYER_RANDOM_TECHNOLOGY_BOOST_GOODY_HUT'),
                ('MODIFIER_PLAYER_UNIT_ADJUST_GRANT_EXPERIENCE','COLLECTION_OWNER','EFFECT_ADJUST_UNIT_GRANT_EXPERIENCE');
            CREATE TABLE Modifiers(ModifierId, ModifierType, RunOnce, Permanent, NewOnly, Repeatable,
                                   OwnerRequirementSetId, SubjectRequirementSetId, OwnerStackLimit, SubjectStackLimit);
            INSERT INTO Modifiers VALUES ('GOODY_GOLD_SMALL_MODIFIER','MODIFIER_PLAYER_GRANT_YIELD',1,1,0,0,NULL,NULL,NULL,NULL),
                ('GOODY_CULTURE_GRANT_ONE_CIVIC_BOOST','MODIFIER_PLAYER_GRANT_RANDOM_CIVIC_BOOST_GOODY_HUT',1,1,0,0,NULL,NULL,NULL,NULL),
                ('GOODY_SCIENCE_GRANT_ONE_TECH_BOOST','MODIFIER_PLAYER_GRANT_RANDOM_TECHNOLOGY_BOOST_GOODY_HUT',1,1,0,0,NULL,NULL,NULL,NULL),
                ('GOODY_MILITARY_GRANT_EXPERIENCE','MODIFIER_PLAYER_UNIT_ADJUST_GRANT_EXPERIENCE',1,1,0,0,NULL,NULL,NULL,NULL);
            CREATE TABLE ModifierArguments(ModifierId, Name, Value, Type, Extra, SecondExtra);
            INSERT INTO ModifierArguments VALUES ('GOODY_GOLD_SMALL_MODIFIER','Amount','40','ARGTYPE_IDENTITY',NULL,NULL),
                ('GOODY_GOLD_SMALL_MODIFIER','Scale','1','ARGTYPE_IDENTITY',NULL,NULL),
                ('GOODY_GOLD_SMALL_MODIFIER','YieldType','YIELD_GOLD','ARGTYPE_IDENTITY',NULL,NULL),
                ('GOODY_CULTURE_GRANT_ONE_CIVIC_BOOST','Amount','1','ARGTYPE_IDENTITY',NULL,NULL),
                ('GOODY_SCIENCE_GRANT_ONE_TECH_BOOST','Amount','1','ARGTYPE_IDENTITY',NULL,NULL),
                ('GOODY_MILITARY_GRANT_EXPERIENCE','Amount','20','ARGTYPE_IDENTITY',NULL,NULL);
            CREATE TABLE GoodyHutSubTypes(SubTypeGoodyHut, ModifierId);
            INSERT INTO GoodyHutSubTypes VALUES ('GOODYHUT_GRANT_EXPERIENCE','GOODY_MILITARY_GRANT_EXPERIENCE'),
                ('GOODYHUT_ONE_CIVIC_BOOST','GOODY_CULTURE_GRANT_ONE_CIVIC_BOOST'),
                ('GOODYHUT_ONE_TECH_BOOST','GOODY_SCIENCE_GRANT_ONE_TECH_BOOST'),
                ('GOODYHUT_SMALL_GOLD','GOODY_GOLD_SMALL_MODIFIER'), ('MULTIPLE','G'), ('MULTIPLE','A');
        )", nullptr, nullptr, nullptr)) throw std::runtime_error("load village rules");
        auto& rows = const_cast<GameCore::Definition::GoodyHutSubTypeCollection&>(GameCore::Definitions::GetGoodyHutSubTypeDefinitions());
        // The XP2 builder orders by rowid. Keep the original zero-based positions.
        rows.m_Definitions.resize(17);
        auto subtype = [&](unsigned index, const char* name) {
            auto row = std::make_unique<GameCore::Definition::GoodyHutSubType>();
            row->SetSubTypeGoodyHut(name);
            row->SetCollectionIndex(index);
            rows.m_Definitions[index] = std::move(row);
        };
        subtype(2, "GOODYHUT_ONE_CIVIC_BOOST");
        subtype(3, "EMPTY");
        subtype(5, "GOODYHUT_SMALL_GOLD");
        subtype(11, "GOODYHUT_GRANT_EXPERIENCE");
        subtype(15, "GOODYHUT_ONE_TECH_BOOST");
        subtype(16, "MULTIPLE");
    }
};

} // namespace Simulation::Test
