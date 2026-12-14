#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourcePrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<ResourcePrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
