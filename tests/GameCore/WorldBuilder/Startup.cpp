#include "../../Database/Connection.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "CivTech/Libs/Types/Types_GUID.h"

#include <cassert>
#include <cstdlib>
#include <string>
#include <vector>

namespace Platform {
void ClearGUID(::Types::GUID& id) { id = {}; }
}

namespace {

std::vector<std::string> calls;

struct Connection final : Test::ConnectionBase {
    std::string name;
    int count = 0;

    explicit Connection(const char* label) : name(label) {}
    int QueryCount() const override { calls.push_back(name + " count"); return count; }
    const char* QuerySQL(int index) const override {
        assert(index >= 0 && index < count);
        return index == 0 ? "SELECT 1" : "SELECT 2";
    }
    void LogWarning(const char* text) const override { calls.push_back(name + " " + text); }
    void LogMessage(const char* text) const override { calls.push_back(name + " " + text); }
    void Close() override { calls.push_back(name + " close"); }
    void Destroy() override { calls.push_back(name + " release"); }
};

Connection primary("primary");
Connection bootstrap("bootstrap");

// Supplies the connections without opening any files. An explicit
// instantiation may name the private members it sets.
void Open(GameCore::WorldBuilder::SerializationDatabase& database);

template<auto Bootstrap, auto Primary>
struct Connections {
    friend void Open(GameCore::WorldBuilder::SerializationDatabase& database) {
        (database.*Bootstrap).reset(&bootstrap);
        (database.*Primary).reset(&primary);
    }
};
template struct Connections<&GameCore::WorldBuilder::SerializationDatabase::m_BootstrapConnection,
                            &GameCore::WorldBuilder::SerializationDatabase::m_DatabaseConnection>;

} // namespace

namespace GameCore::WorldBuilder {

// No editor values should be present in this test.
ValueEntry::~ValueEntry() { std::abort(); }

void ChangedObjects::Clear() {}

// An unopened database must never reach any of the state readers.
bool Player::Serializer::ReadGameStateAttributes(IDatabasePtr) { std::abort(); }
bool Map::Serializer::Read(IDatabasePtr) { std::abort(); }
bool City::Serializer::Read(IDatabasePtr) { std::abort(); }
bool Unit::Serializer::Read(IDatabasePtr) { std::abort(); }
bool Mod::Serializer::Read(IDatabasePtr) { std::abort(); }
bool Map::Serializer::ReadRequiredConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig) { std::abort(); }
bool Player::Serializer::ReadRequiredConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig) { std::abort(); }

} // namespace GameCore::WorldBuilder

int main() {
    using namespace GameCore::WorldBuilder;
    SerializationDatabase database;
    assert(!database.IsIntialized());
    assert(database.GetDatabaseConnection() == nullptr);
    assert(database.Uninitialize());
    assert(database.Uninitialize());
    assert(!database.IsIntialized());
    auto* opened = new SerializationDatabase;
    Open(*opened);
    assert(opened->IsIntialized());
    assert(opened->GetDatabaseConnection() == &primary);
    primary.count = 2;
    bootstrap.count = 1;
    delete opened;
    assert((calls == std::vector<std::string>{
        "bootstrap count", "bootstrap Attempting to shutdown database with outstanding queries.",
        "bootstrap close", "bootstrap release",
        "primary count", "primary Attempting to shutdown database with outstanding queries.",
        "primary Outstanding query: SELECT 1", "primary Outstanding query: SELECT 2",
        "primary close", "primary release"
    }));

    calls.clear();
    primary.count = bootstrap.count = 0;
    {
        SerializationDatabase clean;
        Open(clean);
        assert(clean.Uninitialize());
        assert(!clean.IsIntialized());
        assert(clean.GetDatabaseConnection() == nullptr);
        assert(clean.Uninitialize());
    }
    assert((calls == std::vector<std::string>{
        "primary count", "primary close", "primary release",
        "bootstrap count", "bootstrap close", "bootstrap release"
    }));

    Manager manager;
    assert(manager.GetSerializationDatabase() == nullptr);
    assert(!manager.ReadGameStateFromSerializationDatabase());
    assert(!manager.IsGenerating());
    assert(!manager.IsUnserializing());
}
