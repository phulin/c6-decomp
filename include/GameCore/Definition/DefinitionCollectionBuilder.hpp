#pragma once

#include "Database/Interfaces.hpp"

#include <cstdint>
#include <memory>
#include <type_traits>
#include <utility>

namespace GameCore::Definition {

class DefinitionCollectionBuilder {
public:
    // Linux XP2 RVA 0x224a090
    DefinitionCollectionBuilder(Database::IDatabaseConnection1* connection) : m_Connection(connection) {}

    template<class Builder, class Collection>
    // Linux XP2 template DefinitionCollectionBuilder.BuildCollection
    void BuildCollection(Collection& collection) {
        std::unique_ptr<Database::IDatabaseQuery1> count(m_Connection->Query(Builder::GetBuilderCountSql(), -1));
        std::unique_ptr<Database::IDatabaseQuery1> rows(m_Connection->Query(Builder::GetBuilderSql(), -1));
        if (!count || !rows) return;

        const std::uint32_t capacity = count->Step() ? count->GetInt(0) : 0;
        count->Reset();
        collection.reserve(capacity);
        using Row = std::remove_pointer_t<decltype(Builder::BuildDefinition(rows.get()))>;
        while (rows->Step()) {
            std::unique_ptr<Row> row(Builder::BuildDefinition(rows.get()));
            row->SetCollectionIndex(collection.size());
            collection.push_back(std::move(row));
        }
        rows->Reset();
    }

    template<class Builder, class Collection>
    // Linux XP2 template DefinitionCollectionBuilder.ResolveProperties
    void ResolveProperties(Collection& collection) {
        std::unique_ptr<Database::IDatabaseQuery1> query(m_Connection->Query(
            "SELECT Name, Value FROM TypeProperties WHERE Type = ? ORDER BY Name ", -1));
        for (auto& row : collection)
            row->ResolveProperties(query.get());
    }

private:
    Database::IDatabaseConnection1* m_Connection;
};

} // namespace GameCore::Definition
