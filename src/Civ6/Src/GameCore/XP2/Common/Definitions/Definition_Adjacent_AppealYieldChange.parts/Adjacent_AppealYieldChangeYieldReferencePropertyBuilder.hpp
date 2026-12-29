#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Adjacent_AppealYieldChange; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Adjacent_AppealYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacent_AppealYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282210
    static const char * GetPropertySql();
    // XP2 declaration 0x2282250
    static void AssignProperty(GameCore::Definition::Adjacent_AppealYieldChange * adjacent_AppealYieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
