#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribeAttackCollectionPropertyBuilder : public CollectionPropertyBuilder<BarbarianTribeAttackCollectionPropertyBuilder, BarbarianAttackForceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};

} // namespace GameCore::Definition
