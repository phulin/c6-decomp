#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicMandatoryObsoleteCivicCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicMandatoryObsoleteCivicCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    // XP2 declaration 0x2288b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2288b50
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection);
};

} // namespace GameCore::Definition
