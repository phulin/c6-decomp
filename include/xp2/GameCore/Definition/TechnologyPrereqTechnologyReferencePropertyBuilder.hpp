#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyPrereqTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23227b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23227c0
    static void AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * technologyReference);
};

} // namespace xp2::GameCore::Definition
