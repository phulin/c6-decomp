#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>">> {
public:
    // XP2 declaration 0x2324520
    static const char * GetPropertySql();
    // XP2 declaration 0x23245b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection);
};

} // namespace xp2::GameCore::Definition
