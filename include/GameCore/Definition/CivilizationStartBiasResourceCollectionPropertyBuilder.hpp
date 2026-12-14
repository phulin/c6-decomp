#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationStartBiasResourceCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationStartBiasResourceCollectionPropertyBuilder, StartBiasResourceReferenceCollection> {
public:
    // XP2 declaration 0x228a500
    static const char * GetPropertySql();
    // XP2 declaration 0x228a590
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
};

} // namespace GameCore::Definition
