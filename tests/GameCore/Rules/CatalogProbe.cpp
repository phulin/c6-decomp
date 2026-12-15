#include "DefinitionContext.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace {
using GameCore::Utilities::MakeHash;

int index_of(const auto* row) {
    return row ? static_cast<int>(row->GetCollectionIndex()) : -1;
}

// Technology and Civic retain the resolved era index directly.
int index_of(std::int32_t index) { return index; }

void properties(const GameCore::Definition::Civilization& row) {
    for (auto key : {MakeHash("CityStateCategory"), MakeHash("CityStateCategor"), 0u, UINT32_MAX}) {
        const auto* found = row.FindProperty(key);
        const auto& value = row.GetProperty(key);
        const auto* text = value.AsString();
        std::cout << ' ' << (found != nullptr) << ' ' << (found == &value) << ' ' << static_cast<int>(value.GetType())
                  << ' ' << (text ? text : "-");
    }
}

void collection(const char* type, bool names, const auto& rows, auto extra) {
    const auto size = rows.GetCount();
    std::cout << type << ' ' << size;
    for (auto n : {0u, size, size + 1, 0x80000000u, UINT32_MAX}) {
        std::cout << ' ' << index_of(rows.At(n)) << ' ' << index_of(rows.AtRow(static_cast<int>(n)))
                  << ' ' << index_of(rows.Find(n));
        if (names) std::cout << ' ' << rows.FindIndex(n);
    }
    std::cout << '\n';
    for (unsigned i = 0; i < size; ++i) {
        const auto* row = rows.At(i);
        if (!row || !row->GetTypeName()) throw std::runtime_error(type);
        const auto* text = row->GetTypeName();
        std::cout << type << ' ' << text << ' ' << row->GetCollectionIndex() << ' ' << row->GetDatabaseRowId()
                  << ' ' << row->GetTypeHash() << ' ' << MakeHash(text)
                  << ' ' << (rows.AtRow(row->GetDatabaseRowId()) == row)
                  << ' ' << (rows.Find(i) == row) << ' ' << (rows.Find(row->GetTypeHash()) == row);
        if (names) {
            std::string truncated(text), lower(text);
            if (truncated.empty()) throw std::runtime_error(type);
            truncated.pop_back();
            if (lower.front() >= 'A' && lower.front() <= 'Z') lower.front() += 'a' - 'A';
            std::cout << ' ' << rows.FindIndex(i) << ' ' << rows.FindIndex(row->GetTypeHash());
            for (auto* query : {text, truncated.c_str(), lower.c_str(), "", "C6_MISSING"})
                std::cout << ' ' << MakeHash(query) << ' ' << index_of(rows.Find(query))
                          << ' ' << rows.FindIndex(query);
        }
        extra(*row);
        std::cout << '\n';
    }
}
} // namespace

void compare_catalog(const char* path) {
    sqlite3* raw = nullptr;
    constexpr int read_only = 1;
    const auto rc = sqlite3_open_v2(path, &raw, read_only, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    if (rc) throw std::runtime_error("open stock gameplay database");
    Simulation::Test::DefinitionContext fixture;
    auto& context = fixture.context;
    context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(db.get()));
    context.LoadCatalogs();
    const auto& repo = *context.GetDefinitions();
#define COLLECTION(Type, Names, Fields) \
    collection(#Type, Names, repo.Get##Type##Definitions(), []([[maybe_unused]] const auto& row) { Fields });
#define VALUE(Field) std::cout << ' ' << row.Get##Field();
#define LINK(Field, Target) std::cout << ' ' << index_of(row.Get##Field##Reference());
#define PROPERTIES() properties(row);
#include "rules_catalog.inc"
#undef COLLECTION
#undef VALUE
#undef LINK
#undef PROPERTIES
    context.ShutdownGame();
    context.Uninitialize();
}
