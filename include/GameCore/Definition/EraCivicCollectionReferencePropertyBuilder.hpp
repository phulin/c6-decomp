#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraCivicCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<EraCivicCollectionReferencePropertyBuilder, CivicReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::CivicReferenceCollection && civicCollectionReference);
};

} // namespace GameCore::Definition
