#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingReplacedByCollectionPropertyBuilder : public CollectionPropertyBuilder<BuildingReplacedByCollectionPropertyBuilder, BuildingReplaceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection);
};

} // namespace GameCore::Definition
