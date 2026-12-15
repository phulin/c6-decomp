#include "Database/Sqlite.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <cstddef>
#include <stdexcept>
#include <string_view>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace GameCore::Definition {

static void check(bool ok, const char* what) {
    if (!ok) throw std::runtime_error(what);
}

struct RepositoryTest {
    static void getters() {
        using Context::Globals;
        static_assert(sizeof(Repository) == 0x2e80);
        check(!Globals::GetContext() && !Globals::EditContext(), "unbound context");
        Simulation::Test::DefinitionContext fixture;
        auto& context = fixture.context;
        check(Globals::GetContext() == &context && Globals::EditContext() == &context &&
              !context.GetDefinitions() && !Globals::GetDefinitions(), "context before startup");
        context.m_pkDefinitions = std::make_unique<Repository>();
        const Repository& repo = *context.m_pkDefinitions;
        check(context.GetDefinitions() == &repo && Globals::GetDefinitions() == &repo, "owned repository");
        const auto base = reinterpret_cast<std::uintptr_t>(&repo);
#define CHECK_COLLECTION(Row, Offset, Table) \
        check(reinterpret_cast<std::uintptr_t>(&repo.Get##Row##Definitions()) == base + Offset && \
              &repo.Get##Row##Definitions() == &Definitions::Get##Row##Definitions() && \
              repo.Get##Row##Definitions().GetCount() == 0, #Row);
#include "Collections.inc"
#undef CHECK_COLLECTION
        initialization_switch(fixture.stream, repo);
        context.m_pkDefinitions.reset();
        check(!Globals::GetDefinitions(), "released repository");
    }

    static void initialization_switch(Simulation::Initialization::GameStream& stream, const Repository& previous) {
        GameCore::Context::Instance other{stream};
        other.m_pkDefinitions = std::make_unique<Repository>();
        auto* original = std::exchange(Context::Globals::ms_pkCurrentContext, &other);
        check(&Definitions::GetYieldDefinitions() != &previous.GetYieldDefinitions() &&
              &Definitions::GetYieldDefinitions() == &other.GetDefinitions()->GetYieldDefinitions(),
              "lookups follow context switches");
        Context::Globals::ms_pkCurrentContext = original;
    }

    struct Connection : Database::IDatabaseConnection1 {
        Database::SQLiteConnection sqlite;
        std::vector<std::string_view> queries;
        explicit Connection(sqlite3* db) : sqlite(db) {}
        void Destroy() override { std::terminate(); }
        Database::IDatabaseQuery1* Query(const char* sql, int length) override {
            check(length == -1, "SQL length");
            queries.emplace_back(sql);
            return sqlite.Query(sql, length);
        }
    };

    struct OwnedConnection final : Connection {
        std::vector<int>& released;
        int id;
        OwnedConnection(sqlite3* db, std::vector<int>& released, int id)
            : Connection(db), released(released), id(id) {}
        void Destroy() override {
            released.push_back(id);
            std::destroy_at(this);
            ::operator delete(this);
        }
    };

    struct CatalogProbe final : Yield {
        bool& observed;
        bool replacing;
        CatalogProbe(bool& observed, bool replacing) : observed(observed), replacing(replacing) {}
        ~CatalogProbe() override {
            using Context::Globals;
            const auto* current = Globals::GetDefinitions();
            observed = (replacing ? current && current->GetYieldDefinitions().size() == 0 : !current)
                && Globals::GetTags() && Globals::GetContext()->GetCapabilities();
        }
    };

    struct Logging : Interfaces::ILoggingManager1, Context::Globals {
        // GetLogFile only forwards this opaque identity.
        std::max_align_t token{};
        Interfaces::ILogFile1* file() { return reinterpret_cast<Interfaces::ILogFile1*>(&token); }
        unsigned int calls = 0;
        Logging() { ms_pkLoggingManager = this; }
        ~Logging() { ms_pkLoggingManager = nullptr; }
        void SetLogFileName(unsigned int id, const wchar_t* name, unsigned int options, const char* header) override {
            check(!GetContext() && id == 0x2a318542 && std::wstring_view(name) == L"GameCore.log" &&
                  options == 5 && !header, "configure logging before publishing the context");
            ++calls;
        }
        Interfaces::ILogFile1* GetLogFile(unsigned int id) override {
            check(id == 0x2a318542, "game log identifier");
            return file();
        }
    };

    static void lifecycle() {
        using Context::Globals;
        sqlite3* db = nullptr;
        check(sqlite3_open(":memory:", &db) == 0, "open gameplay database");
        check(sqlite3_exec(db, R"(
            CREATE TABLE TypeProperties(Type, Name, Value);
            CREATE TABLE GameCapabilities(GameCapability);
            INSERT INTO GameCapabilities VALUES ('CAP'), ('UNKNOWN');
            CREATE TABLE Types(Type, Hash, Kind);
            INSERT INTO Types VALUES ('CAP', -5, 'KIND_CAPABILITY'), ('UNIT', 44, 'KIND_UNIT');
            CREATE TABLE TypeTags(Type, Tag);
            INSERT INTO TypeTags VALUES ('UNIT', 'Z'), ('UNIT', 'A'), ('UNIT', 'UNKNOWN'), ('UNKNOWN', 'Z');
            CREATE TABLE Vocabularies(Vocabulary);
            INSERT INTO Vocabularies VALUES ('VOCAB');
            CREATE TABLE Tags(Tag, Vocabulary);
            INSERT INTO Tags VALUES ('Z', 'VOCAB'), ('UNKNOWN', 'MISSING'), ('A', 'VOCAB');
            CREATE TABLE Yields(DefaultValue, IconString, Name, OccupiedCityChange, YieldType);
            INSERT INTO Yields VALUES (1, '', '', 0, 'YIELD_GOLD'), (2, '', '', 0, 'YIELD_FOOD');
        )", nullptr, nullptr, nullptr) == 0, "seed gameplay catalogs");
        check(!GameCore::Game::Capabilities::Manager::HasInstance() && &GameCore::Game::Capabilities::Manager::GetInstance() == &GameCore::Game::Capabilities::Manager::Get(nullptr), "no context");
        Simulation::Test::DefinitionContext fixture;
        Globals::ms_pkCurrentContext = nullptr;
        check(!Globals::GetLogging() && !Globals::GetLogFile(), "no logging manager");
        Logging logging;
        GameCore::Game::Capabilities::Manager previous;
        fixture.game.capability_manager = &previous;
        std::vector<int> released;
        bool replaced = false, shutdown = false;
        {
            Context::Instance context{fixture.stream};
            auto config = std::make_unique<OwnedConnection>(db, released, 1);
            auto gameplay = std::make_unique<OwnedConnection>(db, released, 2);
            auto* config_db = config.get();
            auto* game_db = gameplay.get();
            check(!context.IsInitialized() && !context.GetConfigurationDatabase() &&
                  !context.GetGameplayDatabase() && !context.GetCapabilities() && !context.GetTags(), "empty owner");
            check(context.Initialize(std::move(config), std::move(gameplay)) && context.IsInitialized() &&
                  context.Initialize({}, {}) && Globals::GetContext() == &context, "idempotent initialization");
            check(Globals::GetLogging() == &logging && Globals::GetLogFile() == logging.file() && logging.calls == 1,
                  "configure the game log once");
            check(&context.GetConfiguration() == &fixture.config && &context.EditConfiguration() == &fixture.config &&
                  Globals::GetConfiguration() == &fixture.config && Globals::EditConfiguration() == &fixture.config,
                  "shared configuration");
            check(AI::IsActive(), "simulation runs outside the editor");
            fixture.config.world_builder = true;
            check(!AI::IsActive(), "World Builder suppresses AI");
            fixture.config.world_builder = false;
            check(AI::IsActive(), "AI reads the current configuration");
            check(Globals::GetConfigurationDatabase() == config_db && Globals::GetGameplayDatabase() == game_db &&
                  !GameCore::Game::Capabilities::Manager::HasInstance() && !Globals::GetTags(), "game not started");
            context.indices.SetNoVersion();
            check(!context.GetGame(), "no game before startup");
            context.StartupGame();
            auto* game = context.GetGame();
            const auto& current = context;
            check(game && current.GetGame() == game && Globals::GetGame() == game &&
                  Globals::EditGame() == game && Globals::GetParameters() == &game->GetParameters() &&
                  &game->components->GetParent() == &context && game->components->rules &&
                  game->components->ActiveManager() && game->components->map &&
                  &context.GetStream().game == &game->components->state->game &&
                  context.GetStream().game.capability_manager == context.GetCapabilities(),
                  "base game owns registered services and publishes the parameter object");
            check(config_db->queries.empty() && game_db->queries.size() == 9 + 1499 &&
                  game_db->queries[0] == "SELECT Count(*) FROM GameCapabilities" &&
                  game_db->queries[8] == "SELECT Type, Tag from TypeTags", "gameplay database and query order");
            check(GameCore::Game::Capabilities::Manager::HasInstance() && &GameCore::Game::Capabilities::Manager::GetInstance() == context.GetCapabilities() &&
                  context.EditCapabilities() == fixture.game.capability_manager &&
                  fixture.game.capability_manager->HasCapability(0xfffffffbU), "capability binding and unsigned hash");
            check(Globals::GetTags() == context.GetTags() && context.GetTags()->HasTag(44u, "Z") &&
                  context.GetTags()->HasTag("UNIT", "A") && !context.GetTags()->HasTag("UNIT", "UNKNOWN"),
                  "tag lookup and missing vocabulary");
            context.indices.SetNoVersion();
            context.indices.Initialize();
            check(context.indices.GetVersion() == 1 && context.indices.yield_count == 2 &&
                  context.indices.yield_types.gold == 0 && context.indices.yield_types.food == 1 &&
                  context.indices.yield_types.faith == -1 && Definitions::GetYieldDefinitions().At(1)->GetDefaultValue() == 2,
                  "serialized indices follow typed rows");
            context.m_pkDefinitions->m_YieldDefinitions.push_back(std::make_unique<CatalogProbe>(replaced, true));
            check(sqlite3_exec(db, "DELETE FROM Yields WHERE YieldType='YIELD_GOLD'; DELETE FROM TypeTags;"
                               "DELETE FROM GameCapabilities;", nullptr, nullptr, nullptr) == 0, "change rules");
            context.StartupGame();
            check(replaced && Definitions::GetYieldDefinitions().size() == 1 && context.indices.yield_types.food == 0 &&
                  context.indices.yield_types.gold == -1 && !Globals::GetTags()->HasTag(44u, "Z") &&
                  !fixture.game.capability_manager->HasCapability(0xfffffffbU), "startup replaces all three catalogs");
            context.m_pkDefinitions->m_YieldDefinitions.push_back(std::make_unique<CatalogProbe>(shutdown, false));
            check(context.GetGame() == game && context.GetStream().game.capability_manager == context.GetCapabilities(),
                  "repeat startup refreshes capabilities on the original game");
            context.ShutdownGame();
            check(shutdown && !context.GetGame() && &context.GetStream() == &fixture.stream && !Globals::GetGame() && !Globals::GetParameters() && !Globals::GetDefinitions() &&
                  !GameCore::Game::Capabilities::Manager::HasInstance() && !Globals::GetTags() && fixture.game.capability_manager == &previous &&
                  context.IsInitialized() && released.empty(), "ordered game shutdown keeps databases open");
            context.StartupGame();
            context.Uninitialize();
            context.Uninitialize();
            check(!context.IsInitialized() && !context.GetGame() && !Globals::GetGame() && !Globals::GetParameters() &&
                  !Globals::GetGameplayDatabase() && !Globals::GetConfigurationDatabase() &&
                  released == std::vector{2, 1} && Globals::GetDefinitions() && GameCore::Game::Capabilities::Manager::HasInstance(),
                  "uninitialize releases databases independently of catalogs");
        }
        check(!Globals::GetContext() && !Globals::GetConfiguration() && fixture.game.capability_manager == &previous,
              "owner lifetime");
        check(AI::IsActive(), "missing configuration leaves World Builder inactive");
        check(sqlite3_close(db) == 0, "all statements finalized");
    }

    static void initialize() {
        sqlite3* db = nullptr;
        check(sqlite3_open(":memory:", &db) == 0, "open database");
        check(sqlite3_exec(db, R"(
            CREATE TABLE Agendas(AgendaType, Description, Name, OperationList);
            INSERT INTO Agendas(rowid, AgendaType, Description, Name) VALUES
                (21, 'SECOND', '', ''), (5, 'FIRST', '', '');
            CREATE TABLE ExclusiveAgendas(AgendaOne, AgendaTwo);
            INSERT INTO ExclusiveAgendas VALUES ('FIRST', 'SECOND'), ('FIRST', 'ABSENT');
            CREATE TABLE TypeProperties(Type, Name, Value);
            INSERT INTO TypeProperties VALUES ('FIRST', 'test', '42');
        )", nullptr, nullptr, nullptr) == 0, "seed definitions");
        Connection connection(db);
        Repository repo;
        repo.Initialize(&connection);
        const auto& rows = repo.GetAgendaDefinitions();
        const auto* first = rows.Find("FIRST");
        const auto* second = rows.Find("SECOND");
        check(rows.size() == 2 && first && second && first == rows.At(0) && second == rows.At(1) &&
              first->GetDatabaseRowId() == 5 && second->GetCollectionIndex() == 1, "ordered primary and hash index");
        check(repo.GetExclusiveAgendaDefinitions().size() == 2 && repo.GetYieldDefinitions().size() == 0 &&
              first->GetFirstExclusions().GetCount() == 1 && first->GetFirstExclusions().At(0) == second &&
              second->GetSecondExclusions().At(0) == first, "links, missing target and absent table");
        check(first->GetProperty(0x278081f3).AsInt() == 42 && !second->FindProperty(0x278081f3),
              "properties by type name");
        const auto& queries = connection.queries;
        check(queries.size() == 324 * 2 + 527 + 324 && queries[4] == "SELECT count(*) from Agendas" &&
              queries[647].find("FROM Yields") != std::string_view::npos &&
              queries[648].find("District") != std::string_view::npos &&
              queries[1174].find("Terrain") != std::string_view::npos, "pass boundaries");
        for (std::size_t i = 1175; i < queries.size(); ++i)
            check(queries[i] == "SELECT Name, Value FROM TypeProperties WHERE Type = ? ORDER BY Name ",
                  "per-collection property query");
        repo.Initialize(&connection);
        check(rows.size() == 4 && rows.At(0) == first && rows.At(2)->GetCollectionIndex() == 2 &&
              rows.Find("FIRST") == rows.At(2), "reinitialization appends and prefers newest equal hash");
        check(sqlite3_close(db) == 0, "release prepared statements");
    }

    template<class Row>
    struct Tracked : Row {
        std::vector<int>& order;
        int id;
        Tracked(std::vector<int>& order, int id) : order(order), id(id) {}
        ~Tracked() override { order.push_back(id); }
    };

    static void release() {
        std::vector<int> order;
        {
            Simulation::Test::DefinitionContext fixture;
            auto& owner = fixture.context.m_pkDefinitions;
            owner = std::make_unique<Repository>();
            owner->m_AgendaDefinitions.push_back(std::make_unique<Tracked<Agenda>>(order, 1));
            owner->m_AgendaDefinitions.push_back(std::make_unique<Tracked<Agenda>>(order, 2));
            owner->m_YieldDefinitions.push_back(std::make_unique<Tracked<Yield>>(order, 3));
            owner = std::make_unique<Repository>();
            check(order == std::vector{3, 1, 2}, "reverse collections and forward rows on replacement");
            owner->m_YieldDefinitions.push_back(std::make_unique<Tracked<Yield>>(order, 4));
        }
        check(order == std::vector{3, 1, 2, 4}, "context releases last catalog");
    }
};

} // namespace GameCore::Definition

int main() {
    GameCore::Definition::RepositoryTest::getters();
    GameCore::Definition::RepositoryTest::release();
    GameCore::Definition::RepositoryTest::lifecycle();
    GameCore::Definition::RepositoryTest::initialize();
}
