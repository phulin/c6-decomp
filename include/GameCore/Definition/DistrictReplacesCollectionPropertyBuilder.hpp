#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictReplacesCollectionPropertyBuilder : public CollectionPropertyBuilder<DistrictReplacesCollectionPropertyBuilder, DistrictReplaceReferenceCollection> {
public:
    // XP2 declaration 0x228f520
    static const char * GetPropertySql();
    // XP2 declaration 0x228f530
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection);
};

} // namespace GameCore::Definition
