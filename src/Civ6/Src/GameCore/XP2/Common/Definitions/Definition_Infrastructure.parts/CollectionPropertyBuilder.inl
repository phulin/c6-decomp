#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

#include <utility>

namespace GameCore::Definition {

// Linux XP2 template CollectionPropertyBuilder.ResolveReferences
template<class Derived, class CollectionType>
template<class Bases, class References>
void CollectionPropertyBuilder<Derived, CollectionType>::ResolveReferences(
    Database::IDatabaseConnection1* connection, Bases& bases, const References& references) {
    Database::QueryPtr query(connection->Query(Derived::GetPropertySql(), -1));
    if (query) {
        for (auto& base : bases) {
            CollectionType values;
            query->Bind(1, base->GetDatabaseRowId());
            while (query->Step()) {
                const auto rowId = query->GetInt(0);
                const auto* value = references.AtRow(rowId);
                if (value)
                    values.push_back(value);
            }
            Derived::AssignProperty(base, std::move(values));
            query->Reset();
        }
    }
}

} // namespace GameCore::Definition
