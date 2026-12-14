#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribeTribeNamesPropertyBuilder : public CollectionPropertyBuilder<BarbarianTribeTribeNamesPropertyBuilder, BarbarianTribeNameReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
};

} // namespace GameCore::Definition
