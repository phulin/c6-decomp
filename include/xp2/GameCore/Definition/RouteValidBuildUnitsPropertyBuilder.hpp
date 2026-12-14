#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RouteValidBuildUnitsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::RouteValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>">> {
public:
    // XP2 declaration 0x2320620
    static const char * GetPropertySql();
    // XP2 declaration 0x23206b0
    static void AssignProperty(GameCore::Definition::Route * route, GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
};

} // namespace xp2::GameCore::Definition
