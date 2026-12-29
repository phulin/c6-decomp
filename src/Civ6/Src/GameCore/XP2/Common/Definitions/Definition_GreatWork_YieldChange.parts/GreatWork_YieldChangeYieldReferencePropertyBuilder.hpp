#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GreatWork_YieldChange; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GreatWork_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22969f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296a20
    static void AssignProperty(GameCore::Definition::GreatWork_YieldChange * greatWork_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
