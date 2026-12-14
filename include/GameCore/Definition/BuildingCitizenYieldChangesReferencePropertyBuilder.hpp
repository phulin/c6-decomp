#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingCitizenYieldChangesReferencePropertyBuilder : public CollectionPropertyBuilder<BuildingCitizenYieldChangesReferencePropertyBuilder, Building_CitizenYieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};

} // namespace GameCore::Definition
