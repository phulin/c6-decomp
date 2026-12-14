#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationStartBiasRiverCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationStartBiasRiverCollectionPropertyBuilder, StartBiasRiverReferenceCollection> {
public:
    // XP2 declaration 0x228a880
    static const char * GetPropertySql();
    // XP2 declaration 0x228a910
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection);
};

} // namespace GameCore::Definition
