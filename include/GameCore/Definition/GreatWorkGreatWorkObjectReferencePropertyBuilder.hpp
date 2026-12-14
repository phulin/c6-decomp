#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkGreatWorkObjectReferencePropertyBuilder : public ScalerPropertyBuilder<GreatWorkGreatWorkObjectReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference);
};

} // namespace GameCore::Definition
