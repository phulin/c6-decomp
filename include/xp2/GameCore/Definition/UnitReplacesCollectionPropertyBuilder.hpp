#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>">> {
public:
    // XP2 declaration 0x23248a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
};

} // namespace xp2::GameCore::Definition
