#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 template DefinitionCollectionBuilder.BuildCollection
template<class Builder, class Collection>
void DefinitionCollectionBuilder::BuildCollection(Collection& collection) {
    Database::QueryPtr count(m_Connection->Query(Builder::GetBuilderCountSql(), -1));
    Database::QueryPtr rows(m_Connection->Query(Builder::GetBuilderSql(), -1));
    if (!count || !rows) return;

    uint32_t capacity = 0;
    if (count->Step()) capacity = count->GetInt(0);
    count->Reset();
    collection.reserve(capacity);
    while (rows->Step()) {
        auto* row = Builder::BuildDefinition(rows.get());
        row->SetCollectionIndex(collection.size());
        collection.push_back(row);
    }
    rows->Reset();
}

// Linux XP2 template DefinitionCollectionBuilder.ResolveProperties
template<class Builder, class Collection>
void DefinitionCollectionBuilder::ResolveProperties(Collection& collection) {
    Database::QueryPtr query(m_Connection->Query(
        "SELECT Name, Value FROM TypeProperties WHERE Type = ? ORDER BY Name ", -1));
    for (auto* row : collection)
        row->ResolveProperties(query.get());
}

} // namespace GameCore::Definition
