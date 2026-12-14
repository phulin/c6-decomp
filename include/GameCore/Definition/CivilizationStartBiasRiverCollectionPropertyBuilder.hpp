#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationStartBiasRiverCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationStartBiasRiverCollectionPropertyBuilder, StartBiasRiverReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection);
};

} // namespace GameCore::Definition
