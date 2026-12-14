#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicObsoleteCivicCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicObsoleteCivicCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection);
};

} // namespace GameCore::Definition
