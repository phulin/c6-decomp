#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribeAttackCollectionPropertyBuilder : public CollectionPropertyBuilder<BarbarianTribeAttackCollectionPropertyBuilder, BarbarianAttackForceReferenceCollection> {
public:
    // XP2 declaration 0x2283370
    static const char * GetPropertySql();
    // XP2 declaration 0x2283430
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};

} // namespace GameCore::Definition
