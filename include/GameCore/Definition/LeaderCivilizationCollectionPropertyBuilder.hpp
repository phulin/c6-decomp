#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class LeaderCivilizationCollectionPropertyBuilder : public CollectionPropertyBuilder<LeaderCivilizationCollectionPropertyBuilder, CivilizationReferenceCollection> {
public:
    // XP2 declaration 0x2299040
    static const char * GetPropertySql();
    // XP2 declaration 0x22990f0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
};

} // namespace GameCore::Definition
