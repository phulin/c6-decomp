#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyBoostCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<TechnologyBoostCollectionReferencePropertyBuilder, BoostReferenceCollection> {
public:
    // XP2 declaration 0x2321ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321ee0
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::BoostReferenceCollection && boostCollectionReference);
};

} // namespace GameCore::Definition
