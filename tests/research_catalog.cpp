#include "c6/research_catalog.hpp"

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

using namespace c6;
using namespace c6::research;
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
    rules::Catalog db(file.path);
    Technology tech{};
    tech.SetTechnologyType("TECH_B");
    expect(tech.type_name == "TECH_B" && tech.hash == 468224264u, "technology type");
    tech.SetTechnologyType(nullptr);
    expect(tech.type_name.empty() && tech.hash == 0, "clear technology type");
    civics::Civic civic{};
    civic.SetCivicType("CIVIC_B");
    expect(civic.type_name == "CIVIC_B" && civic.hash == 3108334499u, "civic type");
    civic.SetCivicType(nullptr);
    expect(civic.type_name.empty() && civic.hash == 0, "clear civic type");

    rules::Query t(db, "SELECT 41, -12, 'ERA_B', 1, 'TECH_B'");
    rules::Query c(db, "SELECT 42, 'CIVIC_B', 11, 'ERA_A', 0");
    expect(t.Next() && c.Next(), "base rows");
    auto a = catalog::BuildTechnology(t);
    auto b = catalog::BuildCivic(c);
    expect(a.row_id == 41 && a.definition.GetCost() == -12 && a.era == "ERA_B" &&
           a.definition.repeatable && a.definition.hash == 468224264u, "technology row");
    expect(b.row_id == 42 && b.definition.cost == 11 && b.era == "ERA_A" &&
           !b.definition.repeatable && b.definition.hash == 3108334499u, "civic row");

    rules::Query tx(db, "SELECT 0, 1, 0, 'TECH_B'");
    rules::Query cx(db, "SELECT 13, 'CIVIC_B', 0, 1");
    expect(tx.Next() && cx.Next(), "extension rows");
    auto x = catalog::BuildTechnologyXP2(tx);
    auto y = catalog::BuildCivicXP2(cx);
    expect(x.row_id == 0 && x.hidden && !x.random_prereqs && x.type == "TECH_B" &&
           x.hash == a.definition.hash, "technology extension");
    expect(y.row_id == 13 && !y.hidden && y.random_prereqs && y.type == "CIVIC_B" &&
           y.hash == b.definition.hash, "civic extension");

    rules::Query tp(db, "SELECT 21, 'TECH_A', 'TECH_B'");
    rules::Query cp(db, "SELECT 34, 'CIVIC_B', 'CIVIC_A'");
    expect(tp.Next() && cp.Next(), "prerequisite rows");
    auto p = catalog::BuildTechnologyPrereq(tp);
    auto q = catalog::BuildCivicPrereq(cp);
    expect(p.row_id == 21 && p.type == "TECH_B" && p.prerequisite == "TECH_A", "technology link");
    expect(q.row_id == 34 && q.type == "CIVIC_B" && q.prerequisite == "CIVIC_A", "civic link");

    rules::Query tc(db, "SELECT 89, 111, 'TECH_B'");
    rules::Query cc(db, "SELECT 144, 'CIVIC_B', 233");
    expect(tc.Next() && cc.Next(), "cost rows");
    auto m = catalog::BuildTechnologyRandomCost(tc);
    auto n = catalog::BuildCivicRandomCost(cc);
    expect(m.row_id == 89 && m.cost == 111 && m.type == "TECH_B", "technology random cost");
    expect(n.row_id == 144 && n.cost == 233 && n.type == "CIVIC_B", "civic random cost");
}

