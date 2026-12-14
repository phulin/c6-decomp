#pragma once

#include "Database/Interfaces.hpp"

#include <memory>

namespace GameCore::Definition {

template<class Builder>
class ScalerPropertyBuilder {
public:
    template<class Bases, class References>
    // Linux XP2 template ScalerPropertyBuilder.ResolveReferences
    static void ResolveReferences(Database::IDatabaseConnection1* connection,
                                  Bases& bases, const References& references) {
        std::unique_ptr<Database::IDatabaseQuery1> query(connection->Query(Builder::GetPropertySql(), -1));
        if (!query) return;

        for (auto& base : bases) {
            query->Bind(1, base->GetDatabaseRowId());
            if (query->Step()) {
                if (const auto* value = references.AtRow(query->GetInt(0)))
                    Builder::AssignProperty(base.get(), value);
            }
            query->Reset();
        }
    }
};

} // namespace GameCore::Definition
