#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationStartBiasResourceCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationStartBiasResourceCollectionPropertyBuilder, StartBiasResourceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
};

} // namespace GameCore::Definition
