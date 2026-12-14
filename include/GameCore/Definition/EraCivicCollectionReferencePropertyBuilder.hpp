#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraCivicCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<EraCivicCollectionReferencePropertyBuilder, CivicReferenceCollection> {
public:
    // XP2 declaration 0x2290fd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291010
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::CivicReferenceCollection && civicCollectionReference);
};

} // namespace GameCore::Definition
