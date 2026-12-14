#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class LeaderCivilizationCollectionPropertyBuilder : public CollectionPropertyBuilder<LeaderCivilizationCollectionPropertyBuilder, CivilizationReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
};

} // namespace GameCore::Definition
