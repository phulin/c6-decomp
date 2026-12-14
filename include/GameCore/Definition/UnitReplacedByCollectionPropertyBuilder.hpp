#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitReplacedByCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitReplacedByCollectionPropertyBuilder, UnitReplaceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection);
};

} // namespace GameCore::Definition
