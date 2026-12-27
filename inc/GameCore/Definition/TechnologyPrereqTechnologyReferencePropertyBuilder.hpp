#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class TechnologyPrereq; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyPrereqTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23227b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23227c0
    static void AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * technologyReference);
};

} // namespace GameCore::Definition
