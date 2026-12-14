#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyPrereqPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2322780
    static const char * GetPropertySql();
    // XP2 declaration 0x2322790
    static void AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
