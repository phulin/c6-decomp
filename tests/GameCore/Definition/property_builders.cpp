#include "GameCore/Definition/Adjacency_YieldChangeDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AgendaFirstExclusionsPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/DistrictAdjacencyYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/District_AdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/District_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/adjacency_yield_change.hpp"
#include "GameCore/Definition/district_adjacency.hpp"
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
const unsigned char* sqlite3_column_text(sqlite3_stmt*, int);
int sqlite3_column_int(sqlite3_stmt*, int);
int sqlite3_column_type(sqlite3_stmt*, int);
double sqlite3_column_double(sqlite3_stmt*, int);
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
    bool Bind(int, const char*, bool) override { std::terminate(); }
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
    int ColumnType(int column) override { return sqlite3_column_type(stmt, column); }
    bool GetBool(int column) override { return sqlite3_column_int(stmt, column) != 0; }
    float GetFloat(int column) override { return static_cast<float>(sqlite3_column_double(stmt, column)); }
    const char* GetText(int column) override {
        return reinterpret_cast<const char*>(sqlite3_column_text(stmt, column));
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
using Adjacencies = District_AdjacencyCollectionBuilder;

void build_adjacencies() {
    Connection connection;
    DefinitionCollectionBuilder builder(&connection);
    DefinitionCollection<District_Adjacency> links;
    auto& counts = connection.counts;
    builder.BuildCollection<Adjacencies>(links);
    check(counts.queries == 2 && !counts.destroyed && !counts.steps);

    // The count query prepares but the row query lacks a required column.
    check(sqlite3_exec(connection.db, "CREATE TABLE District_Adjacencies(DistrictType)",
                       nullptr, nullptr, nullptr) == 0);
    builder.BuildCollection<Adjacencies>(links);
    check(counts.queries == 4 && counts.destroyed == 1 && !counts.steps);

    check(sqlite3_exec(connection.db, R"(
        ALTER TABLE District_Adjacencies ADD COLUMN YieldChangeId;
        INSERT INTO District_Adjacencies(rowid,DistrictType,YieldChangeId)
            VALUES (30,'C','GOLD'),(-5,'C','SCIENCE'),(3,NULL,NULL);
        CREATE TABLE Adjacency_YieldChanges(ID);
        INSERT INTO Adjacency_YieldChanges(rowid,ID) VALUES (8,'SCIENCE'),(10,'GOLD');
        CREATE TABLE Districts(DistrictType);
        INSERT INTO Districts(rowid,DistrictType) VALUES (9,'C');
    )", nullptr, nullptr, nullptr) == 0);
    counts = {};
    builder.BuildCollection<Adjacencies>(links);
    check(counts.queries == 2 && counts.steps == 5 && counts.resets == 2 && counts.destroyed == 2);
    check(links.size() == 3 && links.At(0)->GetDatabaseRowId() == -5 && links.At(2)->GetDatabaseRowId() == 30);
    check(links.At(0)->m_DistrictType == "C" && links.At(0)->m_YieldChangeId == "SCIENCE");
    check(links.At(1)->m_DistrictType.empty() && links.At(1)->m_YieldChangeId.empty());
    check(links.At(2)->m_CollectionIndex == 2 && !links.At(2)->GetYieldChangeReference());
    builder.ResolveProperties<Adjacencies>(links);
    check(counts.queries == 3 && counts.steps == 5 && counts.destroyed == 2);

    DefinitionCollection<Adjacency_YieldChange> changes;
    auto* science = add<Adjacency_YieldChange>(changes, 8);
    auto* gold = add<Adjacency_YieldChange>(changes, 10);
    DefinitionCollectionWithTypeIndex<District> districts;
    auto* district = add<District>(districts, 9);
    District_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(&connection, links, changes);
    DistrictAdjacencyYieldChangesPropertyBuilder::ResolveReferences(&connection, districts, links);
    const auto& refs = district->GetAdjacencyYieldChanges();
    check(refs.GetCount() == 2 && refs.At(0) == links.At(0) && refs.At(1) == links.At(2));
    check(refs.At(0)->GetYieldChangeReference() == science && refs.At(1)->GetYieldChangeReference() == gold);
    check(!links.At(1)->GetYieldChangeReference());

    builder.BuildCollection<Adjacencies>(links);
    check(links.size() == 6 && links.At(3)->m_CollectionIndex == 3 && links.At(5)->m_CollectionIndex == 5);
    links.m_Definitions.back()->SetDistrictType(nullptr);
    links.m_Definitions.back()->SetYieldChangeId(nullptr);
    check(links.At(5)->m_DistrictType.empty() && links.At(5)->m_YieldChangeId.empty());
}

struct IndexedRow {
    int id;
    unsigned index{};
    int visits{};
    unsigned GetTypeHash() const { return id; }
    void SetCollectionIndex(unsigned i) { index = i; }
    void ResolveProperties(Database::IDatabaseQuery1* query) {
        ++visits;
        if (!query) return;
        check(query->Bind(1, id));
        if (query->Step()) check(query->GetInt(0) == id);
        query->Reset();
    }
};

struct IndexedBuilder {
    static const char* GetBuilderCountSql() { return "SELECT 0 WHERE 0"; }
    static const char* GetBuilderSql() { return "SELECT 9 UNION ALL SELECT 4"; }
    static IndexedRow* BuildDefinition(Database::IDatabaseQuery1* query) {
        return new IndexedRow{query->GetInt(0)};
    }
};

struct MissingCount : IndexedBuilder {
    static const char* GetBuilderCountSql() { return "SELECT * FROM Absent"; }
};

void build_indexed() {
    Connection connection;
    DefinitionCollectionBuilder builder(&connection);
    DefinitionCollectionWithTypeIndex<IndexedRow> rows;
    auto& counts = connection.counts;
    builder.BuildCollection<MissingCount>(rows);
    check(counts.queries == 2 && counts.destroyed == 1 && !counts.steps);
    counts = {};
    builder.BuildCollection<IndexedBuilder>(rows);
    check(counts.steps == 4 && counts.resets == 2 && counts.destroyed == 2);
    check(rows.size() == 2 && rows.Find(9u)->index == 0 && rows.Find(4u)->index == 1);
    builder.ResolveProperties<IndexedBuilder>(rows);
    check(rows.At(0)->visits == 1 && rows.At(1)->visits == 1);

    check(sqlite3_exec(connection.db, R"(
        CREATE TABLE TypeProperties(Type,Name,Value);
        INSERT INTO TypeProperties VALUES (9,11,0),(9,9,0),(4,4,0);
    )", nullptr, nullptr, nullptr) == 0);
    counts = {};
    builder.ResolveProperties<IndexedBuilder>(rows);
    check(counts.queries == 1 && counts.resets == 2 && counts.destroyed == 1 && counts.steps == 2);
    counts.failRead = true;
    try {
        builder.ResolveProperties<IndexedBuilder>(rows);
        check(false);
    } catch (const ReadError&) {
        check(rows.At(0)->visits == 3 && rows.At(1)->visits == 2);
        check(counts.resets == 2 && counts.destroyed == 2);
    }
    try {
        builder.BuildCollection<IndexedBuilder>(rows);
        check(false);
    } catch (const ReadError&) {
        check(rows.size() == 2 && counts.resets == 3 && counts.destroyed == 4);
    }
}
} // namespace

int main() {
    build_adjacencies();
    build_indexed();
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
