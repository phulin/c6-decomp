#include "../../Database/Connection.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.auto.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/CollectionPropertyBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionBuilder.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/ScalerPropertyBuilder.inl"

#include <cassert>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace GameCore::Definition;

struct Statement : Database::IDatabaseQuery1 {
    std::vector<std::vector<int>> results;
    std::vector<int> bindings;
    unsigned resets = 0, steps = 0, cursor = 0;
    std::string& released;
    char name;

    Statement(std::string& log, char id, std::vector<std::vector<int>> rows)
        : results(std::move(rows)), released(log), name(id) {}

    void Destroy() override { released += name; }
    bool Bind(int parameter, int value) override {
        assert(parameter == 1 && bindings.size() == resets);
        bindings.push_back(value);
        return false;
    }
    bool Step() override {
        ++steps;
        return ++cursor <= results.at(resets).size();
    }
    int GetInt(int index) override {
        assert(index == 0);
        return results.at(resets).at(cursor - 1);
    }
    bool Reset() override {
        ++resets;
        cursor = 0;
        return false;
    }

    void* QueryInterface(Database::GUID) override { std::abort(); }
    bool Execute() override { std::abort(); }
    bool TryExecute() override { std::abort(); }
    bool IsBusy() const override { std::abort(); }
    bool IsReadOnly() const override { std::abort(); }
    bool TryReset() override { std::abort(); }
    void Release() override { std::abort(); }
    bool Bind(int, const char*, int, bool) override { std::abort(); }
    bool Bind(int, const char*, bool) override { std::abort(); }
    bool Bind(int, double) override { std::abort(); }
    bool Bind(int, std::int64_t) override { std::abort(); }
    bool BindNULL(int) override { std::abort(); }
    bool BindBlob(int, void*, int) override { std::abort(); }
    bool BindBlobCopy(int, void*, int) override { std::abort(); }
    bool BindText(int, const char*, int) override { std::abort(); }
    bool BindTextCopy(int, const char*, int) override { std::abort(); }
    int ParameterCount() const override { std::abort(); }
    int ParameterIndex(const char*) const override { std::abort(); }
    const char* ParameterName(int) const override { std::abort(); }
    int ColumnCount() const override { std::abort(); }
    const char* ColumnName(int) override { std::abort(); }
    const char* ColumnTypeName(int) override { std::abort(); }
    Database::ColumnTypes ColumnType(int) override { std::abort(); }
    bool HasColumn(const char*) override { std::abort(); }
    int ColumnPosition(const char*) override { std::abort(); }
    const char* GetText(int) override { std::abort(); }
    bool GetBool(int) override { std::abort(); }
    std::int64_t GetInt64(int) override { std::abort(); }
    double GetReal(int) override { std::abort(); }
    double GetDouble(int) override { std::abort(); }
    float GetFloat(int) override { std::abort(); }
    const char* GetText(const char*) override { std::abort(); }
    bool GetBool(const char*) override { std::abort(); }
    int GetInt(const char*) override { std::abort(); }
    std::int64_t GetInt64(const char*) override { std::abort(); }
    double GetReal(const char*) override { std::abort(); }
    double GetDouble(const char*) override { std::abort(); }
    float GetFloat(const char*) override { std::abort(); }
};

struct Connection final : Test::ConnectionBase {
    int releases = 0;
    std::vector<Statement*> queries;
    std::vector<std::string> sql;

    Database::IDatabaseQuery1* Query(const char* text, int length) override {
        assert(length == -1);
        sql.emplace_back(text);
        return queries.at(sql.size() - 1);
    }
    void Destroy() override { ++releases; }
};

struct Row {
    int id;
    uint32_t index = 0;
    const Row* link = nullptr;
    DefinitionReferenceCollection<Row> links;
    std::vector<Database::IDatabaseQuery1*> properties;

    int GetDatabaseRowId() const { return id; }
    void SetCollectionIndex(uint32_t value) { index = value; }
    void ResolveProperties(Database::IDatabaseQuery1* query) { properties.push_back(query); }
};

struct Builder {
    static const char* GetBuilderCountSql() { return "count"; }
    static const char* GetBuilderSql() { return "rows"; }
    static Row* BuildDefinition(Database::IDatabaseQuery1* query) {
        return new Row{query->GetInt(0)};
    }
};

struct Single : ScalerPropertyBuilder<Single> {
    static const char* GetPropertySql() { return "one"; }
    static void AssignProperty(Row* row, const Row* target) { row->link = target; }
};

struct Many : CollectionPropertyBuilder<Many, DefinitionReferenceCollection<Row>> {
    static const char* GetPropertySql() { return "many"; }
    static void AssignProperty(Row* row, DefinitionReferenceCollection<Row>&& targets) {
        row->links = std::move(targets);
    }
};

void checkConnectionRelease() {
    Connection first, second;
    {
        std::unique_ptr<Database::IDatabaseConnection1> connection(&first);
        connection.reset(&second);
        assert(first.releases == 1 && second.releases == 0);
    }
    assert(first.releases == 1 && second.releases == 1);
}

