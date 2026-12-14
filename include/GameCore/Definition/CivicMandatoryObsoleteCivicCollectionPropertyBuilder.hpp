#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicMandatoryObsoleteCivicCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicMandatoryObsoleteCivicCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection);
};

} // namespace GameCore::Definition
