#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder : public ScalerPropertyBuilder<Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
};

} // namespace GameCore::Definition
