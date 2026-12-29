#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Government; }
namespace GameCore::Definition { class StartingGovernment; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartingGovernmentGovernmentReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321300
    static const char * GetPropertySql();
    // XP2 declaration 0x2321310
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Government * governmentReference);
};

} // namespace GameCore::Definition
