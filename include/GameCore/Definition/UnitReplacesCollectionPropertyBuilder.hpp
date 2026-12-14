#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitReplacesCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitReplacesCollectionPropertyBuilder, UnitReplaceReferenceCollection> {
public:
    // XP2 declaration 0x23248a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
};

} // namespace GameCore::Definition
