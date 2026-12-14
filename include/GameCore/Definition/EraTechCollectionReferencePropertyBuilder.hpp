#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraTechCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<EraTechCollectionReferencePropertyBuilder, TechnologyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
};

} // namespace GameCore::Definition
