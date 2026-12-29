#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GoodyHut; }
namespace GameCore::Definition { class Improvement; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GoodyHutImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22945c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294600
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
