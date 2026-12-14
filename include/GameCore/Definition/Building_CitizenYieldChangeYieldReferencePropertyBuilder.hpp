#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_CitizenYieldChangeYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Building_CitizenYieldChangeYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building_CitizenYieldChange * building_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
