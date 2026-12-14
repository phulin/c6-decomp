#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraTechCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<EraTechCollectionReferencePropertyBuilder, TechnologyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
};

} // namespace GameCore::Definition
