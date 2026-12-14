#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyPrereqPrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<TechnologyPrereqPrereqTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
