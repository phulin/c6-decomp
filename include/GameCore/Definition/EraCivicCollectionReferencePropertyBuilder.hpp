#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraCivicCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<EraCivicCollectionReferencePropertyBuilder, CivicReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::CivicReferenceCollection && civicCollectionReference);
};

} // namespace GameCore::Definition