void load(const Fixture& file) {
    file.write(R"sql(
        CREATE TABLE Eras(EraType, ChronologyIndex);
        INSERT INTO Eras(rowid, EraType, ChronologyIndex) VALUES (14,'ERA_B',9), (0,'ERA_A',4);
        CREATE TABLE Technologies(TechnologyType, Cost, EraType, Repeatable);
        INSERT INTO Technologies(rowid, TechnologyType, Cost, EraType, Repeatable)
            VALUES (50,'TECH_B',100,'ERA_B',1), (16,'TECH_A',10,'ERA_A',0), (8,'TECH_Z',20,'ERA_A',0);
        CREATE TABLE Technologies_XP2(TechnologyType, HiddenUntilPrereqComplete, RandomPrereqs);
        INSERT INTO Technologies_XP2 VALUES ('TECH_B',1,0);
        CREATE TABLE TechnologyPrereqs(Technology, PrereqTech);
        INSERT INTO TechnologyPrereqs VALUES ('TECH_B','TECH_A'),('TECH_B','TECH_Z');
        CREATE TABLE TechnologyRandomCosts(TechnologyType, Cost);
        INSERT INTO TechnologyRandomCosts VALUES ('TECH_B',70),('TECH_B',60);
        CREATE TABLE Civics(CivicType, Cost, EraType, Repeatable);
        INSERT INTO Civics VALUES ('CIVIC_A',10,'ERA_A',0),('CIVIC_B',120,'ERA_B',1);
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
    Random random;
    random.Initialize(2);
    GameTechs techs;
    techs.Initialize(&random);
    civics::GameCulture culture;
    LoadResearchCatalog(file.path, techs, culture);
    expect(techs.nodes.empty() && culture.nodes.empty() && !random.calls && random.seed == 2,
           "definition loading leaves graph and gameplay stream untouched");
    expect(techs.eras.size() == 2 && culture.eras.size() == 2 && techs.eras[0].chronology == 4 &&
           culture.eras[1].chronology == 9 && techs.eras[0].technologies == IDs{0,1} &&
           culture.eras[1].civics == IDs{1} && techs.before_era_percent_change == -15 &&
           culture.before_era_percent_change == -5, "ordered era memberships and percentages");
    expect(techs.definitions.size() == 3 && techs.definitions[0].type_name == "TECH_Z" &&
           techs.FindTechnology(468224264u) == &techs.definitions[2] &&
           techs.definitions[2].prerequisites == IDs{1,0} && techs.definitions[2].random_costs == IDs{70,60} &&
           !techs.definitions[0].hidden_until_prereq_complete, "sparse database IDs and ordered tech references");
    expect(culture.definitions.size() == 2 && culture.FindCivic(3108334499u) == &culture.definitions[1] &&
           culture.definitions[1].prerequisites == IDs{0} && culture.definitions[1].random_prereqs &&
           culture.definitions[1].random_costs == IDs{65,70}, "ordered civic references");

    techs.current_era = culture.current_era = 0;
    culture.InitializeNewGame(random);
    expect(random.calls == 3 && random.seed == 2818548041u && culture.nodes[1].prerequisites == IDs{0} &&
           culture.GetCivicCost(1, true) == 70 && culture.GetCivicCost(1) == 77, "random civic and era cost");
    techs.InitializeNewGame();
    expect(random.calls == 4 && random.seed == 2993822286u && techs.nodes[2].prerequisites == IDs{1,0} &&
           techs.GetTechCost(2, true) == 60 && techs.GetTechCost(2) == 75, "random technology and era cost");
    PlayerTechs player(techs);
    civics::PlayerCulture civ(culture);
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
    GameTechs techs;
    civics::GameCulture culture;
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

#if 0 // XP2 scaffold
// GameCore::Definition::CivicCollectionBuilder
// XP2 test 0x21ef520
void test_0x21ef520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef520";
}
// XP2 test 0x21ef530
void test_0x21ef530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereqCollectionBuilder
// XP2 test 0x21ef6e0
void test_0x21ef6e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef6e0";
}
// XP2 test 0x21ef6f0
void test_0x21ef6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef6f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicRandomCostCollectionBuilder
// XP2 test 0x21ef7e0
void test_0x21ef7e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef7e0";
}
// XP2 test 0x21ef7f0
void test_0x21ef7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef7f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Civic_XP2CollectionBuilder
// XP2 test 0x21ef910
void test_0x21ef910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef910";
}
// XP2 test 0x21ef920
void test_0x21ef920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyCollectionBuilder
// XP2 test 0x22198c0
void test_0x22198c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22198c0";
}
// XP2 test 0x22198d0
void test_0x22198d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22198d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyPrereqCollectionBuilder
// XP2 test 0x22199c0
void test_0x22199c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22199c0";
}
// XP2 test 0x22199d0
void test_0x22199d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22199d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyRandomCostCollectionBuilder
// XP2 test 0x2219aa0
void test_0x2219aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2219aa0";
}
// XP2 test 0x2219ab0
void test_0x2219ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2219ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Technology_XP2CollectionBuilder
// XP2 test 0x2219bc0
void test_0x2219bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2219bc0";
}
// XP2 test 0x2219bd0
void test_0x2219bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2219bd0";
}
#endif // XP2 scaffold
