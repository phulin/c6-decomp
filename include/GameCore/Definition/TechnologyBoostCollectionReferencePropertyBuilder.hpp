#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyBoostCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<TechnologyBoostCollectionReferencePropertyBuilder, BoostReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::BoostReferenceCollection && boostCollectionReference);
};

} // namespace GameCore::Definition
