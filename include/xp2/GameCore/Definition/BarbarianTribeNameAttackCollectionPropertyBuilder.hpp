#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribeNameAttackCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>">> {
public:
    // XP2 declaration 0x2283b20
    static const char * GetPropertySql();
    // XP2 declaration 0x2283b50
    static void AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};

} // namespace xp2::GameCore::Definition
