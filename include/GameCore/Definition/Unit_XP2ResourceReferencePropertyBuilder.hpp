#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Unit_XP2ResourceReferencePropertyBuilder : public ScalerPropertyBuilder<Unit_XP2ResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit_XP2 * unit_XP2, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
