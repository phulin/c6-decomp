#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWork_ValidSubTypeObjectReferencePropertyBuilder : public ScalerPropertyBuilder<GreatWork_ValidSubTypeObjectReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkObjectType * objectReference);
};

} // namespace GameCore::Definition
