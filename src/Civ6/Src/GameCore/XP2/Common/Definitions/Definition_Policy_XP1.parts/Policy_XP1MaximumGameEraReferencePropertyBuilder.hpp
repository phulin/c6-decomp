#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Policy_XP1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Policy_XP1MaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Policy_XP1MaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229ab50
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab90
    static void AssignProperty(GameCore::Definition::Policy_XP1 * policy_XP1, const GameCore::Definition::Era * maximumGameEraReference);
};

} // namespace GameCore::Definition
