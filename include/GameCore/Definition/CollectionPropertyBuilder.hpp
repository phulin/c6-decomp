#pragma once

#include "Database/Interfaces.hpp"
#include "GameCore/Definition/References.hpp"

#include <memory>
#include <utility>

namespace GameCore::Definition {

template<class Builder, class Collection>
class CollectionPropertyBuilder {
public:
    template<class Bases, class References>
    // Linux XP2 template CollectionPropertyBuilder.ResolveReferences
    static void ResolveReferences(Database::IDatabaseConnection1* connection,
                                  Bases& bases, const References& references) {
        std::unique_ptr<Database::IDatabaseQuery1> query(connection->Query(Builder::GetPropertySql(), -1));
        if (!query) return;

        for (auto& base : bases) {
            Collection values;
            query->Bind(1, base->GetDatabaseRowId());
            while (query->Step()) {
                if (const auto* value = references.AtRow(query->GetInt(0)))
                    values.push_back(value);
            }
            Builder::AssignProperty(base.get(), std::move(values));
            query->Reset();
        }
    }
};

} // namespace GameCore::Definition
