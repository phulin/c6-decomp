#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicPrereqCivicCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicPrereqCivicCollectionPropertyBuilder, CivicPrereqReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection);
};

} // namespace GameCore::Definition
