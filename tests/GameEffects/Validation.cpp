#include "GameEffects/Validation.hpp"

// XP2 test 0x233d8d0 Validation::LogAllReferences

#include "Database/Sqlite.hpp"
#include "DefinitionContext.hpp"
#include "EffectOwnerFixture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Instance.hpp"

struct sqlite3_stmt;
extern "C" sqlite3_stmt* sqlite3_next_stmt(sqlite3*, sqlite3_stmt*);
extern "C" int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);

namespace {
void CheckReferences() {
    OwnerFixture f;
    auto& pool = f.objects.pool;
    auto city = f.objects.MakeObject(&f.city);
    auto district = f.objects.MakeObject(f.district.native);
    auto player = f.objects.MakeObject(&f.game.players[0]);
    pool.Append(std::make_shared<GameEffects::Objects::ModifierObject>(-1));
    int warnings = 0;
    std::vector<Simulation::Modifiers::Object> reports;
    GameEffects::Validation validation{pool, 2, [&] { ++warnings; },
        [&](const auto& object) { reports.push_back(object); }};
    check(!validation.Check_NoCityReferences(&f.city) &&
          !validation.Check_NoDistrictReferences(f.district.native) &&
          !validation.Check_NoPlayerReferences(&f.game.players[0]) &&
          !warnings && reports.empty(), "priority gate");
    validation.log_priority = 3;
    check(validation.Check_NoCityReferences(&f.city) == 2 && warnings == 1 &&
          reports == std::vector{city, district}, "district references parent city");
    reports.clear();
    check(validation.Check_NoDistrictReferences(f.district.native) == 1 && warnings == 2 &&
          reports == std::vector{district}, "district only");
    reports.clear();
    check(validation.Check_NoPlayerReferences(&f.game.players[0]) == 3 && warnings == 3 &&
          reports == std::vector{city, district, player}, "player references in pool order");
    reports.clear();
    check(!validation.Check_NoPlayerReferences(&f.game.players[1]) && warnings == 3 &&
          reports.empty(), "unrelated player");
}
} // namespace

void CheckValidation(sqlite3* raw) {
    CheckReferences();
    Simulation::Test::DefinitionContext context;
    context.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    auto execute = [&](const std::string& sql) {
        check(sqlite3_exec(raw, sql.c_str(), nullptr, nullptr, nullptr) == 0, sql.c_str());
    };
    check(context.context.InitializeDatabase(nullptr) &&
          context.context.InitializeDatabase(context.context.m_pGameplayDatabase.get()), "database initialization");
    {
        std::unique_ptr<Database::IDatabaseQuery1> query(context.context.m_pGameplayDatabase->Query(
            "SELECT count(*) FROM GameEffects WHERE Type='REQUIREMENTSET_TEST_ALL'", -1));
        check(query && query->Step() && query->GetInt(0) == 2, "production writer dispatch");
    }
    GameEffects::ObjectPool pool;
    GameEffects::Instance game(pool);
    GameEffects::Validation validation(game);
    validation.log_priority = 3;
    std::vector<std::string> log;
    auto statements = [&] {
        int count = 0;
        for (auto* stmt = sqlite3_next_stmt(raw, nullptr); stmt; stmt = sqlite3_next_stmt(raw, stmt))
            ++count;
        return count;
    };
    validation.message = [&](const auto& text) { log.push_back(text); };
    validation.missing_type = [&](const auto& type) {
        check(statements() == 3, "first three queries prepared before stepping");
        log.push_back(type);
    };
    validation.wrong_kind = [&](const auto& type, const auto& kind) {
        check(statements() == 6, "both sets of queries retained through kind checks");
        log.push_back(type + "/" + kind);
    };
    validation.invalid_modifier = [&](const auto& key, const auto& detail) {
        log.push_back(key + "/" + detail);
    };
    validation.PreInit_Database_CheckDynamicModifiers();
    check(log.empty(), "failed query preparation");
    execute("CREATE TABLE DynamicModifiers(ModifierType, CollectionType, EffectType);"
            "INSERT INTO Types VALUES('M','KIND_MODIFIER',11), ('UNBOUND','KIND_EFFECT',12);"
            "INSERT INTO DynamicModifiers VALUES ('M','COLLECTION_OWNER','EFFECT_ADJUST_GLOBAL_WMD_STOCKPILE'),"
            "('UNBOUND','badCollection','badEffect'), ('missing','badCollection',NULL);");
    validation.PreInit_Database_CheckDynamicModifiers();
    check(statements() == 0 && log == std::vector<std::string>{"missing", "badCollection", "badCollection", "badEffect",
          "missing/KIND_MODIFIER", "badCollection/KIND_COLLECTION", "badCollection/KIND_COLLECTION",
          "badEffect/KIND_EFFECT"}, "second pass reuses missing queries, including duplicates");
    log.clear();
    using GameCore::Utilities::MakeHash;
    execute("UPDATE Types SET Hash=" + std::to_string(MakeHash("COLLECTION_OWNER")) +
            " WHERE Type='COLLECTION_OWNER'; UPDATE Types SET Hash=" +
            std::to_string(MakeHash("EFFECT_ADJUST_GLOBAL_WMD_STOCKPILE")) +
            " WHERE Type='EFFECT_ADJUST_GLOBAL_WMD_STOCKPILE';");
    execute("CREATE TABLE Modifiers(ModifierId, ModifierType, RunOnce, Permanent, NewOnly, Repeatable, "
            "OwnerRequirementSetId, SubjectRequirementSetId, OwnerStackLimit, SubjectStackLimit);"
            "CREATE TABLE ModifierArguments(ModifierId, Name, Value, Type, Extra, SecondExtra);"
            "INSERT INTO Modifiers(ModifierId,ModifierType) VALUES('A','M'),('Z','UNBOUND');");
    game.Initialize();
    auto& system = game.GetModifierSystem();
    check(system.GetModifierDefinition("A") && system.GetModifierDefinition("Z") &&
          system.GetLibrary().GetModifierFactoryByType(11) && !system.GetLibrary().GetModifierFactoryByType(12),
          "cached definitions and selected factory");
    validation.PostInit_CheckCachedModifierDefinitions();
    check(log == std::vector<std::string>{"Checking Cached Modifier Definitions...", "Modifier <A> is valid.",
          "Z/Cannot find modifier type in DynamicModifiers.", "Finished Checking."}, "cached validation order");
    log.clear();
    validation.log_priority = 1;
    validation.PostInit_CheckCachedModifierDefinitions();
    check(log == std::vector<std::string>{"Z/Cannot find modifier type in DynamicModifiers."},
          "invalid definition still reaches logging boundary");
}
