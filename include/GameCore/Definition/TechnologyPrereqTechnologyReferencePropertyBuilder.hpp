#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyPrereqTechnologyReferencePropertyBuilder : public ScalerPropertyBuilder<TechnologyPrereqTechnologyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * technologyReference);
};

} // namespace GameCore::Definition