void checkNullableColumns() {
    struct TribeQuery final : Statement {
        using Statement::Statement;
        int GetInt(int column) override {
            switch (column) {
            case 0: return 57;
            case 2: return 0;
            case 5: return -4;
            default: std::abort();
            }
        }
        Database::ColumnTypes ColumnType(int column) override {
            switch (column) {
            case 1: case 3: case 4: case 10: return Database::ColumnTypes::COLTYPE_NULL;
            case 2: case 5: return Database::ColumnTypes::COLTYPE_INT;
            case 6: return Database::ColumnTypes::COLTYPE_TEXT;
            default: std::abort();
            }
        }
        const char* GetText(int column) override {
            switch (column) {
            case 6: return "SCOUT";
            case 7: return "Display";
            case 8: return "TRIBE_NAME";
            case 9: return "TRIBE";
            default: std::abort();
            }
        }
    };
    std::string log;
    TribeQuery query(log, 't', {});
    std::unique_ptr<BarbarianTribeName> row(BarbarianTribeNameCollectionBuilder::BuildDefinition(&query));
    assert(row->GetDatabaseRowId() == 57);
    assert(!row->GetNumMilitary() && !row->GetPercentRangedUnits());
    assert(row->GetNumScouts() && row->GetNumScouts().Get() == 0);
    assert(row->GetRaidingBoldness() && row->GetRaidingBoldness().Get() == -4);
    assert(!row->GetRaidingBehaviorTree() && !row->GetTurnsToWarriorSpawn());
    assert(std::string(row->GetScoutingBehaviorTree()) == "SCOUT");
    assert(std::string(row->GetTypeName()) == "TRIBE_NAME");
    assert(log.empty() && !query.steps && !query.resets);
}

void checkLoading() {
    std::string log;
    Statement count(log, 'c', {{3}}), rows(log, 'r', {{-8, 3}}), properties(log, 'p', {});
    Connection connection;
    connection.queries = {nullptr, &rows, &count, nullptr, &count, &rows, nullptr, &properties};
    DefinitionCollectionBuilder loader(&connection);
    DefinitionCollection<Row> collection;
    collection.push_back(new Row{12});
    loader.BuildCollection<Builder>(collection);
    loader.BuildCollection<Builder>(collection);
    assert(log == "rc" && !count.steps && !rows.steps && collection.size() == 1);
    loader.BuildCollection<Builder>(collection);
    assert(log == "rcrc" && count.resets == 1 && rows.resets == 1);
    assert(collection.size() == 3 && collection.At(1)->id == -8 && collection.At(2)->id == 3);
    assert(collection.At(1)->index == 1 && collection.At(2)->index == 2);
    loader.ResolveProperties<Builder>(collection);
    loader.ResolveProperties<Builder>(collection);
    for (const auto* row : collection) {
        assert(row->properties.size() == 2 && !row->properties[0] && row->properties[1] == &properties);
    }
    const char* sql = "SELECT Name, Value FROM TypeProperties WHERE Type = ? ORDER BY Name ";
    assert((connection.sql == std::vector<std::string>{"count", "rows", "count", "rows", "count", "rows", sql, sql}));
    assert(log == "rcrcp" && !properties.resets);
}

void checkMissingCount() {
    std::string log;
    Statement count(log, 'c', {{}}), rows(log, 'r', {{7}});
    Connection connection;
    connection.queries = {&count, &rows};
    DefinitionCollectionBuilder loader(&connection);
    struct Collection : DefinitionCollection<Row> {
        Statement& count;
        bool reserved = false;
        explicit Collection(Statement& statement) : count(statement) {}
        void reserve(uint32_t capacity) {
            assert(count.resets == 1 && capacity == 0);
            reserved = true;
        }
    } collection(count);
    loader.BuildCollection<Builder>(collection);
    assert(collection.reserved && collection.At(0)->id == 7 && log == "rc");
}

void checkRelationships() {
    DefinitionCollection<Row> bases, references;
    auto* target = new Row{-9};
    references.push_back(target);
    for (int id : {-4, 2, 8}) {
        auto* row = new Row{id};
        row->link = row;
        row->links.push_back(row);
        bases.push_back(row);
    }
    std::string log;
    Statement one(log, 's', {{-9, 42}, {42, -9}, {}});
    Statement many(log, 'm', {{-9, 42, -9}, {42}, {}});
    Statement failure(log, 'f', {});
    Connection connection;
    connection.queries = {nullptr, nullptr, &one, &many, &failure};
    Single::ResolveReferences(&connection, bases, references);
    Many::ResolveReferences(&connection, bases, references);
    assert(bases.At(0)->link == bases.At(0) && bases.At(0)->links.At(0) == bases.At(0));
    Single::ResolveReferences(&connection, bases, references);
    assert(one.steps == 3 && one.resets == 3 && log == "s");
    assert(bases.At(0)->link == target && bases.At(1)->link == bases.At(1) && bases.At(2)->link == bases.At(2));
    Many::ResolveReferences(&connection, bases, references);
    assert((one.bindings == std::vector<int>{-4, 2, 8}) && one.bindings == many.bindings);
    assert(many.steps == 7 && many.resets == 3 && log == "sm");
    const auto& links = bases.At(0)->links;
    assert(links.GetCount() == 2 && links.At(0) == target && links.At(1) == target);
    assert(!bases.At(1)->links.GetCount() && !bases.At(2)->links.GetCount());
    try {
        Many::ResolveReferences(&connection, bases, references);
        std::abort();
    } catch (const std::out_of_range&) {
        assert(!failure.resets && log == "smf");
    }
    assert((connection.sql == std::vector<std::string>{"one", "many", "one", "many", "many"}));
}

} // namespace

int main() {
    checkConnectionRelease();
    checkNullableColumns();
    checkLoading();
    checkMissingCount();
    checkRelationships();
}
