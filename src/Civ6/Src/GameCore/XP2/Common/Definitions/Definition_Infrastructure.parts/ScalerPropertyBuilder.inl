#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 template ScalerPropertyBuilder.ResolveReferences
template<class Derived>
template<class Bases, class References>
void ScalerPropertyBuilder<Derived>::ResolveReferences(
    Database::IDatabaseConnection1* connection, Bases& bases, const References& references) {
    Database::QueryPtr query(connection->Query(Derived::GetPropertySql(), -1));
    if (query) {
        for (auto& base : bases) {
            query->Bind(1, base->GetDatabaseRowId());
            if (query->Step()) {
                const auto rowId = query->GetInt(0);
                const auto* value = references.AtRow(rowId);
                if (value)
                    Derived::AssignProperty(base, value);
            }
            query->Reset();
        }
    }
}

} // namespace GameCore::Definition
