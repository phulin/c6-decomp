#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictReplacedByCollectionPropertyBuilder : public CollectionPropertyBuilder<DistrictReplacedByCollectionPropertyBuilder, DistrictReplaceReferenceCollection> {
public:
    // XP2 declaration 0x228f1a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f230
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection);
};

} // namespace GameCore::Definition
