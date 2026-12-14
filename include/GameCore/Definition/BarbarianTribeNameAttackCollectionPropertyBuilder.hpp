#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribeNameAttackCollectionPropertyBuilder : public CollectionPropertyBuilder<BarbarianTribeNameAttackCollectionPropertyBuilder, BarbarianAttackForceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};

} // namespace GameCore::Definition
