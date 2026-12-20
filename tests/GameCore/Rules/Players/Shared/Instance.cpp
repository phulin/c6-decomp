#include "GameCore/Rules/Players/Shared/Instance.hpp"

// XP2 test 0x26ae6b0 Instance::Instance

#include "Database/Sqlite.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Formation/State.hpp"
#include "Simulation/Movement/Unit.hpp"

#include <stdexcept>
#include <string_view>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

void TestAgendaName() {
    sqlite3* raw = nullptr;
    if (sqlite3_open(":memory:", &raw)) throw std::runtime_error("agenda database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    if (sqlite3_exec(raw, R"(
        CREATE TABLE TraitModifiers(TraitType TEXT, ModifierID TEXT);
        CREATE TABLE AgendaTraits(AgendaType TEXT, TraitType TEXT);
        INSERT INTO TraitModifiers VALUES ('OTHER','MOD'),('TRAIT','MOD');
        INSERT INTO AgendaTraits VALUES ('MISSING','TRAIT'),('AGENDA','TRAIT');
    )", nullptr, nullptr, nullptr)) throw std::runtime_error("agenda seed");
    Simulation::Test::DefinitionContext host;
    host.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    auto& repo = host.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto agenda = std::make_unique<GameCore::Definition::Agenda>();
    agenda->m_AgendaTypeHash = GameCore::Utilities::MakeHash("AGENDA");
    agenda->m_Name = "LOC_AGENDA";
    const_cast<GameCore::Definition::AgendaCollection&>(repo->GetAgendaDefinitions()).push_back(std::move(agenda));
    GameCore::Map::IInstance map(2, 2, false, false);
    GameCore::Formation::Instance formation;
    Simulation::Movement::Units units;
    GameCore::Rules::Players::Shared::Instance rules{map, formation, units, 0, 0};
    const auto* found = rules.GetAgendaName("MOD");
    if (!found || std::string_view(found) != "LOC_AGENDA" || rules.GetAgendaName("unknown") ||
        rules.GetAgendaName(nullptr)) throw std::runtime_error("agenda lookup by trait");
}
