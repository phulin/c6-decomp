#include "GameCore/Definition/Adjacency_YieldChangeDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AgendaFirstExclusionsPropertyBuilder.hpp"
#include "GameCore/Definition/adjacency_yield_change.hpp"
#include "GameCore/Definition/agenda.hpp"
#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/district.hpp"

#include <stdexcept>

extern "C" {
struct sqlite3;
struct sqlite3_stmt;
int sqlite3_open(const char*, sqlite3**);
int sqlite3_close(sqlite3*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_prepare_v2(sqlite3*, const char*, int, sqlite3_stmt**, const char**);
int sqlite3_bind_int(sqlite3_stmt*, int, int);
int sqlite3_step(sqlite3_stmt*);
int sqlite3_column_int(sqlite3_stmt*, int);
int sqlite3_reset(sqlite3_stmt*);
int sqlite3_clear_bindings(sqlite3_stmt*);
int sqlite3_finalize(sqlite3_stmt*);
}

namespace {
using namespace GameCore::Definition;
using Scalar = Adjacency_YieldChangeDistrictReferencePropertyBuilder;
using Multiple = AgendaFirstExclusionsPropertyBuilder;

void check(bool ok) {
    if (!ok) throw std::runtime_error("property resolver check failed");
}

struct Counts {
    int queries{}, steps{}, resets{}, destroyed{};
    bool failRead{};
};
struct ReadError {};
struct Statement final : Database::IDatabaseQuery1 {
    sqlite3_stmt* stmt;
    Counts& counts;
    Statement(sqlite3_stmt* s, Counts& c) : stmt(s), counts(c) {}
    void Destroy() override {
        sqlite3_finalize(stmt);
        ++counts.destroyed;
        std::destroy_at(this);
        ::operator delete(this);
    }
    bool Bind(int index, int value) override {
        check(index == 1);
        return sqlite3_bind_int(stmt, index, value) == 0;
    }
    bool Step() override {
        ++counts.steps;
        const int result = sqlite3_step(stmt);
        check(result == 100 || result == 101);
        return result == 100;
    }
    int GetInt(int column) override {
        check(column == 0);
        if (counts.failRead) throw ReadError{};
        return sqlite3_column_int(stmt, column);
    }
    bool Reset() override {
        ++counts.resets;
        return sqlite3_reset(stmt) == 0 && sqlite3_clear_bindings(stmt) == 0;
    }
};

struct Connection final : Database::IDatabaseConnection1 {
    sqlite3* db{};
    Counts counts;
    Connection() { check(sqlite3_open(":memory:", &db) == 0); }
    ~Connection() { sqlite3_close(db); }
    void Destroy() override { std::terminate(); }
    Database::IDatabaseQuery1* Query(const char* sql, int length) override {
        check(length == -1);
        ++counts.queries;
        sqlite3_stmt* stmt{};
        if (sqlite3_prepare_v2(db, sql, length, &stmt, nullptr)) return nullptr;
        return new Statement(stmt, counts);
    }
};

template<class T, class Rows>
T* add(Rows& rows, int id) {
    auto row = std::make_unique<T>();
    row->SetDatabaseRowId(id);
    check(row->GetDatabaseRowId() == id);
    T* ptr = row.get();
    rows.push_back(std::move(row));
    return ptr;
}
} // namespace

int main() {
    Connection connection;
    auto& counts = connection.counts;
    DefinitionCollectionWithTypeIndex<District> districts;
    auto* district = add<District>(districts, 9);
    auto* prior = add<District>(districts, 5);
    DefinitionCollection<Adjacency_YieldChange> changes;
    auto* hit = add<Adjacency_YieldChange>(changes, -3);
    auto* missing = add<Adjacency_YieldChange>(changes, 8);
    auto* empty = add<Adjacency_YieldChange>(changes, 4);
    for (auto& row : changes) Scalar::AssignProperty(row.get(), prior);

    DefinitionCollectionWithTypeIndex<Agenda> agendas;
    auto* first = add<Agenda>(agendas, 4);
    auto* second = add<Agenda>(agendas, 3);
    auto* last = add<Agenda>(agendas, 7);
    AgendaReferenceCollection old;
    old.push_back(second);
    Multiple::AssignProperty(second, std::move(old));

    // Neither query prepares before the tables exist. Prior assignments survive.
    Scalar::ResolveReferences(&connection, changes, districts);
    Multiple::ResolveReferences(&connection, agendas, agendas);
    check(counts.queries == 2 && !counts.steps && !counts.destroyed);
    check(hit->GetDistrictReference() == prior && second->GetFirstExclusions().At(0) == second);

    check(sqlite3_exec(connection.db, R"(
        CREATE TABLE Districts(DistrictType);
        INSERT INTO Districts(rowid,DistrictType) VALUES (9,'A'),(11,'B');
        CREATE TABLE Adjacency_YieldChanges(AdjacentDistrict);
        INSERT INTO Adjacency_YieldChanges(rowid,AdjacentDistrict) VALUES (-3,'A'),(8,'B'),(4,NULL);
        CREATE TABLE Agendas(AgendaType);
        INSERT INTO Agendas(rowid,AgendaType) VALUES (3,'B'),(4,'A'),(6,'missing'),(7,'C');
        CREATE TABLE ExclusiveAgendas(AgendaOne, AgendaTwo);
        INSERT INTO ExclusiveAgendas VALUES ('A','C'),('A','B'),('A','missing'),('A','B');
    )", nullptr, nullptr, nullptr) == 0);
    Scalar::ResolveReferences(&connection, changes, districts);
    check(hit->GetDistrictReference() == district && missing->GetDistrictReference() == prior &&
          empty->GetDistrictReference() == prior);
    check(counts.queries == 3 && counts.steps == 3 && counts.resets == 3 && counts.destroyed == 1);

    Multiple::ResolveReferences(&connection, agendas, agendas);
    const auto& values = first->GetFirstExclusions();
    check(values.GetCount() == 3 && values.At(0) == second && values.At(1) == second && values.At(2) == last);
    check(second->GetFirstExclusions().GetCount() == 0);
    check(counts.queries == 4 && counts.steps == 10 && counts.resets == 6 && counts.destroyed == 2);

    counts.failRead = true;
    try {
        Multiple::ResolveReferences(&connection, agendas, agendas);
        check(false);
    } catch (const ReadError&) {
        check(counts.resets == 6 && counts.destroyed == 3 && values.GetCount() == 3);
    }
    try {
        Scalar::ResolveReferences(&connection, changes, districts);
        check(false);
    } catch (const ReadError&) {
        check(counts.resets == 6 && counts.destroyed == 4);
    }
}
