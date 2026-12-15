#include "GameCore/Definition/CivicCollectionBuilder.hpp"
#include "GameCore/Definition/CivicPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/CivicRandomCostCollectionBuilder.hpp"
#include "GameCore/Definition/Civic_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyCollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyRandomCostCollectionBuilder.hpp"
#include "GameCore/Definition/Technology_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/ResearchCatalog.hpp"

#include <iostream>
#include <stdexcept>
#include <unistd.h>

// Test-only writer for a private temporary database.
extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace {

using namespace Simulation;
using namespace Simulation::Research;
using IDs = std::vector<std::int32_t>;

void expect(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

struct Fixture {
    char path[64] = "/tmp/c6-research-?#%-XXXXXX";
    Fixture() {
        const auto file = mkstemp(path);
        expect(file >= 0, "temporary rules file");
        close(file);
    }
    ~Fixture() { unlink(path); }

    void write(const char* sql) const {
        sqlite3* db = nullptr;
        const auto ok = sqlite3_open(path, &db) == 0 && sqlite3_exec(db, sql, nullptr, nullptr, nullptr) == 0;
        sqlite3_close(db);
        expect(ok, "create synthetic rules");
    }
};

void builders(const Fixture& file) {
    using namespace GameCore::Definition;
    Rules::Catalog db(file.path);
    std::unique_ptr<Database::IDatabaseQuery1> query(new Rules::Query(db, "SELECT ?1, ?2, 2.5"));
    expect(query->Bind(1, "rule", true) && query->Bind(2, 31) && query->Step() &&
           std::string(query->GetText(0)) == "rule" && query->GetInt(1) == 31 &&
           query->GetFloat(2) == 2.5f && !query->Step(), "typed catalog query");
    expect(query->Reset() && query->Step() && query->ColumnType(0) == Database::Null &&
           query->ColumnType(1) == Database::Null, "reset clears both bindings");

    Technology tech{};
    tech.SetTechnologyType("TECH_B");
    expect(tech.type_name == "TECH_B" && tech.hash == 468224264u, "technology type");
    tech.SetTechnologyType(nullptr);
    expect(tech.type_name.empty() && tech.hash == 0, "clear technology type");
    GameCore::Definition::Civic civic{};
    civic.SetCivicType("CIVIC_B");
    expect(civic.type_name == "CIVIC_B" && civic.hash == 3108334499u, "civic type");
    civic.SetCivicType(nullptr);
    expect(civic.type_name.empty() && civic.hash == 0, "clear civic type");

    Rules::Query t(db, "SELECT 41, '', 1, -12, 1, 'details', 0, 'unit', 'ERA_B', 'T', 1, 'TECH_B', -3 "
                       "UNION ALL SELECT 7, NULL, 0, 1, 0, NULL, 1, NULL, 'A', 'T', 0, 'B', NULL");
    Rules::Query c(db, "SELECT 42, 'advisor', 0, 'CIVIC_B', 11, '', 1, 'ship', 'ERA_A', 'C', 0, 0 "
                       "UNION ALL SELECT 9, NULL, 1, 'A', 2, NULL, 0, NULL, 'B', 'C', 1, NULL");
    expect(t.Next() && c.Next(), "base rows");
    auto a = std::unique_ptr<Technology>(TechnologyCollectionBuilder::BuildDefinition(&t));
    auto b = std::unique_ptr<Civic>(CivicCollectionBuilder::BuildDefinition(&c));
    expect(a->GetDatabaseRowId() == 41 && a->GetCost() == -12 && a->era_type == "ERA_B" &&
           a->IsRepeatable() && a->hash == 468224264u, "technology row");
    expect(b->GetDatabaseRowId() == 42 && b->GetCost() == 11 && b->era_type == "ERA_A" &&
           !b->IsRepeatable() && b->hash == 3108334499u, "civic row");

    expect(a->name == "T" && a->advisor_type == "" && a->IsBarbarianFree()
           && a->IsCritical() && a->description == "details" && !a->IsEmbarkAll()
           && a->embark_unit_type == "unit" && a->ui_tree_row == -3, "technology columns");
    expect(b->name == "C" && b->advisor_type == "advisor" && !b->IsBarbarianFree()
           && b->description == "" && b->IsEmbarkAll()
           && b->embark_unit_type == "ship" && b->ui_tree_row == 0, "civic columns");
    expect(t.Next() && c.Next(), "nullable rows");
    const auto nullable = [](const auto& row) {
        return !row.advisor_type && !row.description && !row.embark_unit_type && !row.ui_tree_row;
    };
    a.reset(TechnologyCollectionBuilder::BuildDefinition(&t));
    b.reset(CivicCollectionBuilder::BuildDefinition(&c));
    expect(nullable(*a) && nullable(*b), "nulls survive both builders");

    Rules::Query tx(db, "SELECT 0, 1, 0, 'TECH_B'");
    Rules::Query cx(db, "SELECT 13, 'CIVIC_B', 0, 1");
    expect(tx.Next() && cx.Next(), "extension rows");
    auto x = std::unique_ptr<Technology_XP2>(Technology_XP2CollectionBuilder::BuildDefinition(&tx));
    auto y = std::unique_ptr<Civic_XP2>(Civic_XP2CollectionBuilder::BuildDefinition(&cx));
    expect(x->m_DatabaseRowId == 0 && x->IsHiddenUntilPrereqComplete() && !x->IsRandomPrereqs() && x->m_TechnologyType == "TECH_B" &&
           x->GetTypeHash() == 468224264u, "technology extension");
    expect(y->m_DatabaseRowId == 13 && !y->IsHiddenUntilPrereqComplete() && y->IsRandomPrereqs() && y->m_CivicType == "CIVIC_B" &&
           y->GetTypeHash() == 3108334499u, "civic extension");

    Rules::Query tp(db, "SELECT 21, 'TECH_A', 'TECH_B'");
    Rules::Query cp(db, "SELECT 34, 'CIVIC_B', 'CIVIC_A'");
    expect(tp.Next() && cp.Next(), "prerequisite rows");
    auto p = std::unique_ptr<TechnologyPrereq>(TechnologyPrereqCollectionBuilder::BuildDefinition(&tp));
    auto q = std::unique_ptr<CivicPrereq>(CivicPrereqCollectionBuilder::BuildDefinition(&cp));
    expect(p->m_DatabaseRowId == 21 && p->m_Technology == "TECH_B" && p->m_PrereqTech == "TECH_A", "technology link");
    expect(q->m_DatabaseRowId == 34 && q->m_Civic == "CIVIC_B" && q->m_PrereqCivic == "CIVIC_A", "civic link");

    Rules::Query tc(db, "SELECT 89, 111, 'TECH_B'");
    Rules::Query cc(db, "SELECT 144, 'CIVIC_B', 233");
    expect(tc.Next() && cc.Next(), "cost rows");
    auto m = std::unique_ptr<TechnologyRandomCost>(TechnologyRandomCostCollectionBuilder::BuildDefinition(&tc));
    auto n = std::unique_ptr<CivicRandomCost>(CivicRandomCostCollectionBuilder::BuildDefinition(&cc));
    expect(m->m_DatabaseRowId == 89 && m->GetCost() == 111 && m->m_TechnologyType == "TECH_B", "technology random cost");
    expect(n->m_DatabaseRowId == 144 && n->GetCost() == 233 && n->m_CivicType == "CIVIC_B", "civic random cost");
}

void load(const Fixture& file) {
    file.write(R"sql(
        CREATE TABLE Eras(EraType, ChronologyIndex);
        INSERT INTO Eras(rowid, EraType, ChronologyIndex) VALUES (14,'ERA_B',9), (0,'ERA_A',4);
        CREATE TABLE Technologies(TechnologyType, Cost, EraType, Repeatable,
            Name DEFAULT 'test', AdvisorType, Description, EmbarkUnitType, UITreeRow,
            BarbarianFree DEFAULT 0, EmbarkAll DEFAULT 0, Critical DEFAULT 0);
        INSERT INTO Technologies(rowid, TechnologyType, Cost, EraType, Repeatable)
            VALUES (50,'TECH_B',100,'ERA_B',1), (16,'TECH_A',10,'ERA_A',0), (8,'TECH_Z',20,'ERA_A',0);
        CREATE TABLE Technologies_XP2(TechnologyType, HiddenUntilPrereqComplete, RandomPrereqs);
        INSERT INTO Technologies_XP2 VALUES ('TECH_B',1,0);
        CREATE TABLE TechnologyPrereqs(Technology, PrereqTech);
        INSERT INTO TechnologyPrereqs VALUES ('TECH_B','TECH_A'),('TECH_B','TECH_Z');
        CREATE TABLE TechnologyRandomCosts(TechnologyType, Cost);
        INSERT INTO TechnologyRandomCosts VALUES ('TECH_B',70),('TECH_B',60);
        CREATE TABLE Civics(CivicType, Cost, EraType, Repeatable,
            Name DEFAULT 'test', AdvisorType, Description, EmbarkUnitType, UITreeRow,
            BarbarianFree DEFAULT 0, EmbarkAll DEFAULT 0);
        INSERT INTO Civics(CivicType, Cost, EraType, Repeatable) VALUES ('CIVIC_A',10,'ERA_A',0),('CIVIC_B',120,'ERA_B',1);
        CREATE TABLE Civics_XP2(CivicType, HiddenUntilPrereqComplete, RandomPrereqs);
        INSERT INTO Civics_XP2 VALUES ('CIVIC_B',0,1);
        CREATE TABLE CivicPrereqs(Civic, PrereqCivic);
        INSERT INTO CivicPrereqs VALUES ('CIVIC_B','CIVIC_A');
        CREATE TABLE CivicRandomCosts(CivicType, Cost);
        INSERT INTO CivicRandomCosts VALUES ('CIVIC_B',65),('CIVIC_B',70);
        CREATE TABLE GlobalParameters(Name, Value);
        INSERT INTO GlobalParameters VALUES ('TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA','-15'),
           ('TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA','25'),('CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA','-5'),
           ('CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA','10');
    )sql");
    GameCore::Random random;
    random.Initialize(2);
    GameCore::Game::Techs techs;
    techs.BindGameplay(random);
    GameCore::Game::Culture culture;
    LoadResearchCatalog(file.path, techs, culture);
    expect(techs.nodes.empty() && culture.nodes.empty() && !random.calls && random.seed == 2,
           "definition loading leaves graph and gameplay stream untouched");
    expect(techs.eras.size() == 2 && culture.eras.size() == 2 && techs.eras[0].chronology == 4 &&
           culture.eras[1].chronology == 9 && techs.eras[0].technologies == IDs{0,1} &&
           culture.eras[1].civics == IDs{1} && techs.before_era_percent_change == -15 &&
           culture.before_era_percent_change == -5, "ordered era memberships and percentages");
    expect(techs.definitions.size() == 3 && techs.definitions[0].type_name == "TECH_Z" &&
           techs.FindTechnology(468224264u) == &techs.definitions[2] &&
           techs.definitions[2].prerequisites.GetCount() == 2 &&
           techs.definitions[2].prerequisites.At(0)->GetPrereqTechReference() == &techs.definitions[1] &&
           techs.definitions[2].prerequisites.At(1)->GetPrereqTechReference() == &techs.definitions[0] &&
           techs.definitions[2].random_costs == IDs{70,60} &&
           !techs.definitions[0].hidden_until_prereq_complete, "sparse database IDs and ordered tech references");
    expect(culture.definitions.size() == 2 && culture.FindCivic(3108334499u) == &culture.definitions[1] &&
           culture.definitions[1].prerequisites.GetCount() == 1 &&
           culture.definitions[1].prerequisites.At(0)->GetPrereqCivicReference() == &culture.definitions[0] &&
           culture.definitions[1].random_prereqs &&
           culture.definitions[1].random_costs == IDs{65,70}, "ordered civic references");

    techs.boosts = {{2, 40}};
    culture.boosts = {{1, 40}};
    expect(techs.HasBoost(2) && culture.HasBoost(1), "catalog accepts host boost references");
    const auto& technology = techs.definitions[2];
    const auto& civic = culture.definitions[1];
    expect(technology.GetDatabaseRowId() == 50 && technology.GetCollectionIndex() == 2 &&
           technology.GetEraType() == std::string{"ERA_B"} && technology.GetEraReference() == 1 &&
           technology.IsRepeatable() && technology.GetCost() == 100, "loaded technology identity and era");
    expect(civic.GetDatabaseRowId() == 2 && civic.GetCollectionIndex() == 1 &&
           civic.GetEraType() == std::string{"ERA_B"} && civic.GetEraReference() == 1 &&
           civic.IsRepeatable() && civic.GetCost() == 120, "loaded civic identity and era");

    techs.current_era = culture.current_era = 0;
    culture.InitializeNewGame(random);
    expect(random.calls == 3 && random.seed == 2818548041u && culture.nodes[1].GetPrereqs() == GameCore::Game::CivicList{GameCore::CivicTypes{0}} &&
           culture.GetCivicCost(1, true) == 70 && culture.GetCivicCost(1) == 77, "random civic and era cost");
    techs.InitializeNewGame();
    expect(random.calls == 4 && random.seed == 2993822286u && techs.nodes[2].GetPrereqs() == GameCore::Game::TechList{GameCore::TechTypes{1}, GameCore::TechTypes{0}} &&
           techs.GetTechCost(2, true) == 60 && techs.GetTechCost(2) == 75, "random technology and era cost");
    GameCore::Player::Techs player(techs);
    GameCore::Player::Culture civ(culture);
    expect(!player.CanResearch(techs, 2) && !player.IsTechRevealed(techs, 2) &&
           !civ.CanProgress(culture, 1), "unmet prerequisites");
    player.acquired[1] = true;
    expect(player.IsTechRevealed(techs, 2) && !player.CanResearch(techs, 2), "one prerequisite reveals");
    player.acquired[0] = player.acquired[2] = true;
    civ.acquired[0] = civ.acquired[1] = true;
    expect(player.CanResearch(techs, 2) && civ.CanProgress(culture, 1), "repeatable definitions");
    try {
        LoadResearchCatalog(file.path, techs, culture);
        throw std::runtime_error("replaced live definitions");
    } catch (const std::logic_error&) {}
    expect(random.calls == 4 && random.seed == 2993822286u && techs.GetTechCost(2) == 75 &&
           culture.GetCivicCost(1) == 77, "rejected reload preserves graphs and gameplay RNG");
}

void reject(const Fixture& file) {
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    techs.definitions = {{67}};
    culture.definitions = {{89}};
    const auto rejected = [&] {
        try {
            LoadResearchCatalog(file.path, techs, culture);
        } catch (const std::runtime_error&) {
            expect(techs.definitions.size() == 1 && techs.definitions.front().cost == 67 &&
                   culture.definitions.size() == 1 && culture.definitions.front().cost == 89 &&
                   techs.eras.empty() && culture.eras.empty(), "failed load preserves both managers");
            return;
        }
        throw std::runtime_error("accepted malformed research catalog");
    };
    file.write("UPDATE CivicPrereqs SET PrereqCivic='CIVIC_UNKNOWN'");
    rejected();
    file.write("UPDATE CivicPrereqs SET PrereqCivic='CIVIC_A'; UPDATE Civics_XP2 SET RandomPrereqs=2");
    rejected();
    file.write("UPDATE Civics_XP2 SET RandomPrereqs=1; UPDATE TechnologyRandomCosts SET Cost=2147483648");
    rejected();
    file.write("UPDATE TechnologyRandomCosts SET Cost=10; UPDATE GlobalParameters SET Value='10%';");
    rejected();
    file.write("UPDATE GlobalParameters SET Value='10'; DROP TABLE Civics_XP2");
    rejected();
}

} // namespace

int main() {
    try {
        Fixture file;
        builders(file);
        load(file);
        reject(file);
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
