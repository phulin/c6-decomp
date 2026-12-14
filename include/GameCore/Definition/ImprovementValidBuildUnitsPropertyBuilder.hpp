#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementValidBuildUnitsPropertyBuilder : public CollectionPropertyBuilder<ImprovementValidBuildUnitsPropertyBuilder, Improvement_ValidBuildUnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits);
};

} // namespace GameCore::Definition
