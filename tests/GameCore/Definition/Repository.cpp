#include "Database/sqlite.hpp"
#include "definition_context.hpp"
#include "GameCore/Definition/agenda.hpp"
#include "GameCore/Definitions/functions.hpp"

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
        c6::test::DefinitionContext fixture;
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
#include "collections.inc"
#undef CHECK_COLLECTION
        initialization_switch(fixture.stream, repo);
        context.m_pkDefinitions.reset();
        check(!Globals::GetDefinitions(), "released repository");
    }

    static void initialization_switch(c6::initialization::GameStream& stream, const Repository& previous) {
        c6::initialization::ContextStream other{stream};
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
            c6::test::DefinitionContext fixture;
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
    GameCore::Definition::RepositoryTest::initialize();
}
